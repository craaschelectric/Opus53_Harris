/**
  Generated Interrupt Manager Source File

  @Company:
    Craasch Electric

  @File Name:
    interrupt_manager.c

  @Summary:
    Hardware SPI bus protocol for 12x6 Matrix Keyboard Scanner

  @Description:
    SYNC Rising Edge:
      - Call ScanMatrix() and PrepareOutputBuffer()
      - Reset frame position, preload SPI buffer
      
    CLK Falling Edge:
      - Update TRIS for next bit (enable output if in address range)
      - Load next byte at byte boundaries
*/

#include "interrupt_manager.h"
#include "mcc.h"

// External references to variables defined in main.c
extern volatile uint8_t SPIOutputBuffer[];
extern volatile uint16_t FrameBitPosition;
extern volatile uint8_t SPIByteIndex;
extern volatile bool FrameInProgress;

void INTERRUPT_Initialize(void)
{
    INTCONbits.IPEN = 0;
}

/**
 * SYNC Rising Edge Handler
 */
static void SYNC_RisingEdge_Handler(void)
{
    PEROUT_SetDigitalInput();   // Tri-state at start of frame
    
    ScanMatrix();
    PrepareOutputBuffer();
    
    FrameBitPosition = 0;
    SPIByteIndex = 0;
    FrameInProgress = true;
    
    if (SSP1STATbits.BF)
    {
        uint8_t dummy = SSP1BUF;
        (void)dummy;
    }
    SSP1CON1bits.SSPOV = 0;
    
    SSP1BUF = SPIOutputBuffer[0];
}

/**
 * CLK Falling Edge Handler
 */
static void CLK_FallingEdge_Handler(void)
{
    if (!FrameInProgress)
    {
        PEROUT_SetDigitalInput();
        return;
    }
    
    FrameBitPosition++;
    
    // Check if next bit is within our address range
    if (FrameBitPosition >= BASE_ADDRESS && 
        FrameBitPosition < (BASE_ADDRESS + BIT_COUNT))
    {
        PEROUT_SetDigitalOutput();  // Drive bus
    }
    else
    {
        PEROUT_SetDigitalInput();   // Release bus
    }
    
    // Load next byte at byte boundaries
    if ((FrameBitPosition & 0x07) == 0 && FrameBitPosition > 0)
    {
        if (SSP1STATbits.BF)
        {
            uint8_t rxByte = SSP1BUF;
            (void)rxByte;
        }
        
        SSP1CON1bits.SSPOV = 0;
        
        SPIByteIndex = (uint8_t)(FrameBitPosition >> 3);
        
        if (SPIByteIndex < SPI_BUFFER_SIZE)
        {
            SSP1BUF = SPIOutputBuffer[SPIByteIndex];
        }
        else
        {
            SSP1BUF = 0x00;
        }
    }
    
    if (FrameBitPosition >= 256)
    {
        FrameInProgress = false;
        PEROUT_SetDigitalInput();
    }
}

void __interrupt() INTERRUPT_InterruptManager(void)
{
    if (PIE0bits.IOCIE == 1 && PIR0bits.IOCIF == 1)
    {
        if (IOCBFbits.IOCBF2 == 1)
        {
            SYNC_RisingEdge_Handler();
            IOCBFbits.IOCBF2 = 0;
        }
        
        if (IOCBFbits.IOCBF5 == 1)
        {
            CLK_FallingEdge_Handler();
            IOCBFbits.IOCBF5 = 0;
        }
    }
}

/**
 End of File
*/
