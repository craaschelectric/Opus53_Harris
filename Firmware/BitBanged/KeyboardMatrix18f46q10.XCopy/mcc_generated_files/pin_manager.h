/**
  @Generated Pin Manager Header File

  @Company:
    Craasch Electric

  @File Name:
    pin_manager.h

  @Summary:
    Pin definitions for 12x6 Matrix Keyboard Scanner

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
    
    BUS SIGNALS:
        CLK:    RB5 (Input, IOC on both edges)
        SYNC:   RB2 (Input)
        PEROUT: RB4 (Output - data to bus, directly driven)
    
    ADDRESS SELECT:
        ADDR:   RC7 (Input with pullup - low=addr 0, high=addr 0x40)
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
#define ROW0_TRIS                 TRISAbits.TRISA0
#define ROW0_PORT                 PORTAbits.RA0
#define ROW0_WPU                  WPUAbits.WPUA0
#define ROW0_ANS                  ANSELAbits.ANSELA0
#define ROW0_SetDigitalInput()    do { TRISAbits.TRISA0 = 1; } while(0)
#define ROW0_SetPullup()          do { WPUAbits.WPUA0 = 1; } while(0)
#define ROW0_SetDigitalMode()     do { ANSELAbits.ANSELA0 = 0; } while(0)
#define ROW0_GetValue()           PORTAbits.RA0

// Row 1: RC0
#define ROW1_TRIS                 TRISCbits.TRISC0
#define ROW1_PORT                 PORTCbits.RC0
#define ROW1_WPU                  WPUCbits.WPUC0
#define ROW1_ANS                  ANSELCbits.ANSELC0
#define ROW1_SetDigitalInput()    do { TRISCbits.TRISC0 = 1; } while(0)
#define ROW1_SetPullup()          do { WPUCbits.WPUC0 = 1; } while(0)
#define ROW1_SetDigitalMode()     do { ANSELCbits.ANSELC0 = 0; } while(0)
#define ROW1_GetValue()           PORTCbits.RC0

// Row 2: RA1
#define ROW2_TRIS                 TRISAbits.TRISA1
#define ROW2_PORT                 PORTAbits.RA1
#define ROW2_WPU                  WPUAbits.WPUA1
#define ROW2_ANS                  ANSELAbits.ANSELA1
#define ROW2_SetDigitalInput()    do { TRISAbits.TRISA1 = 1; } while(0)
#define ROW2_SetPullup()          do { WPUAbits.WPUA1 = 1; } while(0)
#define ROW2_SetDigitalMode()     do { ANSELAbits.ANSELA1 = 0; } while(0)
#define ROW2_GetValue()           PORTAbits.RA1

// Row 3: RC1
#define ROW3_TRIS                 TRISCbits.TRISC1
#define ROW3_PORT                 PORTCbits.RC1
#define ROW3_WPU                  WPUCbits.WPUC1
#define ROW3_ANS                  ANSELCbits.ANSELC1
#define ROW3_SetDigitalInput()    do { TRISCbits.TRISC1 = 1; } while(0)
#define ROW3_SetPullup()          do { WPUCbits.WPUC1 = 1; } while(0)
#define ROW3_SetDigitalMode()     do { ANSELCbits.ANSELC1 = 0; } while(0)
#define ROW3_GetValue()           PORTCbits.RC1

// Row 4: RA2
#define ROW4_TRIS                 TRISAbits.TRISA2
#define ROW4_PORT                 PORTAbits.RA2
#define ROW4_WPU                  WPUAbits.WPUA2
#define ROW4_ANS                  ANSELAbits.ANSELA2
#define ROW4_SetDigitalInput()    do { TRISAbits.TRISA2 = 1; } while(0)
#define ROW4_SetPullup()          do { WPUAbits.WPUA2 = 1; } while(0)
#define ROW4_SetDigitalMode()     do { ANSELAbits.ANSELA2 = 0; } while(0)
#define ROW4_GetValue()           PORTAbits.RA2

// Row 5: RC2
#define ROW5_TRIS                 TRISCbits.TRISC2
#define ROW5_PORT                 PORTCbits.RC2
#define ROW5_WPU                  WPUCbits.WPUC2
#define ROW5_ANS                  ANSELCbits.ANSELC2
#define ROW5_SetDigitalInput()    do { TRISCbits.TRISC2 = 1; } while(0)
#define ROW5_SetPullup()          do { WPUCbits.WPUC2 = 1; } while(0)
#define ROW5_SetDigitalMode()     do { ANSELCbits.ANSELC2 = 0; } while(0)
#define ROW5_GetValue()           PORTCbits.RC2

// Row 6: RA3
#define ROW6_TRIS                 TRISAbits.TRISA3
#define ROW6_PORT                 PORTAbits.RA3
#define ROW6_WPU                  WPUAbits.WPUA3
#define ROW6_ANS                  ANSELAbits.ANSELA3
#define ROW6_SetDigitalInput()    do { TRISAbits.TRISA3 = 1; } while(0)
#define ROW6_SetPullup()          do { WPUAbits.WPUA3 = 1; } while(0)
#define ROW6_SetDigitalMode()     do { ANSELAbits.ANSELA3 = 0; } while(0)
#define ROW6_GetValue()           PORTAbits.RA3

// Row 7: RC3
#define ROW7_TRIS                 TRISCbits.TRISC3
#define ROW7_PORT                 PORTCbits.RC3
#define ROW7_WPU                  WPUCbits.WPUC3
#define ROW7_ANS                  ANSELCbits.ANSELC3
#define ROW7_SetDigitalInput()    do { TRISCbits.TRISC3 = 1; } while(0)
#define ROW7_SetPullup()          do { WPUCbits.WPUC3 = 1; } while(0)
#define ROW7_SetDigitalMode()     do { ANSELCbits.ANSELC3 = 0; } while(0)
#define ROW7_GetValue()           PORTCbits.RC3

// Row 8: RA4
#define ROW8_TRIS                 TRISAbits.TRISA4
#define ROW8_PORT                 PORTAbits.RA4
#define ROW8_WPU                  WPUAbits.WPUA4
#define ROW8_ANS                  ANSELAbits.ANSELA4
#define ROW8_SetDigitalInput()    do { TRISAbits.TRISA4 = 1; } while(0)
#define ROW8_SetPullup()          do { WPUAbits.WPUA4 = 1; } while(0)
#define ROW8_SetDigitalMode()     do { ANSELAbits.ANSELA4 = 0; } while(0)
#define ROW8_GetValue()           PORTAbits.RA4

// Row 9: RC4
#define ROW9_TRIS                 TRISCbits.TRISC4
#define ROW9_PORT                 PORTCbits.RC4
#define ROW9_WPU                  WPUCbits.WPUC4
#define ROW9_ANS                  ANSELCbits.ANSELC4
#define ROW9_SetDigitalInput()    do { TRISCbits.TRISC4 = 1; } while(0)
#define ROW9_SetPullup()          do { WPUCbits.WPUC4 = 1; } while(0)
#define ROW9_SetDigitalMode()     do { ANSELCbits.ANSELC4 = 0; } while(0)
#define ROW9_GetValue()           PORTCbits.RC4

// Row 10: RA5
#define ROW10_TRIS                TRISAbits.TRISA5
#define ROW10_PORT                PORTAbits.RA5
#define ROW10_WPU                 WPUAbits.WPUA5
#define ROW10_ANS                 ANSELAbits.ANSELA5
#define ROW10_SetDigitalInput()   do { TRISAbits.TRISA5 = 1; } while(0)
#define ROW10_SetPullup()         do { WPUAbits.WPUA5 = 1; } while(0)
#define ROW10_SetDigitalMode()    do { ANSELAbits.ANSELA5 = 0; } while(0)
#define ROW10_GetValue()          PORTAbits.RA5

// Row 11: RC5
#define ROW11_TRIS                TRISCbits.TRISC5
#define ROW11_PORT                PORTCbits.RC5
#define ROW11_WPU                 WPUCbits.WPUC5
#define ROW11_ANS                 ANSELCbits.ANSELC5
#define ROW11_SetDigitalInput()   do { TRISCbits.TRISC5 = 1; } while(0)
#define ROW11_SetPullup()         do { WPUCbits.WPUC5 = 1; } while(0)
#define ROW11_SetDigitalMode()    do { ANSELCbits.ANSELC5 = 0; } while(0)
#define ROW11_GetValue()          PORTCbits.RC5

//==============================================================================
// COLUMN PINS (Outputs - directly driven via LATx registers)
// Columns: RD1, RD5, RD2, RD6, RD3, RD7
//==============================================================================

// Col 0: RD1
#define COL0_TRIS                 TRISDbits.TRISD1
#define COL0_LAT                  LATDbits.LATD1
#define COL0_ANS                  ANSELDbits.ANSELD1
#define COL0_SetHigh()            do { LATDbits.LATD1 = 1; } while(0)
#define COL0_SetLow()             do { LATDbits.LATD1 = 0; } while(0)
#define COL0_SetDigitalOutput()   do { TRISDbits.TRISD1 = 0; } while(0)
#define COL0_SetDigitalMode()     do { ANSELDbits.ANSELD1 = 0; } while(0)

// Col 1: RD5
#define COL1_TRIS                 TRISDbits.TRISD5
#define COL1_LAT                  LATDbits.LATD5
#define COL1_ANS                  ANSELDbits.ANSELD5
#define COL1_SetHigh()            do { LATDbits.LATD5 = 1; } while(0)
#define COL1_SetLow()             do { LATDbits.LATD5 = 0; } while(0)
#define COL1_SetDigitalOutput()   do { TRISDbits.TRISD5 = 0; } while(0)
#define COL1_SetDigitalMode()     do { ANSELDbits.ANSELD5 = 0; } while(0)

// Col 2: RD2
#define COL2_TRIS                 TRISDbits.TRISD2
#define COL2_LAT                  LATDbits.LATD2
#define COL2_ANS                  ANSELDbits.ANSELD2
#define COL2_SetHigh()            do { LATDbits.LATD2 = 1; } while(0)
#define COL2_SetLow()             do { LATDbits.LATD2 = 0; } while(0)
#define COL2_SetDigitalOutput()   do { TRISDbits.TRISD2 = 0; } while(0)
#define COL2_SetDigitalMode()     do { ANSELDbits.ANSELD2 = 0; } while(0)

// Col 3: RD6
#define COL3_TRIS                 TRISDbits.TRISD6
#define COL3_LAT                  LATDbits.LATD6
#define COL3_ANS                  ANSELDbits.ANSELD6
#define COL3_SetHigh()            do { LATDbits.LATD6 = 1; } while(0)
#define COL3_SetLow()             do { LATDbits.LATD6 = 0; } while(0)
#define COL3_SetDigitalOutput()   do { TRISDbits.TRISD6 = 0; } while(0)
#define COL3_SetDigitalMode()     do { ANSELDbits.ANSELD6 = 0; } while(0)

// Col 4: RD3
#define COL4_TRIS                 TRISDbits.TRISD3
#define COL4_LAT                  LATDbits.LATD3
#define COL4_ANS                  ANSELDbits.ANSELD3
#define COL4_SetHigh()            do { LATDbits.LATD3 = 1; } while(0)
#define COL4_SetLow()             do { LATDbits.LATD3 = 0; } while(0)
#define COL4_SetDigitalOutput()   do { TRISDbits.TRISD3 = 0; } while(0)
#define COL4_SetDigitalMode()     do { ANSELDbits.ANSELD3 = 0; } while(0)

// Col 5: RD7
#define COL5_TRIS                 TRISDbits.TRISD7
#define COL5_LAT                  LATDbits.LATD7
#define COL5_ANS                  ANSELDbits.ANSELD7
#define COL5_SetHigh()            do { LATDbits.LATD7 = 1; } while(0)
#define COL5_SetLow()             do { LATDbits.LATD7 = 0; } while(0)
#define COL5_SetDigitalOutput()   do { TRISDbits.TRISD7 = 0; } while(0)
#define COL5_SetDigitalMode()     do { ANSELDbits.ANSELD7 = 0; } while(0)

//==============================================================================
// BUS SIGNAL PINS
//==============================================================================

// CLK: RB5 (Input with IOC)
#define CLK_TRIS                  TRISBbits.TRISB5
#define CLK_PORT                  PORTBbits.RB5
#define CLK_WPU                   WPUBbits.WPUB5
#define CLK_ANS                   ANSELBbits.ANSELB5
#define CLK_SetDigitalInput()     do { TRISBbits.TRISB5 = 1; } while(0)
#define CLK_SetPullup()           do { WPUBbits.WPUB5 = 1; } while(0)
#define CLK_SetDigitalMode()      do { ANSELBbits.ANSELB5 = 0; } while(0)
#define CLK_GetValue()            PORTBbits.RB5

// SYNC: RB2 (Input)
#define SYNC_TRIS                 TRISBbits.TRISB2
#define SYNC_PORT                 PORTBbits.RB2
#define SYNC_WPU                  WPUBbits.WPUB2
#define SYNC_ANS                  ANSELBbits.ANSELB2
#define SYNC_SetDigitalInput()    do { TRISBbits.TRISB2 = 1; } while(0)
#define SYNC_SetPullup()          do { WPUBbits.WPUB2 = 1; } while(0)
#define SYNC_SetDigitalMode()     do { ANSELBbits.ANSELB2 = 0; } while(0)
#define SYNC_GetValue()           PORTBbits.RB2

// PEROUT: RB4 (Output - data to bus master)
#define PEROUT_TRIS               TRISBbits.TRISB4
#define PEROUT_LAT                LATBbits.LATB4
#define PEROUT_PORT               PORTBbits.RB4
#define PEROUT_WPU                WPUBbits.WPUB4
#define PEROUT_OD                 ODCONBbits.ODCB4
#define PEROUT_ANS                ANSELBbits.ANSELB4
#define PEROUT_SetHigh()          do { LATBbits.LATB4 = 1; } while(0)
#define PEROUT_SetLow()           do { LATBbits.LATB4 = 0; } while(0)
#define PEROUT_SetDigitalInput()  do { TRISBbits.TRISB4 = 1; } while(0)
#define PEROUT_SetDigitalOutput() do { TRISBbits.TRISB4 = 0; } while(0)
#define PEROUT_SetPullup()        do { WPUBbits.WPUB4 = 1; } while(0)
#define PEROUT_SetDigitalMode()   do { ANSELBbits.ANSELB4 = 0; } while(0)
#define PEROUT_SetOpenDrain()     do { ODCONBbits.ODCB4 = 1; } while(0)
#define PEROUT_SetPushPull()      do { ODCONBbits.ODCB4 = 0; } while(0)
#define PEROUT_GetValue()         PORTBbits.RB4

//==============================================================================
// ADDRESS SELECT PIN
//==============================================================================

// RC7: Address select (Input with pullup)
#define ADDR_TRIS                 TRISCbits.TRISC7
#define ADDR_PORT                 PORTCbits.RC7
#define ADDR_WPU                  WPUCbits.WPUC7
#define ADDR_ANS                  ANSELCbits.ANSELC7
#define ADDR_SetDigitalInput()    do { TRISCbits.TRISC7 = 1; } while(0)
#define ADDR_SetPullup()          do { WPUCbits.WPUC7 = 1; } while(0)
#define ADDR_SetDigitalMode()     do { ANSELCbits.ANSELC7 = 0; } while(0)
#define ADDR_GetValue()           PORTCbits.RC7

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
