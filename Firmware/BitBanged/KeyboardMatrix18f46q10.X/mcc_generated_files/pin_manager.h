/**
  @Generated Pin Manager Header File

  @Company:
    Craasch Electric

  @File Name:
    pin_manager.h

  @Summary:
    Pin definitions for 12x6 Matrix Keyboard Scanner (68-bit output)

  @Description:
    Pin Assignments:
    
    ROWS (12 Inputs with internal pullups enabled):
        Row 0:  RA0     Row 6:  RA3
        Row 1:  RC0     Row 7:  RC3
        Row 2:  RA1     Row 8:  RA4
        Row 3:  RC1     Row 9:  RC4
        Row 4:  RA2     Row 10: RA5
        Row 5:  RC2     Row 11: RC5
    
    COLUMNS (6 Outputs, directly driven high/low):
        Col 0: RD1      Col 3: RD6
        Col 1: RD5      Col 4: RD3
        Col 2: RD2      Col 5: RD7
    
    EXTRA INPUTS (4 direct inputs with pullups, bits 64-67):
        Bit 64: RA6
        Bit 65: RA7
        Bit 66: RC6
        Bit 67: RC7
    
    BUS SIGNALS:
        CLK:    RB5 (Input, IOC on both edges)
        SYNC:   RB2 (Input)
        PEROUT: RB4 (Output - data to bus)
*/

#ifndef PIN_MANAGER_H
#define PIN_MANAGER_H

#include <xc.h>

#define INPUT   1
#define OUTPUT  0
#define HIGH    1
#define LOW     0
#define ANALOG      1
#define DIGITAL     0
#define PULL_UP_ENABLED      1
#define PULL_UP_DISABLED     0

//==============================================================================
// ROW PINS (Inputs with pullups - directly read via PORTx registers)
// Rows: RA0 RC0 RA1 RC1 RA2 RC2 RA3 RC3 RA4 RC4 RA5 RC5
//==============================================================================

// Row 0: RA0
#define ROW0_PORT                 PORTAbits.RA0
#define ROW0_GetValue()           PORTAbits.RA0

// Row 1: RC0
#define ROW1_PORT                 PORTCbits.RC0
#define ROW1_GetValue()           PORTCbits.RC0

// Row 2: RA1
#define ROW2_PORT                 PORTAbits.RA1
#define ROW2_GetValue()           PORTAbits.RA1

// Row 3: RC1
#define ROW3_PORT                 PORTCbits.RC1
#define ROW3_GetValue()           PORTCbits.RC1

// Row 4: RA2
#define ROW4_PORT                 PORTAbits.RA2
#define ROW4_GetValue()           PORTAbits.RA2

// Row 5: RC2
#define ROW5_PORT                 PORTCbits.RC2
#define ROW5_GetValue()           PORTCbits.RC2

// Row 6: RA3
#define ROW6_PORT                 PORTAbits.RA3
#define ROW6_GetValue()           PORTAbits.RA3

// Row 7: RC3
#define ROW7_PORT                 PORTCbits.RC3
#define ROW7_GetValue()           PORTCbits.RC3

// Row 8: RA4
#define ROW8_PORT                 PORTAbits.RA4
#define ROW8_GetValue()           PORTAbits.RA4

// Row 9: RC4
#define ROW9_PORT                 PORTCbits.RC4
#define ROW9_GetValue()           PORTCbits.RC4

// Row 10: RA5
#define ROW10_PORT                PORTAbits.RA5
#define ROW10_GetValue()          PORTAbits.RA5

// Row 11: RC5
#define ROW11_PORT                PORTCbits.RC5
#define ROW11_GetValue()          PORTCbits.RC5

//==============================================================================
// EXTRA INPUT PINS (Direct inputs with pullups - bits 64-67)
//==============================================================================

// Extra Input 0 (Bit 64): RA6
#define EXTRA0_PORT               PORTAbits.RA6
#define EXTRA0_GetValue()         PORTAbits.RA6

// Extra Input 1 (Bit 65): RA7
#define EXTRA1_PORT               PORTAbits.RA7
#define EXTRA1_GetValue()         PORTAbits.RA7

// Extra Input 2 (Bit 66): RC6
#define EXTRA2_PORT               PORTCbits.RC6
#define EXTRA2_GetValue()         PORTCbits.RC6

// Extra Input 3 (Bit 67): RC7
#define EXTRA3_PORT               PORTCbits.RC7
#define EXTRA3_GetValue()         PORTCbits.RC7

//==============================================================================
// COLUMN PINS (Outputs - directly driven via LATx registers)
// Columns: RD1, RD5, RD2, RD6, RD3, RD7
//==============================================================================

// Col 0: RD1
#define COL0_SetHigh()            do { LATDbits.LATD1 = 1; } while(0)
#define COL0_SetLow()             do { LATDbits.LATD1 = 0; } while(0)

// Col 1: RD5
#define COL1_SetHigh()            do { LATDbits.LATD5 = 1; } while(0)
#define COL1_SetLow()             do { LATDbits.LATD5 = 0; } while(0)

// Col 2: RD2
#define COL2_SetHigh()            do { LATDbits.LATD2 = 1; } while(0)
#define COL2_SetLow()             do { LATDbits.LATD2 = 0; } while(0)

// Col 3: RD6
#define COL3_SetHigh()            do { LATDbits.LATD6 = 1; } while(0)
#define COL3_SetLow()             do { LATDbits.LATD6 = 0; } while(0)

// Col 4: RD3
#define COL4_SetHigh()            do { LATDbits.LATD3 = 1; } while(0)
#define COL4_SetLow()             do { LATDbits.LATD3 = 0; } while(0)

// Col 5: RD7
#define COL5_SetHigh()            do { LATDbits.LATD7 = 1; } while(0)
#define COL5_SetLow()             do { LATDbits.LATD7 = 0; } while(0)

//==============================================================================
// BUS SIGNAL PINS
//==============================================================================

// CLK: RB5 (Input with IOC)
#define CLK_PORT                  PORTBbits.RB5
#define CLK_GetValue()            PORTBbits.RB5

// SYNC: RB2 (Input)
#define SYNC_PORT                 PORTBbits.RB2
#define SYNC_GetValue()           PORTBbits.RB2

// PEROUT: RB4 (Output - data to bus master)
#define PEROUT_SetHigh()          do { LATBbits.LATB4 = 1; } while(0)
#define PEROUT_SetLow()           do { LATBbits.LATB4 = 0; } while(0)
#define PEROUT_SetDigitalInput()  do { TRISBbits.TRISB4 = 1; } while(0)
#define PEROUT_SetDigitalOutput() do { TRISBbits.TRISB4 = 0; } while(0)
#define PEROUT_GetValue()         PORTBbits.RB4

//==============================================================================
// Function Prototypes
//==============================================================================

void PIN_MANAGER_Initialize(void);
void PIN_MANAGER_IOC(void);
void IOCBF5_ISR(void);
void IOCBF5_SetInterruptHandler(void (* InterruptHandler)(void));
extern void (*IOCBF5_InterruptHandler)(void);
void IOCBF5_DefaultInterruptHandler(void);

#endif // PIN_MANAGER_H
/**
 End of File
*/
