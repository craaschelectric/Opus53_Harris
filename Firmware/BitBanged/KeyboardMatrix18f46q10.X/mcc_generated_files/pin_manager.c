/**
  Generated Pin Manager File

  Company:
    Craasch Electric

  File Name:
    pin_manager.c

  Summary:
    Pin initialization for 12x6 Matrix Keyboard Scanner (68-bit output)
    
  Pin Assignments:
    Rows:         RA0-RA5, RC0-RC5 (12 inputs with pullups)
    Columns:      RD1, RD5, RD2, RD6, RD3, RD7 (6 outputs)
    Extra Inputs: RA6, RA7, RC6, RC7 (4 inputs with pullups, bits 64-67)
    CLK:          RB5 (input with IOC)
    SYNC:         RB2 (input)
    PEROUT:       RB4 (output)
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
    LATA = 0x00;    // No outputs on Port A
    LATB = 0x00;
    LATC = 0x00;    // No outputs on Port C

    /**
    TRISx registers - Set pin directions
    */
    TRISE = 0x07;   // RE0-RE2 inputs (RE3 is MCLR)
    
    // TRISA: All inputs (RA0-RA5 rows, RA6-RA7 extra inputs)
    TRISA = 0xFF;
    
    // TRISB: RB2 = input (SYNC), RB4 = output (PEROUT), RB5 = input (CLK)
    TRISB = 0xEF;   // 1110 1111 - RB4 output,RB0 output
    
    // TRISC: All inputs (RC0-RC5 rows, RC6-RC7 extra inputs)
    TRISC = 0xFF;
    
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
    WPUx registers - Enable weak pullups on all inputs
    */
    // WPUA: Enable pullups on all Port A (RA0-RA5 rows, RA6-RA7 extra)
    WPUA = 0xFF;    // All pullups enabled
    
    // WPUB: Enable pullups on bus inputs RB2 (SYNC), RB5 (CLK)
    WPUB = 0x25;    // 0010 0100 - pullups on RB2, RB5
    
    // WPUC: Enable pullups on all Port C (RC0-RC5 rows, RC6-RC7 extra)
    WPUC = 0xFF;    // All pullups enabled
    
    // WPUD: No pullups needed on column outputs
    WPUD = 0x00;
    
    WPUE = 0x07;    // Pullups on RE0-RE2

    /**
    ODx registers - Open drain control
    */
    ODCONE = 0x00;
    ODCONA = 0x00;
    ODCONB = 0x00;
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
