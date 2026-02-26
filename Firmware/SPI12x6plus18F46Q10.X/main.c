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
    plus 8 direct inputs, outputting data to a multi-drop serial bus.
    
    Output bit mapping:
        Bits 0-59:  Matrix columns 0-4 (12 rows each)
        Bit 60:     Matrix column 5, Row 0 only
        Bits 61-68: Direct inputs (PA6, PA7, PC6, PC7, RB0, RB1, RD0, RD4)
        Bits 69-71: Padding (always 0)
    
    Configuration:
        BASE_ADDRESS and BIT_COUNT are defined in mcc.h
*/

#include "mcc_generated_files/mcc.h"

//=============================================================================
// Bus Protocol Variables
//=============================================================================

// SPI output buffer
volatile uint8_t SPIOutputBuffer[SPI_BUFFER_SIZE] = {0};

// Frame state tracking
volatile uint16_t FrameBitPosition = 0;
volatile uint8_t SPIByteIndex = 0;
volatile bool FrameInProgress = false;

//=============================================================================
// Main Application
//=============================================================================

void main(void)
{
    SYSTEM_Initialize();

    INTERRUPT_GlobalInterruptEnable();
    INTERRUPT_PeripheralInterruptEnable();
    
    __delay_ms(10);
    
    // Initial scan
    ScanMatrix();
    PrepareOutputBuffer();
    
    // Main loop - bus communication handled by interrupts
    while (1)
    {
        // SYNC rising edge ISR calls ScanMatrix() and PrepareOutputBuffer()
        // CLK falling edge ISR controls TRIS for output gating
    }
}

/**
 End of File
*/
