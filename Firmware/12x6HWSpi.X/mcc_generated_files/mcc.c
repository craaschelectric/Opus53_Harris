/**
  @Generated PIC10 / PIC12 / PIC16 / PIC18 MCUs Source File

  @Company:
    Craasch Electric

  @File Name:
    mcc.c

  @Summary:
    System initialization, SPI configuration, and matrix scanning 
    for 12x6 keyboard scanner with hardware SPI bus interface
*/

#include "mcc.h"

// Bus protocol variables
uint8_t BaseAddress = 0;            // Starting bit position (0 or 64)
uint8_t BitCount = 64;              // Number of bits this device owns
uint8_t EndAddress = 63;            // BaseAddress + BitCount - 1

// SPI output buffer (byte-oriented for hardware SPI)
// Data is transmitted MSB first per byte, byte 0 first
volatile uint8_t SPIOutputBuffer[SPI_BUFFER_SIZE] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// Frame state tracking
volatile uint16_t FrameBitPosition = 0;     // Current bit position in frame (0-255)
volatile uint8_t SPIByteIndex = 0;          // Current byte being shifted (0-7 for our data)
volatile bool FrameInProgress = false;      // True while processing a frame

// Legacy compatibility (for ScanMatrix)
uint64_t CurrentByteState[2] = {0, 0};
uint64_t WorkingByteState[2] = {0, 0};

// Temporary variables (legacy)
uint64_t temp = 0;
uint64_t temp2 = 0;
int i = 0;
int j = 0;

void SYSTEM_Initialize(void)
{
    INTERRUPT_Initialize();
    PMD_Initialize();
    PIN_MANAGER_Initialize();
    OSCILLATOR_Initialize();
    SPI1_Initialize();
}

void OSCILLATOR_Initialize(void)
{
    // NOSC HFINTOSC; NDIV 1; 
    OSCCON1 = 0x60;
    // CSWHOLD may proceed; SOSCPWR Low power; 
    OSCCON3 = 0x00;
    // MFOEN disabled; LFOEN disabled; ADOEN disabled; SOSCEN disabled; EXTOEN disabled; HFOEN disabled; 
    OSCEN = 0x00;
    // HFFRQ 64_MHz; 
    OSCFRQ = 0x08;
    // TUN 0; 
    OSCTUNE = 0x00;
}

void PMD_Initialize(void)
{
    // Enable all peripheral modules
    PMD0 = 0x00;
    PMD1 = 0x00;
    PMD2 = 0x00;
    PMD3 = 0x00;
    PMD4 = 0x00;
    PMD5 = 0x00;
}

/**
 * @Summary
 *   Initialize SPI1 as slave for bus communication
 * @Description
 *   Configures SPI1 in slave mode:
 *   - Clock from external SCK pin (bus CLK)
 *   - Data shifts on clock edges
 *   - SDO outputs data from shift register
 *   - SDI receives data (not used in keyboard scanner)
 *   - No SS pin - we use SYNC for frame sync instead
 *   
 *   Note: TRIS on SDO pin controls when we actually drive the bus.
 *   Push-pull output when TRIS=0, tri-state when TRIS=1.
 *   Only one device should drive at a time (non-overlapping address ranges).
 */
void SPI1_Initialize(void)
{
    // Disable SPI during configuration
    SSP1CON1bits.SSPEN = 0;
    
    // SSP1STAT: SPI Status Register
    // SMP = 0: Sample at middle (required for slave mode)
    // CKE = 1: Transmit on transition from active to idle (falling edge)
    //          This means data is set up on rising edge, valid on falling edge
    SSP1STAT = 0x40;    // CKE=1, SMP=0
    
    // SSP1CON1: SPI Control Register 1
    // SSPEN = 0: Disabled (will enable after config)
    // CKP = 0: Clock idle state is LOW
    // SSPM<3:0> = 0100: SPI Slave mode, clock = SCK pin, SS pin disabled
    SSP1CON1 = 0x04;    // Slave mode, SS disabled, CKP=0
    
    // SSP1CON3: SPI Control Register 3
    // BOEN = 0: Buffer overflow will set SSPOV
    SSP1CON3 = 0x00;
    
    // Clear the receive buffer
    uint8_t dummy = SSP1BUF;
    (void)dummy;
    
    // Clear any overflow condition
    SSP1CON1bits.SSPOV = 0;
    
    // Pre-load with inactive state (all keys released = 0xFF if active low)
    // For this keyboard scanner, pressed = 1, not pressed = 0
    // So default is 0x00
    SSP1BUF = 0x00;
    
    // Enable SPI
    SSP1CON1bits.SSPEN = 1;
}

/**
 * @Summary
 *   Converts 72-bit scan result to byte buffer for SPI transmission
 * @Description
 *   Takes the scan result from CurrentByteState[0] (bits 0-63) and
 *   CurrentByteState[1] (bits 64-71) and packs into SPIOutputBuffer[0-8].
 *   
 *   The SPI module transmits MSB first within each byte.
 *   Bit ordering:
 *     SPIOutputBuffer[0] bits 7-0 = Frame bits 7-0 (reversed)
 *     SPIOutputBuffer[1] bits 7-0 = Frame bits 15-8 (reversed)
 *     ...
 *     SPIOutputBuffer[8] bits 7-0 = Frame bits 71-64 (reversed)
 *   
 *   This matches the Teensy's expected bit ordering where
 *   bit 0 of the frame is transmitted first.
 */
void PrepareOutputBuffer(void)
{
    uint64_t scanData0 = CurrentByteState[0];  // Bits 0-63
    uint64_t scanData1 = CurrentByteState[1];  // Bits 64-71 (only low byte used)
    
    // Pack first 8 bytes from CurrentByteState[0]
    for (uint8_t i = 0; i < 8; i++)
    {
        // Extract each byte and reverse bit order for SPI MSB-first transmission
        uint8_t srcByte = (uint8_t)(scanData0 >> (i * 8));
        
        // Reverse bits so bit 0 of frame comes out first from SPI
        // SPI sends MSB first, but we want LSB first in the frame
        uint8_t reversed = 0;
        reversed |= ((srcByte & 0x01) << 7);
        reversed |= ((srcByte & 0x02) << 5);
        reversed |= ((srcByte & 0x04) << 3);
        reversed |= ((srcByte & 0x08) << 1);
        reversed |= ((srcByte & 0x10) >> 1);
        reversed |= ((srcByte & 0x20) >> 3);
        reversed |= ((srcByte & 0x40) >> 5);
        reversed |= ((srcByte & 0x80) >> 7);
        
        SPIOutputBuffer[i] = reversed;
    }
    
    // Pack 9th byte from CurrentByteState[1] (bits 64-71)
    uint8_t srcByte = (uint8_t)(scanData1 & 0xFF);
    
    // Reverse bits
    uint8_t reversed = 0;
    reversed |= ((srcByte & 0x01) << 7);
    reversed |= ((srcByte & 0x02) << 5);
    reversed |= ((srcByte & 0x04) << 3);
    reversed |= ((srcByte & 0x08) << 1);
    reversed |= ((srcByte & 0x10) >> 1);
    reversed |= ((srcByte & 0x20) >> 3);
    reversed |= ((srcByte & 0x40) >> 5);
    reversed |= ((srcByte & 0x80) >> 7);
    
    SPIOutputBuffer[8] = reversed;
}

/**
 * @Summary
 *   Reads all 12 row inputs and returns as a 16-bit value
 * @Description
 *   Row mapping:
 *     Bit 0:  RA0 (Row 0)
 *     Bit 1:  RC0 (Row 1)
 *     Bit 2:  RA1 (Row 2)
 *     Bit 3:  RC1 (Row 3)
 *     Bit 4:  RA2 (Row 4)
 *     Bit 5:  RC2 (Row 5)
 *     Bit 6:  RA3 (Row 6)
 *     Bit 7:  RC3 (Row 7)
 *     Bit 8:  RA4 (Row 8)
 *     Bit 9:  RC4 (Row 9)
 *     Bit 10: RA5 (Row 10)
 *     Bit 11: RC5 (Row 11)
 *   
 *   Key pressed = row reads LOW (due to pullups and active-low column drive)
 *   Return value: 1 = key pressed, 0 = key not pressed
 */
static uint16_t ReadRows(void)
{
    uint16_t rows = 0;
    
    // Read each row pin - note: key pressed = LOW, so we invert
    // Row 0: RA0
    if (PORTAbits.RA0 == 0) rows |= (1 << 0);
    // Row 1: RC0
    if (PORTCbits.RC0 == 0) rows |= (1 << 1);
    // Row 2: RA1
    if (PORTAbits.RA1 == 0) rows |= (1 << 2);
    // Row 3: RC1
    if (PORTCbits.RC1 == 0) rows |= (1 << 3);
    // Row 4: RA2
    if (PORTAbits.RA2 == 0) rows |= (1 << 4);
    // Row 5: RC2
    if (PORTCbits.RC2 == 0) rows |= (1 << 5);
    // Row 6: RA3
    if (PORTAbits.RA3 == 0) rows |= (1 << 6);
    // Row 7: RC3
    if (PORTCbits.RC3 == 0) rows |= (1 << 7);
    // Row 8: RA4
    if (PORTAbits.RA4 == 0) rows |= (1 << 8);
    // Row 9: RC4
    if (PORTCbits.RC4 == 0) rows |= (1 << 9);
    // Row 10: RA5
    if (PORTAbits.RA5 == 0) rows |= (1 << 10);
    // Row 11: RC5
    if (PORTCbits.RC5 == 0) rows |= (1 << 11);
    
    return rows;
}

/**
 * @Summary
 *   Set all column outputs high (inactive)
 */
static void AllColumnsHigh(void)
{
    LATDbits.LATD1 = 1;  // Col 0
    LATDbits.LATD5 = 1;  // Col 1
    LATDbits.LATD2 = 1;  // Col 2
    LATDbits.LATD6 = 1;  // Col 3
    LATDbits.LATD3 = 1;  // Col 4
    LATDbits.LATD7 = 1;  // Col 5
}

/**
 * @Summary
 *   Drive the specified column low
 * @Param col
 *   Column number (0-5)
 */
static void DriveColumnLow(uint8_t col)
{
    switch (col) {
        case 0: LATDbits.LATD1 = 0; break;
        case 1: LATDbits.LATD5 = 0; break;
        case 2: LATDbits.LATD2 = 0; break;
        case 3: LATDbits.LATD6 = 0; break;
        case 4: LATDbits.LATD3 = 0; break;
        case 5: LATDbits.LATD7 = 0; break;
    }
}

/**
 * @Summary
 *   Scans the complete keyboard matrix and direct inputs
 * @Description
 *   Scans 5 full columns (12 rows each), 1 partial column (1 row),
 *   and 8 direct inputs.
 *   Stores 72-bit result in CurrentByteState[0] and CurrentByteState[1].
 *   
 *   Bit ordering in output:
 *     Bits 0-11:  Column 0, Rows 0-11
 *     Bits 12-23: Column 1, Rows 0-11
 *     Bits 24-35: Column 2, Rows 0-11
 *     Bits 36-47: Column 3, Rows 0-11
 *     Bits 48-59: Column 4, Rows 0-11
 *     Bit 60:     Column 5, Row 0 only
 *     Bit 61:     PA6 (active low -> 1 if low)
 *     Bit 62:     PA7 (active low -> 1 if low)
 *     Bit 63:     PC6 (active low -> 1 if low)
 *     Bit 64:     PC7 (active low -> 1 if low)
 *     Bit 65:     RB0 (active low -> 1 if low)
 *     Bit 66:     RB1 (active low -> 1 if low)
 *     Bit 67:     RD0 (active low -> 1 if low)
 *     Bit 68:     RD4 (active low -> 1 if low)
 *     Bits 69-71: Padding (always 0)
 */
void ScanMatrix(void)
{
    uint64_t scanResult = 0;
    uint16_t rowData;
    uint8_t col;
    uint8_t bitPosition = 0;
    
    // Start with all columns inactive (high)
    AllColumnsHigh();
    
    // Small delay for pullups to settle
    __delay_us(2);
    
    // Scan columns 0-4 (full 12 rows each)
    for (col = 0; col < 5; col++) {
        // Drive this column low
        AllColumnsHigh();
        DriveColumnLow(col);
        
        // Small delay for signals to settle
        __delay_us(5);
        
        // Read all row inputs
        rowData = ReadRows();
        
        // Pack 12 bits into result
        scanResult |= ((uint64_t)(rowData & 0x0FFF)) << bitPosition;
        bitPosition += 12;
    }
    
    // Scan column 5 (only Row 0)
    AllColumnsHigh();
    DriveColumnLow(5);
    __delay_us(5);
    rowData = ReadRows();
    
    // Pack only 1 bit (Row 0) into result at bit position 60
    if (rowData & 0x0001) {
        scanResult |= (1ULL << 60);
    }
    
    // Deactivate all columns
    AllColumnsHigh();
    
    // Store matrix scan result in CurrentByteState[0] (bits 0-63)
    CurrentByteState[0] = scanResult;
    
    // Read direct inputs (active low -> output 1 if low)
    // These go into CurrentByteState[1] as bits 0-7 (which are frame bits 64-71)
    uint64_t directInputs = 0;
    
    // Bit 61 (frame bit, stored as bit 0 of CurrentByteState[1] shifted by -64): PA6
    if (PORTAbits.RA6 == 0) {
        directInputs |= (1ULL << 0);  // Frame bit 64
    }
    
    // Bit 62: PA7
    if (PORTAbits.RA7 == 0) {
        directInputs |= (1ULL << 1);  // Frame bit 65
    }
    
    // Bit 63: PC6
    if (PORTCbits.RC6 == 0) {
        directInputs |= (1ULL << 2);  // Frame bit 66
    }
    
    // Bit 64: PC7
    if (PORTCbits.RC7 == 0) {
        directInputs |= (1ULL << 3);  // Frame bit 67
    }
    
    // Bit 65: RB0
    if (PORTBbits.RB0 == 0) {
        directInputs |= (1ULL << 4);  // Frame bit 68
    }
    
    // Bit 66: RB1
    if (PORTBbits.RB1 == 0) {
        directInputs |= (1ULL << 5);  // Frame bit 69
    }
    
    // Bit 67: RD0
    if (PORTDbits.RD0 == 0) {
        directInputs |= (1ULL << 6);  // Frame bit 70
    }
    
    // Bit 68: RD4
    if (PORTDbits.RD4 == 0) {
        directInputs |= (1ULL << 7);  // Frame bit 71
    }
    
    // Store direct inputs in CurrentByteState[1]
    CurrentByteState[1] = directInputs;
}

/**
 End of File
*/
