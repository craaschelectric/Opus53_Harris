/**
  Generated Main Source File

  Company:
    Craasch Electric

  File Name:
    main.c

  Summary:
    12x6 Matrix Keyboard Scanner for PIC18F46Q10 with Hardware SPI
    
  Description:
    Scans a 12-row by 6-column keyboard matrix (partial last column)
    plus 4 direct inputs, outputting 72 bits of state data to a 
    multi-drop serial bus using hardware SPI.
    
    Matrix Configuration:
    ======================
    Rows (12 inputs with internal pullups - directly read):
        Row 0:  RA0     Row 6:  RA3
        Row 1:  RC0     Row 7:  RC3
        Row 2:  RA1     Row 8:  RA4
        Row 3:  RC1     Row 9:  RC4
        Row 4:  RA2     Row 10: RA5
        Row 5:  RC2     Row 11: RC5
    
    Columns (6 outputs - directly driven):
        Col 0: RD1      Col 3: RD6
        Col 1: RD5      Col 4: RD3
        Col 2: RD2      Col 5: RD7 (only Row 0 connected)
    
    Direct Inputs (active low -> output 1 if low):
        PA6, PA7, PC6, PC7, RB0, RB1, RD0, RD4
    
    Output: 72 bits total
        Bits 0-59:  Matrix columns 0-4 (12 rows each)
        Bit 60:     Matrix column 5, Row 0 only
        Bit 61:     PA6 direct input
        Bit 62:     PA7 direct input
        Bit 63:     PC6 direct input
        Bit 64:     PC7 direct input
        Bit 65:     RB0 direct input
        Bit 66:     RB1 direct input
        Bit 67:     RD0 direct input
        Bit 68:     RD4 direct input
        Bits 69-71: Padding (always 0)
    
    Bus Signals (Hardware SPI via PPS):
        CLK:    RB5 (SCK1 input, IOC falling edge for TRIS control)
        SYNC:   RB2 (IOC rising edge for frame sync)
        PEROUT: RB4 (SDO1 output, TRIS-gated, push-pull)
        MSTOUT: RB3 (SDI1 input - directly connected for master data)
    
    Address Selection:
        Base address is hardcoded (default 0)
        Modify BaseAddress in code if needed for multi-device setup
    
    Hardware SPI Operation:
    =======================
    - SPI1 configured as slave, clocked by external bus CLK
    - SYNC rising edge: latch scan data, preload SPI buffer, reset counters
    - CLK falling edge: update TRIS to gate output for next bit
    - Push-pull SDO when driving, tri-state when not in address window
    
    Frame Timing (2ms / 256 bits):
    - Bit period: ~7.8 µs
    - ISR has ~3.9 µs between falling edge and next rising edge
    - Plenty of margin for TRIS control at 64 MHz (62.5 ns/instruction)
*/

#include "mcc_generated_files/mcc.h"

/*
                         Main application
 */
void main(void)
{
    // Initialize the device (includes SPI1 initialization)
    SYSTEM_Initialize();

    // Enable the Global Interrupts
    INTERRUPT_GlobalInterruptEnable();

    // Enable the Peripheral Interrupts
    INTERRUPT_PeripheralInterruptEnable();
    
    // Small delay for power-up stabilization and pullups to settle
    __delay_ms(10);
    
    // Set base address (hardcoded since RC7 is now used as direct input)
    // Change this value for different devices on the bus
    BaseAddress = 0;
    
    // Configure for 72 bits of data (9 bytes)
    // 12 rows x 5 columns + 1 row on column 5 + 8 direct inputs = 69 bits
    // Padded to 72 bits (9 bytes) for byte alignment
    BitCount = 72;
    EndAddress = BaseAddress + BitCount - 1;
    
    // Initialize scan state
    CurrentByteState[0] = 0;
    CurrentByteState[1] = 0;
    
    // Clear SPI output buffer (all keys released)
    for (uint8_t i = 0; i < SPI_BUFFER_SIZE; i++) {
        SPIOutputBuffer[i] = 0x00;
    }
    
    // Do an initial scan and prepare output buffer
    ScanMatrix();
    PrepareOutputBuffer();
    
    // Main loop
    // The actual bus communication is handled entirely by interrupts:
    // - SYNC rising edge: preloads SPI buffer with current scan data
    // - CLK falling edge: controls TRIS for output gating
    // Main loop just keeps scanning the matrix
    while (1)
    {
        // Continuously scan the keyboard matrix and direct inputs
        // This updates CurrentByteState[0] and CurrentByteState[1] with fresh scan data
        ScanMatrix();
        
        // Prepare output buffer for next frame
        // This converts the 72-bit scan result to 9-byte SPI buffer
        // The ISR will pick this up on the next SYNC pulse
        PrepareOutputBuffer();
        
        // Optional: Add a small delay to control scan rate
        // At 64 MHz, the scan loop runs very fast
        // 100 µs delay gives ~10,000 scans/second, more than enough
        __delay_us(100);
    }
}

/**
 End of File
*/
