/**
  @Generated PIC10 / PIC12 / PIC16 / PIC18 MCUs Source File

  @Company:
    Craasch Electric

  @File Name:
    mcc.c

  @Summary:
    System initialization and matrix scanning for 12x6 keyboard scanner (68-bit)
*/

#include "mcc.h"

// Bus protocol variables
int BaseAddress = BASE_ADDRESS;     // From mcc.h define
uint8_t StartAddress = 0;
uint8_t EndAddress = 67;            // 68 bits: 0-67
bool InputConfig = true;            // true = we output data to bus
uint64_t CurrentByteState[2] = {0, 0};  // [0] = bits 0-63, [1] = bits 64-67
uint64_t WorkingByteState[2] = {0, 0};
uint64_t MaskByte = 0;
uint64_t InitialMaskByte = 0x8000000000000000ULL;
int ClockCount = 0;
int CurrentStateSync = 0;
int CurrentStateCLK = 0;

// Temporary variables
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
    if(REVERSE_BITS){
    // Read each row pin - note: key pressed = LOW, so we invert
    if (PORTAbits.RA0 == 0) rows |= (1 << 11);   // Row 0
    if (PORTCbits.RC0 == 0) rows |= (1 << 10);   // Row 1
    if (PORTAbits.RA1 == 0) rows |= (1 << 9);   // Row 2
    if (PORTCbits.RC1 == 0) rows |= (1 << 8);   // Row 3
    if (PORTAbits.RA2 == 0) rows |= (1 << 7);   // Row 4
    if (PORTCbits.RC2 == 0) rows |= (1 << 6);   // Row 5
    if (PORTAbits.RA3 == 0) rows |= (1 << 5);   // Row 6
    if (PORTCbits.RC3 == 0) rows |= (1 << 4);   // Row 7
    if (PORTAbits.RA4 == 0) rows |= (1 << 3);   // Row 8
    if (PORTCbits.RC4 == 0) rows |= (1 << 2);   // Row 9
    if (PORTAbits.RA5 == 0) rows |= (1 << 1);  // Row 10
    if (PORTCbits.RC5 == 0) rows |= (1 << 0);  // Row 11
    }
    else
    {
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
        
    }
    return rows;
}

/**
 * @Summary
 *   Reads the 4 extra input pins (RA6, RA7, RC6, RC7)
 * @Returns
 *   4-bit value with extra inputs (active low, inverted to active high)
 *     Bit 0: RA6
 *     Bit 1: RA7
 *     Bit 2: RC6
 *     Bit 3: RC7
 */
static uint8_t ReadExtraInputs(void)
{
    uint8_t extra = 0;
    
    // Read extra inputs - active LOW, invert to active HIGH
    if (PORTAbits.RA6 == 0) extra |= (1 << 0);  // Bit 64
    if (PORTAbits.RA7 == 0) extra |= (1 << 1);  // Bit 65
    if (PORTCbits.RC6 == 0) extra |= (1 << 2);  // Bit 66
    if (PORTCbits.RC7 == 0) extra |= (1 << 3);  // Bit 67
    
    return extra;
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
 *   Scans the complete keyboard matrix and extra inputs
 * @Description
 *   Scans all 6 columns, reading 12 rows each (4 rows on last column).
 *   Also reads the 4 extra direct inputs.
 *   Stores 68-bit result: CurrentByteState[0] = bits 0-63, CurrentByteState[1] = bits 64-67
 *   
 *   Bit ordering in output:
 *     Bits 0-11:  Column 0, Rows 0-11
 *     Bits 12-23: Column 1, Rows 0-11
 *     Bits 24-35: Column 2, Rows 0-11
 *     Bits 36-47: Column 3, Rows 0-11
 *     Bits 48-59: Column 4, Rows 0-11
 *     Bits 60-63: Column 5, Rows 0-3
 *     Bit 64: RA6
 *     Bit 65: RA7
 *     Bit 66: RC6
 *     Bit 67: RC7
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
    
    // Scan column 5 (only 4 rows)
    AllColumnsHigh();
    DriveColumnLow(5);
    __delay_us(5);
    rowData = ReadRows();
    
    // Pack only 4 bits (rows 0-3) into result
    scanResult |= ((uint64_t)(rowData & 0x000F)) << bitPosition;
    
    // Deactivate all columns
    AllColumnsHigh();
    
    // Store matrix result (bits 0-63)
    CurrentByteState[0] = scanResult;
    
    // Read and store extra inputs (bits 64-67)
    CurrentByteState[1] = (uint64_t)ReadExtraInputs();
}

/**
 End of File
*/
