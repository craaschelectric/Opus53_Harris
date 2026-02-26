/**
  Generated Interrupt Manager Source File

  @Company:
    Craasch Electric

  @File Name:
    interrupt_manager.c

  @Summary:
    Hardware SPI bus protocol for 12x6 Matrix Keyboard Scanner

  @Description:
    Multi-drop bus protocol with hardware SPI:
    
    SYNC Rising Edge (IOCBF2):
      - Latch current keyboard state from ScanMatrix into SPI buffer
      - Reset frame bit position to 0
      - Preload first byte into SPI shift register
      - Ensure TRIS is set to tri-state (output disabled)
      
    CLK Falling Edge (IOCBF5):
      - Increment frame bit position
      - Check if NEXT bit is within our address range
      - If yes: Set TRIS=0 to enable output (actively drive bus high/low)
      - If no: Set TRIS=1 to disable output (tri-state, release bus)
      - Handle byte boundaries: read received data, load next TX byte
      
    Timing (2ms frame / 256 bits = 7.8us per bit):
      - CLK falling edge ISR has ~7.8us before next rising edge
      - TRIS change takes effect immediately
      - SPI module continues shifting independently
      
    Bus Sharing:
      - Only one device drives at a time (enforced by address ranges)
      - Push-pull drive when active (fast edges, no RC delay)
      - Tri-state when inactive (releases bus for other devices)
      
    Data Flow:
      - ScanMatrix() fills CurrentByteState[0] with 64-bit scan result
      - PrepareOutputBuffer() converts to SPIOutputBuffer[0-7]
      - SYNC ISR preloads SPIOutputBuffer[0] into SSP1BUF
      - SPI hardware shifts data out on CLK edges
      - CLK falling edge ISR controls TRIS to gate output onto bus
*/

#include "interrupt_manager.h"
#include "mcc.h"

void INTERRUPT_Initialize(void)
{
    // Disable Interrupt Priority Vectors (16CXXX Compatibility Mode)
    INTCONbits.IPEN = 0;
}

/**
 * SYNC Rising Edge Handler
 * Called when SYNC goes high - start of new frame
 */
static void SYNC_RisingEdge_Handler(void)
{
    // Ensure output is disabled at start of frame
    PEROUT_SetDigitalInput();   // TRIS = 1, tri-state
    
    // Reset frame position
    FrameBitPosition = 0;
    SPIByteIndex = 0;
    FrameInProgress = true;
    
    // Clear any pending SPI data/errors
    if (SSP1STATbits.BF)
    {
        uint8_t dummy = SSP1BUF;
        (void)dummy;
    }
    SSP1CON1bits.SSPOV = 0;
    
    // Preload first byte into SPI shift register
    // This byte will start shifting out on the first CLK rising edge
    SSP1BUF = SPIOutputBuffer[0];
}

/**
 * CLK Falling Edge Handler  
 * Called on each CLK falling edge - controls TRIS for next bit
 */
static void CLK_FallingEdge_Handler(void)
{
    if (!FrameInProgress)
    {
        // No active frame, keep output disabled
        PEROUT_SetDigitalInput();
        return;
    }
    
    // The rising edge just occurred (before this falling edge)
    // which shifted out the current bit. Now we prepare for the NEXT bit.
    
    // Increment bit position (the bit that WILL be shifted on next rising edge)
    FrameBitPosition++;
    
    // Check if NEXT bit is within our address range
    // Our range is BaseAddress to (BaseAddress + BitCount - 1)
    if (FrameBitPosition >= BaseAddress && 
        FrameBitPosition < (BaseAddress + BitCount))
    {
        // Next bit is ours - enable output to actively drive bus
        PEROUT_SetDigitalOutput();  // TRIS = 0, push-pull drive
    }
    else
    {
        // Next bit is not ours - tri-state to release bus
        PEROUT_SetDigitalInput();   // TRIS = 1, hi-Z
    }
    
    // Handle SPI byte boundaries
    // Every 8 bits, we need to load the next byte into the SPI buffer
    if ((FrameBitPosition & 0x07) == 0 && FrameBitPosition > 0)
    {
        // A complete byte has been shifted out
        
        // Read any received data (from MSTOUT) to clear BF flag
        if (SSP1STATbits.BF)
        {
            uint8_t rxByte = SSP1BUF;
            (void)rxByte;   // Not used in keyboard scanner
        }
        
        // Clear overflow if set
        SSP1CON1bits.SSPOV = 0;
        
        // Calculate which byte to load next
        SPIByteIndex = (uint8_t)(FrameBitPosition >> 3);
        
        // Load next byte into SPI buffer
        if (SPIByteIndex < SPI_BUFFER_SIZE)
        {
            // Still within our data range
            SSP1BUF = SPIOutputBuffer[SPIByteIndex];
        }
        else
        {
            // Past our data - send inactive state
            SSP1BUF = 0x00;
        }
    }
    
    // End of frame detection (256 bits)
    if (FrameBitPosition >= 256)
    {
        FrameInProgress = false;
        PEROUT_SetDigitalInput();   // Ensure tri-stated
    }
}

void __interrupt() INTERRUPT_InterruptManager(void)
{
    // IOC interrupt handler
    if (PIE0bits.IOCIE == 1 && PIR0bits.IOCIF == 1)
    {
        // Check SYNC rising edge first (higher priority - frame sync)
        if (IOCBFbits.IOCBF2 == 1)
        {
            SYNC_RisingEdge_Handler();
            IOCBFbits.IOCBF2 = 0;
        }
        
        // Check CLK falling edge (TRIS control)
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
