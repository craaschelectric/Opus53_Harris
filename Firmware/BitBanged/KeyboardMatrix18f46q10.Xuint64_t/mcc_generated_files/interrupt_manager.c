/**
  Generated Interrupt Manager Source File

  @Company:
    Craasch Electric

  @File Name:
    interrupt_manager.c

  @Summary:
    Interrupt-driven bus protocol for 12x6 Matrix Keyboard Scanner (68-bit output)

  @Description:
    Multi-drop bus protocol implementation (OUTPUT ONLY):
    
    SYNC Rising Edge:
      - Latches current keyboard state into WorkingByteState
      - Resets ClockCount to -1
      
    CLK Rising Edge:
      - If within our address range (BaseAddress + StartAddress to EndAddress):
        - Output the appropriate bit from WorkingByteState to PEROUT
        - Bits 0-63 from WorkingByteState[0]
        - Bits 64-67 from WorkingByteState[1]
      - Otherwise tri-state PEROUT
      
    Data Format:
      - 68 bits total (bits 0-67)
      - Bit 0 output first on CLK 0 (after sync), Bit 67 output last
      - Key pressed = bit value 1, key not pressed = bit value 0
*/

#include "interrupt_manager.h"
#include "mcc.h"

void INTERRUPT_Initialize(void)
{
    // Disable Interrupt Priority Vectors (16CXXX Compatibility Mode)
    INTCONbits.IPEN = 0;
}

void __interrupt() INTERRUPT_InterruptManager(void)
{
    // IOC interrupt handler
    if (PIE0bits.IOCIE == 1 && PIR0bits.IOCIF == 1)
    {
        PIN_MANAGER_IOC();
        
        // CLK Rising Edge - Output data to bus
        if (CLK_GetValue() == 1)
        {
            ClockCount++;
            
            // Check if this clock is within our address range
            int bitIndex = ClockCount - BaseAddress - StartAddress;
            
            if ((bitIndex >= 0) && (bitIndex <= (EndAddress - StartAddress)))
            {
                uint8_t bitValue;
                
                // Get the bit value from the appropriate word
                if (bitIndex < 64)
                {
                    // Bits 0-63 are in WorkingByteState[0]
                    bitValue = (WorkingByteState[0] >> bitIndex) & 1;
                }
                else
                {
                    // Bits 64-67 are in WorkingByteState[1]
                    bitValue = (WorkingByteState[1] >> (bitIndex - 64)) & 1;
                }
                
                if (bitValue != 0)
                {
                    // Key pressed - drive bus LOW (active)
                    // Note: Protocol uses negative logic on the bus
                    PEROUT_SetLow();
                    PEROUT_SetDigitalOutput();
                }
                else
                {
                    // Key not pressed - release bus (high-Z with pullup)
                    PEROUT_SetHigh();
                    PEROUT_SetDigitalOutput();
                    __delay_us(1);
                    PEROUT_SetDigitalInput();  // Release to high-Z
                }
            }
            else
            {
                // Not our address range - tri-state the output
                PEROUT_SetDigitalInput();
            }
        }
        
        // CLK Falling Edge - Nothing to do for output-only device
        // (Removed MSTOUT input handling)
    }
}

/**
 End of File
*/
