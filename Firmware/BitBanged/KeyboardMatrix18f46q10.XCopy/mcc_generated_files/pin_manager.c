/**
  Generated Pin Manager File

  Company:
    Craasch Electric

  File Name:
    pin_manager.c

  Summary:
    Pin initialization for 12x6 Matrix Keyboard Scanner
    
  Pin Assignments:
    Rows:    RA0, RC0, RA1, RC1, RA2, RC2, RA3, RC3, RA4, RC4, RA5, RC5
    Columns: RD1, RD5, RD2, RD6, RD3, RD7
    CLK:     RB5
    SYNC:    RB2
    PEROUT:  RB4
    ADDR:    RC7
*/

#include "pin_manager.h"
#include "mcc.h"

void (*IOCBF5_InterruptHandler)(void);

void PIN_MANAGER_Initialize(void)
{
    /**
    LATx registers - Set initial output states
    */
    LATE = 0x00;
    LATD = 0xEE;    // Columns RD1,RD2,RD3,RD5,RD6,RD7 high (inactive)
    LATA = 0x00;    // Rows - no outputs on Port A
    LATB = 0x00;
    LATC = 0x00;    // Rows - no outputs on Port C

    /**
    TRISx registers - Set pin directions
    */
    TRISE = 0x07;   // RE0-RE2 inputs (RE3 is MCLR)
    
    // TRISA: RA0-RA5 = inputs (rows), RA6-RA7 = inputs
    TRISA = 0xFF;   // All inputs
    
    // TRISB: RB2 = input (SYNC), RB4 = output (PEROUT), RB5 = input (CLK)
    // Other RB pins as inputs
    TRISB = 0xEF;   // 1110 1111 - RB4 output
    
    // TRISC: RC0-RC5 = inputs (rows), RC6 = input, RC7 = input (address)
    TRISC = 0xFF;   // All inputs
    
    // TRISD: RD0,RD4 = inputs, RD1,RD2,RD3,RD5,RD6,RD7 = outputs (columns)
    TRISD = 0x11;   // 0001 0001 - RD0,RD4 inputs, rest outputs

    /**
    ANSELx registers - Set analog/digital mode (0 = digital)
    */
    ANSELD = 0x00;  // All digital
    ANSELC = 0x00;  // All digital
    ANSELB = 0x00;  // All digital
    ANSELE = 0x00;  // All digital
    ANSELA = 0x00;  // All digital

    /**
    WPUx registers - Enable weak pullups on row inputs and address/bus
    */
    // WPUA: Enable pullups on row pins RA0-RA5
    WPUA = 0x3F;    // 0011 1111 - pullups on RA0-RA5
    
    // WPUB: Enable pullups on bus inputs RB2 (SYNC), RB5 (CLK)
    WPUB = 0x24;    // 0010 0100 - pullups on RB2, RB5
    
    // WPUC: Enable pullups on row pins RC0-RC5 and RC7 (address select)
    WPUC = 0xBF;    // 1011 1111 - pullups on RC0-RC5, RC7
    
    // WPUD: No pullups needed on column outputs
    WPUD = 0x00;
    
    WPUE = 0x07;    // Pullups on RE0-RE2

    /**
    ODx registers - Open drain control
    */
    ODCONE = 0x00;
    ODCONA = 0x00;
    ODCONB = 0x00;  // PEROUT could be open drain if needed
    ODCONC = 0x00;
    ODCOND = 0x00;

    /**
    SLRCONx registers - Slew rate control
    */
    SLRCONA = 0xFF;
    SLRCONB = 0xFF;
    SLRCONC = 0xFF;
    SLRCOND = 0xFF;
    SLRCONE = 0x07;

    /**
    INLVLx registers - Input level control (TTL vs ST)
    */
    INLVLA = 0xFF;
    INLVLB = 0xFF;
    INLVLC = 0xFF;
    INLVLD = 0xFF;
    INLVLE = 0x0F;

    /**
    IOCx registers - Interrupt on Change configuration
    Configure IOC on CLK pin (RB5) for both rising and falling edges
    */
    // Clear any pending flags
    IOCBFbits.IOCBF5 = 0;
    
    // Enable IOC on RB5 negative edge
    IOCBNbits.IOCBN5 = 1;
    
    // Enable IOC on RB5 positive edge
    IOCBPbits.IOCBP5 = 1;

    // Register default IOC callback function
    IOCBF5_SetInterruptHandler(IOCBF5_DefaultInterruptHandler);
   
    // Enable IOCI interrupt 
    PIE0bits.IOCIE = 1; 
}
  
void PIN_MANAGER_IOC(void)
{   
    // Interrupt on change for pin IOCBF5 (CLK on RB5)
    if(IOCBFbits.IOCBF5 == 1)
    {
        IOCBF5_ISR();  
    }
}

/**
   IOCBF5 Interrupt Service Routine (CLK pin)
*/
void IOCBF5_ISR(void) 
{
    // Call the interrupt handler for the callback registered at runtime
    if(IOCBF5_InterruptHandler)
    {
        IOCBF5_InterruptHandler();
    }
    IOCBFbits.IOCBF5 = 0;
}

/**
  Allows selecting an interrupt handler for IOCBF5 at application runtime
*/
void IOCBF5_SetInterruptHandler(void (* InterruptHandler)(void))
{
    IOCBF5_InterruptHandler = InterruptHandler;
}

/**
  Default interrupt handler for IOCBF5
*/
void IOCBF5_DefaultInterruptHandler(void)
{
    // Default handler - can be overridden
}

/**
 End of File
*/
