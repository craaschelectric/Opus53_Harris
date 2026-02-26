/**
 * SerialPedalMatrix - MIDI Pedal Board Scanner
 * 
 * Target: PIC18F46Q10 TQFP @ 64 MHz internal oscillator
 * 
 * Description:
 *   Scans a 12-row x 3-column key matrix for organ pedalboard,
 *   11 discrete switch inputs, and 1 analog expression input.
 *   Outputs serial MIDI data at 31250 baud on RC7.
 *   
 * Matrix Pedalboard (36 keys):
 *   Note range: MIDI notes 36 (C2) to 71 (B4)
 *   - 12 Rows (active-low inputs with internal pull-ups):
 *       Row 0:  RA0     Row 4:  RC0     Row 8:  RD4
 *       Row 1:  RA2     Row 5:  RC2     Row 9:  RD6
 *       Row 2:  RA4     Row 6:  RD0     Row 10: RC4
 *       Row 3:  RA6     Row 7:  RD2     Row 11: RC6
 *   - 3 Columns (directly driven on PORTB, active-low select):
 *       Col 0: RB3     Col 1: RB5      Col 2: RB2
 *   
 * Discrete Switch Inputs (11 inputs):
 *   Note range: MIDI notes 72 (C5) to 82 (Bb5)
 *   Active-low with internal pull-ups, directly sampled (not matrixed).
 *       RA1 -> Note 72     RC1 -> Note 76     RD1 -> Note 79
 *       RA3 -> Note 73     RC3 -> Note 77     RD3 -> Note 80
 *       RA5 -> Note 74     RC5 -> Note 78     RD5 -> Note 81
 *       RA7 -> Note 75                        RD7 -> Note 82
 *   
 * Analog Expression Input:
 *   RE1 (ANE1): Continuous controller, CC 7 (Volume), Channel 1
 *   ADC 10-bit result clamped to range ADC_MIN-ADC_MAX,
 *   then scaled to ADC_STAGES stages using fixed-point arithmetic.
 *   Scaling constant computed at startup from configuration defines.
 *   CC value transmitted directly as 0 to (ADC_STAGES-1).
 *   On change, all intermediate stages between previous and current
 *   are reported sequentially.
 *   
 * MIDI Note Mapping (Matrix):
 *   Note = (Column * 12) + Row + 36
 *   Col 0: Notes 36-47  (C2 to B2)
 *   Col 1: Notes 48-59  (C3 to B3)
 *   Col 2: Notes 60-71  (C4 to B4)
 *   
 * Scanning Method:
 *   Timer0 overflow is polled every 8ms. On each timer event:
 *   1. Matrix columns scanned sequentially
 *   2. Discrete inputs sampled
 *   3. ADC conversion performed and processed
 *   State changes detected by direct comparison with previous state.
 *   The 8ms discrete sampling period provides inherent switch debouncing.
 *   
 * Author: Claude (Anthropic)
 * Date: January 2026
 */

#include "mcc_generated_files/mcc.h"
#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

/*============================================================================
 * CONFIGURATION CONSTANTS
 *============================================================================*/

#define NUM_ROWS        12      // Number of matrix row inputs
#define NUM_COLS        3       // Number of matrix column outputs
#define NUM_KEYS        (NUM_ROWS * NUM_COLS)   // 36 matrix keys

#define BASE_NOTE       36      // MIDI note for Row 0, Col 0 (C2)
#define DISCRETE_BASE   72      // MIDI note for first discrete input (C5)
#define NUM_DISCRETE    11      // Number of discrete switch inputs
#define MIDI_CHANNEL    0       // MIDI channel 1 (0-indexed)

#define NOTE_ON_STATUS  (0x90 | MIDI_CHANNEL)   // 0x90 = Note On, Channel 1
#define NOTE_OFF_STATUS (0x80 | MIDI_CHANNEL)   // 0x80 = Note Off, Channel 1
#define CC_STATUS       (0xB0 | MIDI_CHANNEL)   // 0xB0 = Control Change, Ch 1

#define VELOCITY_ON     0x7F    // Note On velocity (maximum)
#define VELOCITY_OFF    0x00    // Note Off velocity

#define CC_NUMBER       7       // MIDI CC 7 (Volume)
#define ADC_STAGES      32      // Number of quantization stages (0 to STAGES-1)
#define ADC_CHANNEL     0x21    // ANE1 = RE1 (port-based: 0x21 = Port E, pin 1)
#define ADC_MIN         256     // Minimum ADC count (1.25V with VDD=5V ref)
#define ADC_MAX         615     // Maximum ADC count (3.0V with VDD=5V ref)

// ADC_SCALE_K is computed at startup from the above parameters:
//   range = ADC_MAX - ADC_MIN
//   ADC_SCALE_K = (ADC_STAGES * 32768) / range
// This allows ADC_MIN, ADC_MAX, and ADC_STAGES to be changed per
// application without manually recalculating the scaling constant.
// The per-scan math remains a fast integer multiply and shift:
//   stage = (offset * ADC_SCALE_K) >> 15

/*============================================================================
 * PIN DEFINITIONS - Direct Register Access
 *============================================================================
 * 
 * Matrix Row Inputs (active-low, internal pull-ups, even bits):
 *   Row  0: RA0 (PORTA bit 0)      Row  6: RD0 (PORTD bit 0)
 *   Row  1: RA2 (PORTA bit 2)      Row  7: RD2 (PORTD bit 2)
 *   Row  2: RA4 (PORTA bit 4)      Row  8: RD4 (PORTD bit 4)
 *   Row  3: RA6 (PORTA bit 6)      Row  9: RD6 (PORTD bit 6)
 *   Row  4: RC0 (PORTC bit 0)      Row 10: RC4 (PORTC bit 4)
 *   Row  5: RC2 (PORTC bit 2)      Row 11: RC6 (PORTC bit 6)
 * 
 * Matrix Column Outputs (active-low select, PORTB):
 *   Col 0: RB3 (PORTB bit 3)
 *   Col 1: RB5 (PORTB bit 5)
 *   Col 2: RB2 (PORTB bit 2)
 * 
 * Discrete Switch Inputs (active-low, internal pull-ups, odd bits):
 *   RA1 (PORTA bit 1)      RC1 (PORTC bit 1)      RD1 (PORTD bit 1)
 *   RA3 (PORTA bit 3)      RC3 (PORTC bit 3)      RD3 (PORTD bit 3)
 *   RA5 (PORTA bit 5)      RC5 (PORTC bit 5)      RD5 (PORTD bit 5)
 *   RA7 (PORTA bit 7)                              RD7 (PORTD bit 7)
 * 
 * Analog Input:
 *   RE1 (ANE1) - Expression pedal
 * 
 * MIDI TX Output:
 *   TX: RC7 (EUSART1 TX via PPS)
 */

// Matrix row bit masks for each port (even bits)
#define ROW_PORTA_MASK  0x55    // RA0, RA2, RA4, RA6 = bits 0,2,4,6
#define ROW_PORTC_MASK  0x55    // RC0, RC2, RC4, RC6 = bits 0,2,4,6
#define ROW_PORTD_MASK  0x55    // RD0, RD2, RD4, RD6 = bits 0,2,4,6

// Discrete input bit masks for each port (odd bits)
#define DISC_PORTA_MASK 0xAA    // RA1, RA3, RA5, RA7 = bits 1,3,5,7
#define DISC_PORTC_MASK 0x2A    // RC1, RC3, RC5       = bits 1,3,5
#define DISC_PORTD_MASK 0xAA    // RD1, RD3, RD5, RD7 = bits 1,3,5,7

// Column bit masks for PORTB
#define COL0_MASK       0x08    // RB3
#define COL1_MASK       0x20    // RB5
#define COL2_MASK       0x04    // RB2
#define COL_ALL_MASK    0x2C    // All columns: RB2, RB3, RB5 = bits 2,3,5

/*============================================================================
 * MODULE-LEVEL VARIABLES
 *============================================================================*/

// ADC scaling constant, computed at startup from ADC_MIN, ADC_MAX, ADC_STAGES
static uint16_t adcScaleK;

/*============================================================================
 * FUNCTION PROTOTYPES
 *============================================================================*/

static void InitializePins(void);
static void InitializeUART(void);
static void InitializeADC(void);
static void InitializeADCScaling(void);
static uint16_t ReadAllRows(void);
static uint16_t ReadDiscreteInputs(void);
static uint8_t ReadExpressionADC(void);
static void SelectColumn(uint8_t col);
static void DeselectAllColumns(void);
static void ScanMatrixAndProcess(void);
static void ScanDiscreteAndProcess(void);
static void ScanExpressionAndProcess(void);
static void SendMIDINoteOn(uint8_t note);
static void SendMIDINoteOff(uint8_t note);
static void SendMIDICC(uint8_t cc, uint8_t value);
static void SendMIDIByte(uint8_t data);
static void DelayMicroseconds(uint16_t us);

/*============================================================================
 * PIN INITIALIZATION
 *============================================================================
 * 
 * This function configures all I/O pins for the key matrix, discrete
 * inputs, analog input, and MIDI output.
 * Called after SYSTEM_Initialize() to override MCC defaults.
 * 
 * Register Descriptions:
 * 
 * TRISx - Data Direction Register:
 *   1 = Input, 0 = Output
 *   
 * ANSELx - Analog Select Register:
 *   1 = Analog input, 0 = Digital I/O
 *   Must be cleared for digital operation
 *   
 * WPUx - Weak Pull-Up Register:
 *   1 = Pull-up enabled, 0 = Pull-up disabled
 *   Used for row and discrete inputs - idle HIGH, read LOW when active
 *   
 * LATx - Output Latch Register:
 *   Sets output level for pins configured as outputs
 *   
 * ODCONx - Open-Drain Control Register:
 *   1 = Open-drain, 0 = Push-pull
 *   (Using push-pull for column drivers)
 */
static void InitializePins(void)
{
    /*------------------------------------------------------------------------
     * Configure Matrix Row Inputs (RA0,2,4,6 and RC0,2,4,6 and RD0,2,4,6)
     *------------------------------------------------------------------------
     * These pins read the key switch state through the column matrix.
     * With internal pull-ups enabled:
     * - Rows idle HIGH when no key pressed
     * - When a key is pressed and its column is driven LOW, row reads LOW
     *------------------------------------------------------------------------*/
    
    // PORTA Row Inputs: RA0, RA2, RA4, RA6 (even bits)
    TRISA |= ROW_PORTA_MASK;    // Set row pins as inputs (bits = 1)
    ANSELA &= ~ROW_PORTA_MASK;  // Digital mode for rows (bits = 0)
    WPUA |= ROW_PORTA_MASK;     // Enable weak pull-ups on rows (bits = 1)
    
    // PORTC Row Inputs: RC0, RC2, RC4, RC6
    TRISC |= ROW_PORTC_MASK;    // Set as inputs (bits = 1)
    ANSELC &= ~ROW_PORTC_MASK;  // Digital mode (bits = 0)
    WPUC |= ROW_PORTC_MASK;     // Enable weak pull-ups (bits = 1)
    
    // PORTD Row Inputs: RD0, RD2, RD4, RD6
    TRISD |= ROW_PORTD_MASK;    // Set as inputs (bits = 1)
    ANSELD &= ~ROW_PORTD_MASK;  // Digital mode (bits = 0)
    WPUD |= ROW_PORTD_MASK;     // Enable weak pull-ups (bits = 1)
    
    /*------------------------------------------------------------------------
     * Configure Discrete Switch Inputs (odd bits on Ports A, C, D)
     *------------------------------------------------------------------------
     * RA1, RA3, RA5, RA7 - 4 inputs on PORTA
     * RC1, RC3, RC5       - 3 inputs on PORTC
     * RD1, RD3, RD5, RD7 - 4 inputs on PORTD
     * Active-low with internal pull-ups, same as matrix rows.
     *------------------------------------------------------------------------*/
    
    // PORTA Discrete Inputs: RA1, RA3, RA5, RA7 (odd bits)
    TRISA |= DISC_PORTA_MASK;    // Set as inputs
    ANSELA &= ~DISC_PORTA_MASK;  // Digital mode
    WPUA |= DISC_PORTA_MASK;     // Enable weak pull-ups
    
    // PORTC Discrete Inputs: RC1, RC3, RC5 (odd bits, excluding RC7 = TX)
    TRISC |= DISC_PORTC_MASK;    // Set as inputs
    ANSELC &= ~DISC_PORTC_MASK;  // Digital mode
    WPUC |= DISC_PORTC_MASK;     // Enable weak pull-ups
    
    // PORTD Discrete Inputs: RD1, RD3, RD5, RD7 (odd bits)
    TRISD |= DISC_PORTD_MASK;    // Set as inputs
    ANSELD &= ~DISC_PORTD_MASK;  // Digital mode
    WPUD |= DISC_PORTD_MASK;     // Enable weak pull-ups
    
    /*------------------------------------------------------------------------
     * Configure Column Outputs (RB2, RB3, RB5)
     *------------------------------------------------------------------------
     * Columns are driven outputs on PORTB for matrix scanning.
     * Idle state: HIGH (deselected) - rows see pull-up voltage
     * Active state: LOW (selected) - if key pressed, row pulled LOW
     * Using push-pull drivers for fast transitions.
     *------------------------------------------------------------------------*/
    
    LATB |= COL_ALL_MASK;       // Start with all columns HIGH (inactive)
    TRISB &= ~COL_ALL_MASK;     // Set column pins as outputs (bits = 0)
    ANSELB &= ~COL_ALL_MASK;    // Digital mode for columns (bits = 0)
    ODCONB &= ~COL_ALL_MASK;    // Push-pull output (bits = 0)
    
    /*------------------------------------------------------------------------
     * Configure Analog Input (RE1/ ANE1)
     *------------------------------------------------------------------------
     * RE1 is the expression pedal analog input.
     * Must be set as input with analog mode enabled.
     *------------------------------------------------------------------------*/
    
    TRISE |= 0x02;              // RE1 as input
    ANSELE |= 0x02;             // Analog mode for RE1 
    
    /*------------------------------------------------------------------------
     * Configure MIDI TX Output (RC7)
     *------------------------------------------------------------------------
     * RC7 is used for EUSART1 TX output via PPS.
     * Must be configured as digital output before PPS routing.
     *------------------------------------------------------------------------*/
    
    TRISC &= ~0x80;             // RC7 as output (bit 7 = 0)
    ANSELC &= ~0x80;            // Digital mode (bit 7 = 0)
}

/*============================================================================
 * UART INITIALIZATION FOR MIDI (31250 BAUD)
 *============================================================================
 * 
 * MIDI requires 31250 baud, 8-N-1 format.
 * 
 * Baud Rate Calculation for 64 MHz clock:
 * 
 * Using BRG16=1 (16-bit baud rate generator) and BRGH=1 (high speed):
 *   Baud Rate = FOSC / (4 * (SPxBRG + 1))
 *   31250 = 64000000 / (4 * (SPxBRG + 1))
 *   SPxBRG + 1 = 64000000 / (4 * 31250) = 512
 *   SPxBRG = 511 = 0x01FF
 * 
 * Verification:
 *   Actual Baud = 64000000 / (4 * 512) = 31250 Hz (exact!)
 * 
 * Register Settings:
 * 
 * BAUD1CON (Baud Rate Control Register) = 0x08:
 *   Bit 7: ABDOVF = 0  - Auto-baud overflow (read-only, clear)
 *   Bit 6: RCIDL  = 0  - Receive idle flag (read-only)
 *   Bit 5: RXDTP  = 0  - Receive data polarity (not inverted)
 *   Bit 4: TXCKP  = 0  - TX clock polarity (idle high for async)
 *   Bit 3: BRG16  = 1  - 16-bit baud rate generator ENABLED
 *   Bit 2: WUE    = 0  - Wake-up enable (disabled)
 *   Bit 1: ABDEN  = 0  - Auto-baud detect (disabled)
 *   Bit 0: -      = 0  - Unimplemented
 * 
 * TX1STA (Transmit Status and Control Register) = 0x24:
 *   Bit 7: CSRC  = 0  - Clock source (async, don't care)
 *   Bit 6: TX9   = 0  - 9-bit transmit (disabled, 8-bit mode)
 *   Bit 5: TXEN  = 1  - Transmit ENABLED
 *   Bit 4: SYNC  = 0  - Synchronous mode (disabled, async)
 *   Bit 3: SENDB = 0  - Send break (completed/disabled)
 *   Bit 2: BRGH  = 1  - High baud rate ENABLED
 *   Bit 1: TRMT  = x  - TSR status (read-only)
 *   Bit 0: TX9D  = 0  - 9th data bit (not used)
 * 
 * RC1STA (Receive Status and Control Register) = 0x80:
 *   Bit 7: SPEN  = 1  - Serial port ENABLED
 *   Bit 6: RX9   = 0  - 9-bit receive (disabled)
 *   Bit 5: SREN  = 0  - Single receive (disabled, async)
 *   Bit 4: CREN  = 0  - Continuous receive DISABLED (TX only)
 *   Bit 3: ADDEN = 0  - Address detect (disabled)
 *   Bit 2: FERR  = x  - Framing error (read-only)
 *   Bit 1: OERR  = x  - Overrun error (read-only)
 *   Bit 0: RX9D  = x  - 9th data bit (read-only)
 * 
 * SP1BRGL/SP1BRGH - Baud Rate Generator:
 *   16-bit value: 0x01FF (511 decimal)
 *   SP1BRGL = 0xFF (low byte = 255)
 *   SP1BRGH = 0x01 (high byte = 1)
 * 
 * PPS (Peripheral Pin Select) RC7PPS = 0x09:
 *   Routes EUSART1 TX output to RC7 pin
 *   Value 0x09 = TX1 per PIC18F46Q10 datasheet Table 16-1
 */
static void InitializeUART(void)
{
    // Disable serial port during configuration
    RC1STAbits.SPEN = 0;
    
    // Configure PPS: Route TX1 output to RC7
    // RC7PPS register value 0x09 = TX1 (EUSART1 Transmit)
    // Reference: PIC18F46Q10 Datasheet, Table 16-1 "PPS Output Sources"
    RC7PPS = 0x09;
    
    // Configure baud rate generator for 31250 baud
    // Formula: Baud = FOSC / (4 * (SPxBRG + 1)) when BRG16=1, BRGH=1
    // SPxBRG = (64000000 / (4 * 31250)) - 1 = 512 - 1 = 511 = 0x01FF
    BAUD1CON = 0x08;    // BRG16=1 (bit 3), all other bits = 0
    SP1BRGL = 0xFF;     // Low byte of 511 (0x01FF)
    SP1BRGH = 0x01;     // High byte of 511 (0x01FF)
    
    // Configure transmitter: 8-bit async, high-speed baud
    TX1STA = 0x24;      // TXEN=1 (bit 5), BRGH=1 (bit 2)
    
    // Enable serial port, receiver disabled (TX only for MIDI out)
    RC1STA = 0x80;      // SPEN=1 (bit 7), CREN=0 (no receive)
}

/*============================================================================
 * ADC INITIALIZATION FOR EXPRESSION PEDAL
 *============================================================================
 * 
 * Configures the ADC module for single-conversion polling of ANE1 (RE1).
 * 
 * PIC18F46Q10 ADCC (ADC with Computation) Register Settings:
 * 
 * ADCON0 (ADC Control Register 0) = 0x84:
 *   Bit 7: ADON   = 1  - ADC module ENABLED
 *   Bit 6: ADCONT = 0  - Continuous mode OFF (single conversion)
 *   Bit 5: -      = 0  - Unimplemented
 *   Bit 4: -      = 0  - Unimplemented
 *   Bit 3: -      = 0  - Unimplemented
 *   Bit 2: ADFM   = 1  - Right-justified result format
 *   Bit 1: ADGO   = 0  - Conversion not started (start manually)
 *   Bit 0: ADCS   = 0  - Clock source: FOSC (prescaled by ADCLK)
 * 
 * ADCON2 (ADC Control Register 2) = 0x10:
 *   ADCRS=1, ADMD=Basic_mode, matches MCC default
 * 
 * ADCLK (ADC Clock Selection Register):
 *   ADC clock = FOSC / (2 * (ADCLK + 1))
 *   For FOSC = 64 MHz, target TAD >= 1.0 us:
 *   ADCLK = 31 -> ADC clock = 64MHz / (2 * 32) = 1.0 MHz -> TAD = 1.0 us
 * 
 * ADREF (ADC Reference Selection Register) = 0x00:
 *   Bit 5-4: ADNREF = 00 - Negative reference = VSS
 *   Bit 1-0: ADPREF = 00 - Positive reference = VDD
 * 
 * ADPCH (ADC Positive Channel Selection) = 0x21:
 *   Selects ANE1 (RE1) as the positive input channel.
 *   PIC18F46Q10 ADCC uses port-based channel numbering:
 *     ADPCH[5:3] selects the port (0=A, 1=B, 2=C, 3=D, 4=E)
 *     ADPCH[2:0] selects the pin within the port
 *   So RE1 = port E (4 = 0b100), pin 0 = 0b100_001 = 0x21
 * 
 * ADACQ (ADC Acquisition Time Register):
 *   Acquisition time in TAD units. Minimum 5us recommended.
 *   At TAD = 1.0us, ADACQ = 5 gives 5.0us acquisition.
 *   Using 10 for margin.
 * 
 * ADFM (ADC Format):
 *   Bit 2: ADFM = 1 - Right-justified result (10-bit in ADRESH:ADRESL)
 */
static void InitializeADC(void)
{
    // Disable ADC during configuration
    ADCON0bits.ADON = 0;
    
    // Select ANE0 (RE1) as positive input channel
    // Port-based channel: port E = 4, pin 0 -> (4 << 3) | 0 = 0x20
    ADPCH = ADC_CHANNEL;
    
    // ADC clock: FOSC / (2 * (31 + 1)) = 64MHz / 64 = 1.0 MHz (TAD = 1.0us)
    // MCC generates ADCLK = 0x1F (same value, 31 decimal)
    ADCLK = 0x1F;
    
    // Voltage reference: VDD (positive) and VSS (negative)
    ADREF = 0x00;
    
    // Computation mode: Basic, ADCRS=1 (matches MCC default)
    ADCON2 = 0x10;
    
    // No precharge, no additional capacitance, no auto-trigger
    ADCON1 = 0x00;
    ADCON3 = 0x00;
    ADCAP  = 0x00;
    ADPRE  = 0x00;
    ADACT  = 0x00;
    
    // Acquisition time: 10 TAD units = 10.0us (exceeds minimum 5us)
    ADACQ = 10;
    
    // Right-justified result format (ADFM=1 -> bit 2)
    ADCON0bits.ADFM = 1;
    
    // ADC clock source = FOSC (divided by ADCLK register)
    // ADCS=0 selects FOSC/ADCLK, ADCS=1 would select FRC (~600kHz)
    ADCON0bits.ADCS = 0;
    
    // Enable ADC module
    ADCON0bits.ADON = 1;
}

/*============================================================================
 * INITIALIZE ADC SCALING CONSTANT
 *============================================================================
 * 
 * Computes the fixed-point scaling constant from the configuration
 * defines ADC_MIN, ADC_MAX, and ADC_STAGES. This allows the range
 * and resolution to be changed per application by editing only the
 * #define values at the top of the file.
 * 
 * Formula:
 *   range = ADC_MAX - ADC_MIN
 *   adcScaleK = (ADC_STAGES * 32768) / range
 * 
 * The per-scan conversion then uses:
 *   stage = (offset * adcScaleK) >> 15
 * 
 * For the default values (ADC_MIN=256, ADC_MAX=615, ADC_STAGES=32):
 *   range = 359
 *   adcScaleK = (32 * 32768) / 359 = 2921
 * 
 * Constraints:
 *   - ADC_STAGES * 32768 must fit in uint32_t (stages <= 131071)
 *   - adcScaleK must fit in uint16_t (range must be > stages/2)
 *   - ADC_MAX must be greater than ADC_MIN
 */
static void InitializeADCScaling(void)
{
    uint16_t range = ADC_MAX - ADC_MIN;
    adcScaleK = (uint16_t)(((uint32_t)ADC_STAGES * 32768u) / range);
}

/*============================================================================
 * READ ROW STATE FOR ALL 12 MATRIX ROWS
 *============================================================================
 * 
 * Reads all 12 matrix row inputs and packs them into a 16-bit value.
 * Each bit represents one row (bits 0-11 used, bits 12-15 unused).
 * 
 * Row-to-bit mapping:
 *   Bit 0:  Row 0  (RA0)       Bit 6:  Row 6  (RD0)
 *   Bit 1:  Row 1  (RA2)       Bit 7:  Row 7  (RD2)
 *   Bit 2:  Row 2  (RA4)       Bit 8:  Row 8  (RD4)
 *   Bit 3:  Row 3  (RA6)       Bit 9:  Row 9  (RD6)
 *   Bit 4:  Row 4  (RC0)       Bit 10: Row 10 (RC4)
 *   Bit 5:  Row 5  (RC2)       Bit 11: Row 11 (RC6)
 * 
 * Logic convention:
 *   - Rows have internal pull-ups (idle HIGH)
 *   - When column is driven LOW and key is pressed, row reads LOW
 *   - Return 1 for pressed (active), 0 for released
 *   - Pressed = LOW on pin, so sense is inverted
 * 
 * Return value: 12-bit packed row state (1 = pressed, 0 = released)
 */
static uint16_t ReadAllRows(void)
{
    uint8_t portA = PORTA;
    uint8_t portC = PORTC;
    uint8_t portD = PORTD;
    
    uint16_t rows = 0;
    
    // Extract row bits from Port A (rows 0-3, even bits)
    if (!(portA & 0x01)) rows |= (1 << 0);   // Row 0: RA0
    if (!(portA & 0x04)) rows |= (1 << 1);   // Row 1: RA2
    if (!(portA & 0x10)) rows |= (1 << 2);   // Row 2: RA4
    if (!(portA & 0x40)) rows |= (1 << 3);   // Row 3: RA6
    
    // Extract row bits from Port C (rows 4-5, 10-11)
    if (!(portC & 0x01)) rows |= (1 << 4);   // Row 4: RC0
    if (!(portC & 0x04)) rows |= (1 << 5);   // Row 5: RC2
    if (!(portC & 0x10)) rows |= (1 << 10);  // Row 10: RC4
    if (!(portC & 0x40)) rows |= (1 << 11);  // Row 11: RC6
    
    // Extract row bits from Port D (rows 6-9)
    if (!(portD & 0x01)) rows |= (1 << 6);   // Row 6: RD0
    if (!(portD & 0x04)) rows |= (1 << 7);   // Row 7: RD2
    if (!(portD & 0x10)) rows |= (1 << 8);   // Row 8: RD4
    if (!(portD & 0x40)) rows |= (1 << 9);   // Row 9: RD6
    
    return rows;
}

/*============================================================================
 * READ ALL 11 DISCRETE SWITCH INPUTS
 *============================================================================
 * 
 * Reads all 11 discrete switch inputs (odd port bits) and packs them
 * into a 16-bit value. Each bit represents one input (bits 0-10 used).
 * 
 * Input-to-bit mapping:
 *   Bit 0:  RA1 -> Note 72        Bit 4:  RC1 -> Note 76
 *   Bit 1:  RA3 -> Note 73        Bit 5:  RC3 -> Note 77
 *   Bit 2:  RA5 -> Note 74        Bit 6:  RC5 -> Note 78
 *   Bit 3:  RA7 -> Note 75
 *   Bit 7:  RD1 -> Note 79
 *   Bit 8:  RD3 -> Note 80
 *   Bit 9:  RD5 -> Note 81
 *   Bit 10: RD7 -> Note 82
 * 
 * Logic convention: Same as matrix rows.
 *   Active-low with pull-ups. Return 1 = pressed, 0 = released.
 * 
 * Return value: 11-bit packed discrete input state
 */
static uint16_t ReadDiscreteInputs(void)
{
    uint8_t portA = PORTA;
    uint8_t portC = PORTC;
    uint8_t portD = PORTD;
    
    uint16_t inputs = 0;
    
    // Port A discrete inputs (odd bits): RA1, RA3, RA5, RA7
    if (!(portA & 0x02)) inputs |= (1 << 0);   // RA1 -> bit 0
    if (!(portA & 0x08)) inputs |= (1 << 1);   // RA3 -> bit 1
    if (!(portA & 0x20)) inputs |= (1 << 2);   // RA5 -> bit 2
    if (!(portA & 0x80)) inputs |= (1 << 3);   // RA7 -> bit 3
    
    // Port C discrete inputs (odd bits): RC1, RC3, RC5
    if (!(portC & 0x02)) inputs |= (1 << 4);   // RC1 -> bit 4
    if (!(portC & 0x08)) inputs |= (1 << 5);   // RC3 -> bit 5
    if (!(portC & 0x20)) inputs |= (1 << 6);   // RC5 -> bit 6
    
    // Port D discrete inputs (odd bits): RD1, RD3, RD5, RD7
    if (!(portD & 0x02)) inputs |= (1 << 7);   // RD1 -> bit 7
    if (!(portD & 0x08)) inputs |= (1 << 8);   // RD3 -> bit 8
    if (!(portD & 0x20)) inputs |= (1 << 9);   // RD5 -> bit 9
    if (!(portD & 0x80)) inputs |= (1 << 10);  // RD7 -> bit 10
    
    return inputs;
}

/*============================================================================
 * READ EXPRESSION PEDAL ADC VALUE
 *============================================================================
 * 
 * Performs a single ADC conversion on ANE1 (RE1) and returns the result
 * scaled to ADC_STAGES stages (0 to ADC_STAGES-1) within the defined
 * voltage range.
 * 
 * The 10-bit ADC result (0-1023) is first clamped to the valid input
 * range of ADC_MIN to ADC_MAX. Values below the minimum clamp to
 * stage 0, values above clamp to stage (ADC_STAGES-1).
 * 
 * The clamped offset is then scaled using the fixed-point constant
 * computed at startup:
 * 
 *   offset = clamped_adc - ADC_MIN
 *   stage  = (offset * adcScaleK) >> 15
 * 
 * The result is clamped to (ADC_STAGES-1) to handle the boundary
 * case at the exact maximum input value.
 * 
 * Return value: 0 to (ADC_STAGES-1) quantized expression value
 */
static uint8_t ReadExpressionADC(void)
{
    // Start conversion
    ADCON0bits.ADGO = 1;
    
    // Wait for conversion to complete
    // Conversion takes 11 TAD + acquisition time = ~21us at 1.0 MHz ADC clock
    while (ADCON0bits.ADGO)
    {
        // Busy wait
    }
    
    // Read 10-bit right-justified result
    uint16_t raw = ((uint16_t)ADRESH << 8) | ADRESL;
    
    // Clamp to valid input range
    if (raw < ADC_MIN) raw = ADC_MIN;
    if (raw > ADC_MAX) raw = ADC_MAX;
    
    // Scale offset to stage via fixed-point multiply
    uint16_t offset = raw - ADC_MIN;
    uint8_t stage = (uint8_t)(((uint32_t)offset * adcScaleK) >> 15);
    
    // Clamp to max stage (handles boundary case at exact maximum)
    if (stage >= ADC_STAGES) stage = ADC_STAGES - 1;
    
    return stage;
}

/*============================================================================
 * SELECT COLUMN FOR MATRIX SCANNING
 *============================================================================
 * 
 * Drives the specified column LOW on PORTB and all others HIGH.
 * 
 * Column pin assignments on PORTB:
 *   Col 0: RB3 (bit 3)
 *   Col 1: RB5 (bit 5)
 *   Col 2: RB2 (bit 2)
 * 
 * Parameters:
 *   col - Column number (0, 1, or 2)
 */
static void SelectColumn(uint8_t col)
{
    // Drive all columns HIGH first (deselect all)
    LATB |= COL_ALL_MASK;
    
    // Drive selected column LOW (active)
    switch (col)
    {
        case 0: LATB &= ~COL0_MASK; break;  // RB3 = LOW
        case 1: LATB &= ~COL1_MASK; break;  // RB5 = LOW
        case 2: LATB &= ~COL2_MASK; break;  // RB2 = LOW
    }
}

/*============================================================================
 * DESELECT ALL COLUMNS
 *============================================================================
 * 
 * Sets all column outputs on PORTB HIGH (inactive state).
 * Called after scanning to reduce power and prevent ghosting.
 */
static void DeselectAllColumns(void)
{
    LATB |= COL_ALL_MASK;       // All columns HIGH (RB2, RB3, RB5)
}

/*============================================================================
 * SIMPLE BUSY-WAIT DELAY IN MICROSECONDS
 *============================================================================
 * 
 * At 64 MHz system clock:
 *   - Instruction cycle = 4 clock cycles = 62.5 ns
 *   - ~16 instruction cycles per microsecond
 * 
 * This loop provides approximately 1us per iteration with the NOPs.
 * The actual timing depends on compiler optimization settings.
 * For critical timing, use a hardware timer instead.
 */
static void DelayMicroseconds(uint16_t us)
{
    while (us--)
    {
        // ~16 instruction cycles for 1us at 64MHz (4 clocks/instruction)
        // Each NOP is 1 instruction cycle, loop overhead ~4 cycles
        __asm("NOP"); __asm("NOP"); __asm("NOP"); __asm("NOP");
        __asm("NOP"); __asm("NOP"); __asm("NOP"); __asm("NOP");
        __asm("NOP"); __asm("NOP"); __asm("NOP"); __asm("NOP");
    }
}

/*============================================================================
 * SEND MIDI BYTE
 *============================================================================
 * 
 * Sends a single byte via EUSART1.
 * Blocks until transmit buffer is ready before sending.
 * 
 * TX1IF (PIR3 bit 4) indicates when the transmit buffer is empty:
 *   TX1IF = 1: Buffer empty, ready to accept new data
 *   TX1IF = 0: Buffer full, wait before writing
 */
static void SendMIDIByte(uint8_t data)
{
    // Wait for transmit buffer empty
    while (!PIR3bits.TX1IF)
    {
        // Busy wait
    }
    
    // Write data to transmit register (clears TX1IF automatically)
    TX1REG = data;
}

/*============================================================================
 * SEND MIDI NOTE ON MESSAGE
 *============================================================================
 * 
 * MIDI Note On message format (3 bytes):
 *   Byte 1: Status byte = 1001nnnn (0x9n) where n = channel (0-15)
 *   Byte 2: Note number = 0nnnnnnn (0-127)
 *   Byte 3: Velocity = 0vvvvvvv (1-127; 0 = Note Off in running status)
 * 
 * For MIDI channel 1 (index 0): status = 0x90
 * Using maximum velocity 0x7F for all Note On messages.
 */
static void SendMIDINoteOn(uint8_t note)
{
    SendMIDIByte(NOTE_ON_STATUS);    // 0x90 for Channel 1
    SendMIDIByte(note);              // Note number (36-82)
    SendMIDIByte(VELOCITY_ON);       // 0x7F maximum velocity
}

/*============================================================================
 * SEND MIDI NOTE OFF MESSAGE
 *============================================================================
 * 
 * MIDI Note Off message format (3 bytes):
 *   Byte 1: Status byte = 1000nnnn (0x8n) where n = channel (0-15)
 *   Byte 2: Note number = 0nnnnnnn (0-127)
 *   Byte 3: Velocity = 0vvvvvvv (typically 0 or 64)
 * 
 * For MIDI channel 1 (index 0): status = 0x80
 * Using velocity 0x00 for Note Off.
 * 
 * Note: An alternative is Note On with velocity 0 (0x90 nn 00),
 * but we use explicit Note Off (0x80) for clarity and compatibility.
 */
static void SendMIDINoteOff(uint8_t note)
{
    SendMIDIByte(NOTE_OFF_STATUS);   // 0x80 for Channel 1
    SendMIDIByte(note);              // Note number (36-82)
    SendMIDIByte(VELOCITY_OFF);      // 0x00 velocity
}

/*============================================================================
 * SEND MIDI CONTROL CHANGE MESSAGE
 *============================================================================
 * 
 * MIDI Control Change message format (3 bytes):
 *   Byte 1: Status byte = 1011nnnn (0xBn) where n = channel (0-15)
 *   Byte 2: Controller number = 0ccccccc (0-127)
 *   Byte 3: Controller value = 0vvvvvvv (0-127)
 * 
 * For MIDI channel 1 (index 0): status = 0xB0
 */
static void SendMIDICC(uint8_t cc, uint8_t value)
{
    SendMIDIByte(CC_STATUS);         // 0xB0 for Channel 1
    SendMIDIByte(cc);                // Controller number
    SendMIDIByte(value);             // Controller value
}

/*============================================================================
 * SCAN MATRIX AND PROCESS KEY CHANGES
 *============================================================================
 * 
 * Performs a complete scan of all 3 matrix columns and processes any
 * key state changes. State changes are detected by direct comparison
 * with the previous scan state. The 8ms polling period provides
 * inherent debouncing for mechanical switches.
 * 
 * Scanning sequence (for each column):
 *   1. Drive column LOW (select)
 *   2. Wait for settling (~10us for switch capacitance)
 *   3. Read all 12 row inputs
 *   4. Drive column HIGH (deselect)
 *   5. Compare with previous state, send MIDI on change
 * 
 * MIDI Note Mapping:
 *   Note = (Column * 12) + Row + BASE_NOTE
 *   Col 0, Row 0  -> Note 36 (C2)
 *   Col 2, Row 11 -> Note 71 (B4)
 */
static void ScanMatrixAndProcess(void)
{
    static uint16_t prevState[NUM_COLS] = {0, 0, 0};
    
    uint8_t col;
    uint16_t currentReading;
    uint16_t changed;
    uint16_t pressedKeys;
    uint16_t releasedKeys;
    uint8_t row;
    uint8_t note;
    
    for (col = 0; col < NUM_COLS; col++)
    {
        SelectColumn(col);
        DelayMicroseconds(10);
        currentReading = ReadAllRows();
        DeselectAllColumns();
        
        changed = currentReading ^ prevState[col];
        
        if (changed)
        {
            pressedKeys  = changed & currentReading;
            releasedKeys = changed & ~currentReading;
            
            for (row = 0; row < NUM_ROWS; row++)
            {
                note = (col * NUM_ROWS) + row + BASE_NOTE;
                
                if (pressedKeys & ((uint16_t)1 << row))
                {
                    SendMIDINoteOn(note);
                }
                else if (releasedKeys & ((uint16_t)1 << row))
                {
                    SendMIDINoteOff(note);
                }
            }
            
            prevState[col] = currentReading;
        }
    }
}

/*============================================================================
 * SCAN DISCRETE INPUTS AND PROCESS CHANGES
 *============================================================================
 * 
 * Reads all 11 discrete switch inputs and sends MIDI Note On/Off for
 * any state changes. Same direct-comparison approach as matrix scanning.
 * 
 * MIDI Note Mapping:
 *   Bit 0  (RA1) -> Note 72       Bit 4  (RC1) -> Note 76
 *   Bit 1  (RA3) -> Note 73       Bit 5  (RC3) -> Note 77
 *   Bit 2  (RA5) -> Note 74       Bit 6  (RC5) -> Note 78
 *   Bit 3  (RA7) -> Note 75
 *   Bit 7  (RD1) -> Note 79
 *   Bit 8  (RD3) -> Note 80
 *   Bit 9  (RD5) -> Note 81
 *   Bit 10 (RD7) -> Note 82
 */
static void ScanDiscreteAndProcess(void)
{
    static uint16_t prevState = 0;
    
    uint16_t currentReading;
    uint16_t changed;
    uint16_t pressedKeys;
    uint16_t releasedKeys;
    uint8_t i;
    uint8_t note;
    
    currentReading = ReadDiscreteInputs();
    changed = currentReading ^ prevState;
    
    if (changed)
    {
        pressedKeys  = changed & currentReading;
        releasedKeys = changed & ~currentReading;
        
        for (i = 0; i < NUM_DISCRETE; i++)
        {
            note = i + DISCRETE_BASE;
            
            if (pressedKeys & ((uint16_t)1 << i))
            {
                SendMIDINoteOn(note);
            }
            else if (releasedKeys & ((uint16_t)1 << i))
            {
                SendMIDINoteOff(note);
            }
        }
        
        prevState = currentReading;
    }
}

/*============================================================================
 * SCAN EXPRESSION PEDAL AND PROCESS CHANGES
 *============================================================================
 * 
 * Reads the expression pedal ADC value (quantized to 0 through
 * ADC_STAGES-1) and sends MIDI CC 7 messages for any stage changes.
 * 
 * When the stage value changes, ALL intermediate stages between the
 * previous and current value are reported sequentially. For example,
 * if the previous stage was 5 and the current stage is 8, three CC
 * messages are sent: value 6, value 7, value 8.
 * 
 * This ensures that the receiving device sees every stage transition,
 * even if the physical pedal moves faster than the 8ms scan rate.
 * 
 * CC value is sent directly as 0 to (ADC_STAGES-1).
 * 
 * Worst case: (ADC_STAGES-1) intermediate messages * 3 bytes *
 * 320us/byte. At 32 stages this is 29.8ms, which may span multiple
 * scan periods but is acceptable for expression pedal response.
 */
static void ScanExpressionAndProcess(void)
{
    static uint8_t prevStage = 0xFF;    // 0xFF = uninitialized
    
    uint8_t currentStage = ReadExpressionADC();
    
    // First read after power-up: send current position, no intermediates
    if (prevStage == 0xFF)
    {
        SendMIDICC(CC_NUMBER, currentStage);
        prevStage = currentStage;
        return;
    }
    
    if (currentStage != prevStage)
    {
        if (currentStage > prevStage)
        {
            // Pedal moving up: report each intermediate stage ascending
            uint8_t stage;
            for (stage = prevStage + 1; stage <= currentStage; stage++)
            {
                SendMIDICC(CC_NUMBER, stage);
            }
        }
        else
        {
            // Pedal moving down: report each intermediate stage descending
            uint8_t stage;
            for (stage = prevStage - 1; stage >= currentStage; stage--)
            {
                SendMIDICC(CC_NUMBER, stage);
                if (stage == 0) break;  // Prevent uint8_t underflow
            }
        }
        
        prevStage = currentStage;
    }
}

/*============================================================================
 * MAIN FUNCTION
 *============================================================================
 * 
 * Program flow:
 *   1. Initialize MCC-generated modules (oscillator, timer, basic UART)
 *   2. Reconfigure pins for matrix, discrete inputs, and analog
 *   3. Reconfigure UART for correct MIDI baud rate (31250) and pin (RC7)
 *   4. Initialize ADC for expression pedal
 *   5. Compute ADC scaling constant from configuration defines
 *   6. Main loop: poll Timer0 overflow flag, scan all inputs on each timeout
 * 
 * Timer0 Configuration (from MCC):
 *   - Clock source: FOSC/4 = 16 MHz (at 64 MHz system clock)
 *   - Prescaler: 1:512 -> 31.25 kHz timer tick (32 us period)
 *   - Mode: 8-bit with period register (TMR0H)
 *   - Period register TMR0H = 249
 *   - Overflow period = (TMR0H + 1) * prescale / (FOSC/4)
 *                     = 250 * 512 / 16,000,000
 *                     = 128,000 / 16,000,000
 *                     = 0.008 seconds = 8 ms
 * 
 * Timing Analysis:
 *   - Matrix scan: 3 columns * ~15us each = ~45us
 *   - Discrete scan: ~5us (single port read cycle)
 *   - ADC conversion: ~21us
 *   - Total scan overhead: ~71us << 8ms period
 *   - MIDI message (3 bytes): 960us at 31250 baud
 *   - Response latency: 8ms worst case (input change to MIDI out)
 */
void main(void)
{
    // Initialize MCC-generated modules
    SYSTEM_Initialize();
    
    // Reconfigure pins for key matrix, discrete inputs, and analog
    InitializePins();
    
    // Reconfigure UART for MIDI: 31250 baud, TX on RC7
    InitializeUART();
    
    // Initialize ADC for expression pedal on RE1 (ANE1)
    InitializeADC();
    
    // Compute ADC scaling constant from ADC_MIN, ADC_MAX, ADC_STAGES
    InitializeADCScaling();
    
    // Initialize columns to inactive (HIGH) state
    DeselectAllColumns();
    
    // Clear timer overflow flag before entering main loop
    PIR0bits.TMR0IF = 0;
    
    // Main loop - polled timer operation
    while (1)
    {
        if (PIR0bits.TMR0IF)
        {
            PIR0bits.TMR0IF = 0;
            
            // Scan all input sources and send MIDI messages
            ScanMatrixAndProcess();
            ScanDiscreteAndProcess();
            ScanExpressionAndProcess();
        }
    }
}

/*============================================================================
 * END OF FILE
 *============================================================================*/