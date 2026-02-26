/**
  Generated Interrupt Manager Source File

  @Company:
    Craasch Electric

  @File Name:
    interrupt_manager.c

  @Summary:
    Interrupt-driven bus protocol for 12x6 Matrix Keyboard Scanner

  @Description:
    Multi-drop bus protocol implementation:
    
    SYNC Rising Edge:
      - Latches current keyboard state into WorkingByteState
      - Resets ClockCount to -1
      
    CLK Rising Edge (InputConfig = true, we output data to bus):
      - If within our address range (BaseAddress + StartAddress to EndAddress):
        - Output the appropriate bit from WorkingByteState to PEROUT
      - Otherwise tri-state PEROUT
      
    CLK Falling Edge (InputConfig = false, we receive data from bus):
      - Would read data from MSTOUT and assemble into CurrentByteState
      - Not used in this keyboard scanner application
      
    Data Format:
      - 64 bits total (bits 0-63)
      - Bit 0 output first on CLK 0 (after sync), Bit 63 output last on CLK 63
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
            
            if (InputConfig)  // We are outputting data to the bus
            {
                // Check if this clock is within our address range
                if (((ClockCount - BaseAddress) >= StartAddress) &&
                    ((ClockCount - BaseAddress) <= EndAddress))
                {
                    // Calculate which bit to output
                    uint8_t bitIndex = (ClockCount - BaseAddress) - StartAddress;
                    
                    // Get the bit from WorkingByteState
                    // WorkingByteState[0] contains bits 0-63
                    uint64_t bitMask = 1ULL << bitIndex;
                    
                    if ((WorkingByteState[0] & bitMask) != 0)
                    {
                        // Key pressed - output HIGH
                        // Note: Protocol uses negative logic on the bus
                        // Key ON (pressed) = output drive LOW (active)
                        PEROUT_SetLow();
                        PEROUT_SetDigitalOutput();
                    }
                    else
                    {
                        // Key not pressed - output LOW (or high-Z)
                        // Key OFF = output HIGH (inactive/high-Z)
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
        }
        
    }
    else
    {
        // Unhandled Interrupt
    }
}

/**
 End of File
*/
