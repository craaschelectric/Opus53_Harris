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

// Scan result storage (used by ScanMatrix, read by PrepareOutputBuffer)
uint64_t CurrentByteState[2] = {0, 0};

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
 *   - No SS pin - we use SYNC for frame sync instead
 *   
 *   TRIS on SDO pin controls when we drive the bus.
 *   Push-pull output when TRIS=0, tri-state when TRIS=1.
 */
void SPI1_Initialize(void)
{
    // Disable SPI during configuration
    SSP1CON1bits.SSPEN = 0;
    
    // SSP1STAT: SPI Status Register
    // SMP = 0: Sample at middle (required for slave mode)
    // CKE = 1: Transmit on transition from active to idle (falling edge)
    SSP1STAT = 0x40;    // CKE=1, SMP=0
    
    // SSP1CON1: SPI Control Register 1
    // CKP = 0: Clock idle state is LOW
    // SSPM<3:0> = 0100: SPI Slave mode, clock = SCK pin, SS pin disabled
    SSP1CON1 = 0x04;    // Slave mode, SS disabled, CKP=0
    
    // SSP1CON3: SPI Control Register 3
    SSP1CON3 = 0x00;
    
    // Clear the receive buffer
    uint8_t dummy = SSP1BUF;
    (void)dummy;
    
    // Clear any overflow condition
    SSP1CON1bits.SSPOV = 0;
    
    // Pre-load with inactive state
    SSP1BUF = 0x00;
    
    // Enable SPI
    SSP1CON1bits.SSPEN = 1;
}

/**
 * @Summary
 *   Reads all 12 row inputs and returns as a 16-bit value
 * @Description
 *   Key pressed = row reads LOW (due to pullups and active-low column drive)
 *   Return value: 1 = key pressed, 0 = key not pressed
 */
static uint16_t ReadRows(void)
{
    uint16_t rows = 0;
    
    // Read each row pin - key pressed = LOW, so we invert
    if (PORTAbits.RA0 == 0) rows |= (1 << 0);   // Row 0
    if (PORTCbits.RC0 == 0) rows |= (1 << 1);   // Row 1
    if (PORTAbits.RA1 == 0) rows |= (1 << 2);   // Row 2
    if (PORTCbits.RC1 == 0) rows |= (1 << 3);   // Row 3
    if (PORTAbits.RA2 == 0) rows |= (1 << 4);   // Row 4
    if (PORTCbits.RC2 == 0) rows |= (1 << 5);   // Row 5
    if (PORTAbits.RA3 == 0) rows |= (1 << 6);   // Row 6
    if (PORTCbits.RC3 == 0) rows |= (1 << 7);   // Row 7
    if (PORTAbits.RA4 == 0) rows |= (1 << 8);   // Row 8
    if (PORTCbits.RC4 == 0) rows |= (1 << 9);   // Row 9
    if (PORTAbits.RA5 == 0) rows |= (1 << 10);  // Row 10
    if (PORTCbits.RC5 == 0) rows |= (1 << 11);  // Row 11
    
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
 *   Scans the keyboard matrix and direct inputs
 * @Description
 *   Bit ordering in output:
 *     Bits 0-59:  Columns 0-4, Rows 0-11 (12 bits each)
 *     Bit 60:     Column 5, Row 0 only
 *     Bit 61:     PA6 (active low -> 1 if low)
 *     Bit 62:     PA7
 *     Bit 63:     PC6
 *     Bit 64:     PC7
 *     Bit 65:     RB0
 *     Bit 66:     RB1
 *     Bit 67:     RD0
 *     Bit 68:     RD4
 *     Bits 69-71: Padding (always 0)
 *   
 *   Result stored in CurrentByteState[0] (bits 0-63) and 
 *   CurrentByteState[1] (bits 64-71).
 */
void ScanMatrix(void)
{
    uint64_t scanResult = 0;
    uint16_t rowData;
    uint8_t bitPosition = 0;
    
    AllColumnsHigh();
    __delay_us(2);
    
    // Scan columns 0-4 (full 12 rows each)
    for (uint8_t col = 0; col < 5; col++) {
        AllColumnsHigh();
        DriveColumnLow(col);
        __delay_us(5);
        
        rowData = ReadRows();
        scanResult |= ((uint64_t)(rowData & 0x0FFF)) << bitPosition;
        bitPosition += 12;
    }
    
    // Scan column 5 (only Row 0)
    AllColumnsHigh();
    DriveColumnLow(5);
    __delay_us(5);
    rowData = ReadRows();
    
    if (rowData & 0x0001) {
        scanResult |= (1ULL << 60);
    }
    
    AllColumnsHigh();
    
    // Store matrix result (bits 0-63)
    CurrentByteState[0] = scanResult;
    
    // Read direct inputs (active low -> output 1 if low)
    // Stored in CurrentByteState[1] as bits 0-7 (frame bits 64-71)
    uint64_t directInputs = 0;
    
    if (PORTAbits.RA6 == 0) directInputs |= (1ULL << 0);  // PA6 -> bit 64
    if (PORTAbits.RA7 == 0) directInputs |= (1ULL << 1);  // PA7 -> bit 65
    if (PORTCbits.RC6 == 0) directInputs |= (1ULL << 2);  // PC6 -> bit 66
    if (PORTCbits.RC7 == 0) directInputs |= (1ULL << 3);  // PC7 -> bit 67
    if (PORTBbits.RB0 == 0) directInputs |= (1ULL << 4);  // RB0 -> bit 68
    if (PORTBbits.RB1 == 0) directInputs |= (1ULL << 5);  // RB1 -> bit 69
    if (PORTDbits.RD0 == 0) directInputs |= (1ULL << 6);  // RD0 -> bit 70
    if (PORTDbits.RD4 == 0) directInputs |= (1ULL << 7);  // RD4 -> bit 71
    
    CurrentByteState[1] = directInputs;
}

/**
 * @Summary
 *   Converts 72-bit scan result to 9-byte SPI output buffer
 * @Description
 *   SPI transmits MSB first, but frame expects LSB first,
 *   so bits are reversed within each byte.
 */
void PrepareOutputBuffer(void)
{
    extern volatile uint8_t SPIOutputBuffer[];
    
    uint64_t scanData0 = CurrentByteState[0];  // Bits 0-63
    uint64_t scanData1 = CurrentByteState[1];  // Bits 64-71
    
    // Pack first 8 bytes from CurrentByteState[0]
    for (uint8_t i = 0; i < 8; i++)
    {
        uint8_t srcByte = (uint8_t)(scanData0 >> (i * 8));
        
        // Reverse bits for SPI MSB-first transmission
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
    
    // Pack 9th byte from CurrentByteState[1]
    uint8_t srcByte = (uint8_t)(scanData1 & 0xFF);
    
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
 End of File
*/
