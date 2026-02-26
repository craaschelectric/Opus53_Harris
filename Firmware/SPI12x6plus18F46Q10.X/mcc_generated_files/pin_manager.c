/**
  Generated Pin Manager File

  Company:
    Craasch Electric

  File Name:
    pin_manager.c

  Summary:
    Pin initialization for 12x6 Matrix Keyboard Scanner with Hardware SPI
    
  Pin Assignments:
    Rows:    RA0, RC0, RA1, RC1, RA2, RC2, RA3, RC3, RA4, RC4, RA5, RC5
    Columns: RD1, RD5, RD2, RD6, RD3, RD7
    CLK:     RB5 (SCK1 via PPS, IOC falling edge)
    SYNC:    RB2 (IOC rising edge)
    PEROUT:  RB4 (SDO1 via PPS, open-drain)
    MSTOUT:  RB3 (SDI1 via PPS)
    ADDR:    RC7
    
  Hardware SPI Bus Protocol:
    - SYNC rising edge: Reset frame, preload SPI buffer
    - CLK falling edge: Update TRIS to gate output for next bit
    - Open-drain SDO allows multiple devices on shared bus
*/

#include "pin_manager.h"
#include "mcc.h"

void (*IOCBF5_InterruptHandler)(void);  // CLK falling edge handler
void (*IOCBF2_InterruptHandler)(void);  // SYNC rising edge handler

void PIN_MANAGER_Initialize(void)
{
    /**
    LATx registers - Set initial output states
    */
    LATE = 0x00;
    LATD = 0xEE;    // Columns RD1,RD2,RD3,RD5,RD6,RD7 high (inactive)
    LATA = 0x00;    // Rows - no outputs on Port A
    LATB = 0x10;    // RB4 (PEROUT) high initially (inactive state for open-drain)
    LATC = 0x00;    // Rows - no outputs on Port C

    /**
    TRISx registers - Set pin directions
    */
    TRISE = 0x07;   // RE0-RE2 inputs (RE3 is MCLR)
    
    // TRISA: RA0-RA5 = inputs (rows), RA6-RA7 = inputs
    TRISA = 0xFF;   // All inputs
    
    // TRISB: RB2 = input (SYNC), RB3 = input (MSTOUT/SDI)
    //        RB4 = input initially (PEROUT/SDO tri-stated), RB5 = input (CLK/SCK)
    // PEROUT starts as input (tri-state) - will be enabled via TRIS during address window
    TRISB = 0xFF;   // All inputs initially (RB4 will be controlled by ISR)
    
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
    WPUx registers - Enable weak pullups on row inputs, direct inputs, and bus
    */
    // WPUA: Enable pullups on row pins RA0-RA5 and direct inputs RA6-RA7
    WPUA = 0xFF;    // 1111 1111 - pullups on RA0-RA7
    
    // WPUB: Enable pullups on direct inputs RB0, RB1 and bus inputs RB2 (SYNC), RB3 (MSTOUT), RB5 (CLK)
    WPUB = 0x2F;    // 0010 1111 - pullups on RB0, RB1, RB2, RB3, RB5
    
    // WPUC: Enable pullups on row pins RC0-RC5 and direct inputs RC6-RC7
    WPUC = 0xFF;    // 1111 1111 - pullups on RC0-RC7
    
    // WPUD: Enable pullups on direct inputs RD0 and RD4
    WPUD = 0x11;    // 0001 0001 - pullups on RD0, RD4
    
    WPUE = 0x07;    // Pullups on RE0-RE2

    /**
    ODx registers - Open drain control
    All push-pull outputs (no open drain)
    PEROUT (RB4) actively drives high/low when enabled via TRIS
    */
    ODCONE = 0x00;
    ODCONA = 0x00;
    ODCONB = 0x00;  // Push-pull on all Port B pins including PEROUT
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
    CLK (RB5): Falling edge only - for TRIS control timing
    SYNC (RB2): Rising edge only - for frame synchronization
    */
    // Clear any pending flags
    IOCBF = 0x00;
    
    // CLK (RB5): Enable falling edge only
    IOCBNbits.IOCBN5 = 1;   // Negative (falling) edge
    IOCBPbits.IOCBP5 = 0;   // Disable positive (rising) edge
    
    // SYNC (RB2): Enable rising edge only
    IOCBPbits.IOCBP2 = 1;   // Positive (rising) edge
    IOCBNbits.IOCBN2 = 0;   // Disable negative (falling) edge

    // Register default IOC callback functions
    IOCBF5_SetInterruptHandler(IOCBF5_DefaultInterruptHandler);  // CLK
    IOCBF2_SetInterruptHandler(IOCBF2_DefaultInterruptHandler);  // SYNC
   
    // Enable IOCI interrupt 
    PIE0bits.IOCIE = 1;
    
    // Initialize PPS for SPI
    PPS_Initialize();
}
  
/**
    PPS_Initialize - Configure Peripheral Pin Select for SPI1
    Maps SPI1 signals to bus pins:
    - SCK1 input <- RB5 (CLK)
    - SDI1 input <- RB3 (MSTOUT)  
    - SDO1 output -> RB4 (PEROUT)
*/
void PPS_Initialize(void)
{
    // Unlock PPS registers
    PPSLOCK = 0x55;
    PPSLOCK = 0xAA;
    PPSLOCKbits.PPSLOCKED = 0;
    
    // SPI1 Clock Input: SCK1 <- RB5
    SSP1CLKPPS = 0x0D;      // RB5 = 0x0D
    
    // SPI1 Data Input: SDI1 <- RB3
    SSP1DATPPS = 0x0B;      // RB3 = 0x0B
    
    // SPI1 Data Output: SDO1 -> RB4
    RB4PPS = 0x19;          // SDO1 = 0x19
    
    // Lock PPS registers
    PPSLOCK = 0x55;
    PPSLOCK = 0xAA;
    PPSLOCKbits.PPSLOCKED = 1;
}
  
void PIN_MANAGER_IOC(void)
{   
    // Check SYNC rising edge first (RB2) - frame synchronization
    if (IOCBFbits.IOCBF2 == 1)
    {
        IOCBF2_ISR();
    }
    
    // Check CLK falling edge (RB5) - TRIS control
    if (IOCBFbits.IOCBF5 == 1)
    {
        IOCBF5_ISR();  
    }
}

/**
   IOCBF5 Interrupt Service Routine (CLK falling edge)
   Controls TRIS to gate SPI output onto bus
*/
void IOCBF5_ISR(void) 
{
    // Call the interrupt handler for the callback registered at runtime
    if (IOCBF5_InterruptHandler)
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
  Default interrupt handler for IOCBF5 (CLK falling edge)
*/
void IOCBF5_DefaultInterruptHandler(void)
{
    // Default handler - can be overridden
}

/**
   IOCBF2 Interrupt Service Routine (SYNC rising edge)
   Frame synchronization - reset counters and preload SPI
*/
void IOCBF2_ISR(void) 
{
    // Call the interrupt handler for the callback registered at runtime
    if (IOCBF2_InterruptHandler)
    {
        IOCBF2_InterruptHandler();
    }
    IOCBFbits.IOCBF2 = 0;
}

/**
  Allows selecting an interrupt handler for IOCBF2 at application runtime
*/
void IOCBF2_SetInterruptHandler(void (* InterruptHandler)(void))
{
    IOCBF2_InterruptHandler = InterruptHandler;
}

/**
  Default interrupt handler for IOCBF2 (SYNC rising edge)
*/
void IOCBF2_DefaultInterruptHandler(void)
{
    // Default handler - can be overridden
}

/**
 End of File
*/
