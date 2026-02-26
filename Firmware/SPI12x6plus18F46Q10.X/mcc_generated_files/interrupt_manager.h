/**
  Generated Interrupt Manager Header File

  @Company:
    Craasch Electric

  @File Name:
    interrupt_manager.h

  @Summary:
    Interrupt manager for 12x6 Matrix Keyboard Scanner
*/

#ifndef INTERRUPT_MANAGER_H
#define INTERRUPT_MANAGER_H

#include <xc.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * @Summary
 *   Initializes the interrupt controller
 */
void INTERRUPT_Initialize(void);

/**
 * @Summary
 *   Enables global interrupts
 */
#define INTERRUPT_GlobalInterruptEnable() (INTCONbits.GIE = 1)

/**
 * @Summary
 *   Disables global interrupts
 */
#define INTERRUPT_GlobalInterruptDisable() (INTCONbits.GIE = 0)

/**
 * @Summary
 *   Enables peripheral interrupts
 */
#define INTERRUPT_PeripheralInterruptEnable() (INTCONbits.PEIE = 1)

/**
 * @Summary
 *   Disables peripheral interrupts
 */
#define INTERRUPT_PeripheralInterruptDisable() (INTCONbits.PEIE = 0)

#endif // INTERRUPT_MANAGER_H
/**
 End of File
*/
