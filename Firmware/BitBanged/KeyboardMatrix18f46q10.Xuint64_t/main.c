/**
  Generated Main Source File

  Company:
    Craasch Electric

  File Name:
    main.c

  Summary:
    12x6 Matrix Keyboard Scanner for PIC18F46Q10 (68-bit output)
    
  Description:
    Scans a 12-row by 6-column keyboard matrix plus 4 extra inputs,
    outputting 68 bits of data to a multi-drop serial bus.
    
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
        Col 2: RD2      Col 5: RD7 (only 4 rows connected)
    
    Extra Inputs (4 direct inputs with pullups):
        Bit 64: RA6
        Bit 65: RA7
        Bit 66: RC6
        Bit 67: RC7
    
    Output: 68 bits total (64 from matrix + 4 extra inputs)
    
    Bus Signals (directly connected):
        CLK:    RB5 (Interrupt-on-change for clock edges)
        SYNC:   RB2 (Sync pulse input)
        PEROUT: RB4 (Peripheral output - data to bus master)
    
    Base Address:
        Hard-coded at compile time via BASE_ADDRESS in mcc.h
        Default: 0
    
    Scanning Method:
        - Drive each column LOW one at a time
        - Read all 12 rows (active LOW due to pullups)
        - Read 4 extra inputs (active LOW due to pullups)
        - Key/input active = row/input reads LOW
        
    Bus Protocol:
        - SYNC rising: Latch current scan results, reset clock counter
        - CLK rising: Output next data bit (if in our address range)
        - Data output: Bit 0 first, bit 67 last
        - Logic: Input active = LOW on bus (open-drain/wired-OR)
*/

#include "mcc_generated_files/mcc.h"

/*
                         Main application
 */
void main(void)
{
    // Initialize the device
    SYSTEM_Initialize();

    // Enable the Global Interrupts
    INTERRUPT_GlobalInterruptEnable();

    // Enable the Peripheral Interrupts
    INTERRUPT_PeripheralInterruptEnable();
    
    // Small delay for power-up stabilization and pullups to settle
    __delay_ms(10);
    
    // Base address is set at compile time via BASE_ADDRESS define in mcc.h
    // StartAddress and EndAddress are set in mcc.c
    
    // Initialize scan state
    CurrentByteState[0] = 0;
    CurrentByteState[1] = 0;
    WorkingByteState[0] = 0;
    WorkingByteState[1] = 0;
    
    // Do an initial scan
    ScanMatrix();
    WorkingByteState[0] = CurrentByteState[0];
    WorkingByteState[1] = CurrentByteState[1];
    
    while (1)
    {
        // On SYNC rising edge, latch current scan and prepare for new frame
        if (CurrentStateSync == 0 && SYNC_GetValue() == 1)  // SYNC rising edge
        {   
            // Scan the keyboard matrix and extra inputs
            ScanMatrix();
            
            // Copy scanned data to working buffer for transmission
            // This latches the data for the upcoming clock cycle
            WorkingByteState[0] = CurrentByteState[0];
            WorkingByteState[1] = CurrentByteState[1];
            
            // Reset clock counter for new frame
            // Set to -1 so first CLK rising edge will increment to 0
            ClockCount = -1;
            CurrentStateSync = 1;
        }
        
        // On SYNC falling edge, reset sync state
        if (CurrentStateSync == 1 && SYNC_GetValue() == 0)  // SYNC falling edge
        {
            CurrentStateSync = 0;
        }
    }
}

/**
 End of File
*/
