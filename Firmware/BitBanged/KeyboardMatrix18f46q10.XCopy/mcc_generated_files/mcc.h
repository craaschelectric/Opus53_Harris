/**
  @Generated PIC10 / PIC12 / PIC16 / PIC18 MCUs Header File

  @Company:
    Craasch Electric

  @File Name:
    mcc.h

  @Summary:
    12x6 Matrix Keyboard Scanner Configuration

  @Description:
    Matrix Configuration:
    - 12 Rows (directly connected inputs with pullups, directly read when column is driven low):
        Row 0:  RA0
        Row 1:  RC0
        Row 2:  RA1
        Row 3:  RC1
        Row 4:  RA2
        Row 5:  RC2
        Row 6:  RA3
        Row 7:  RC3
        Row 8:  RA4
        Row 9:  RC4
        Row 10: RA5
        Row 11: RC5
    
    - 6 Columns (directly connected outputs, directly driven low to scan):
        Col 0: RD1
        Col 1: RD5
        Col 2: RD2
        Col 3: RD6
        Col 4: RD3
        Col 5: RD7 (only 4 rows on this column)
    
    - Bus Signals (directly connected):
        CLK:    RB5 (interrupt-on-change for clock edges)
        SYNC:   RB2 (sync pulse)
        PEROUT: RB4 (peripheral output - data to bus master)
    
    - Address Select:
        RC7: Base address select (low=0, high=0x40) with internal pullup
        
    Output: 64 bits total (12 rows * 5 full columns + 4 rows on column 5)
*/

#ifndef MCC_H
#define MCC_H

#include <xc.h>
#include "device_config.h"
#include "pin_manager.h"
#include <stdint.h>
#include <stdbool.h>
#include "interrupt_manager.h"

// Bit manipulation macros
#define bitset(var, bitno)    ((var) |= 1UL << (bitno))
#define bitclr(var, bitno)    ((var) &= ~(1UL << (bitno)))

// Matrix dimensions
#define NUM_ROWS        12
#define NUM_COLS        6
#define LAST_COL_ROWS   4       // Last column only has 4 rows
#define TOTAL_BITS      64      // 12*5 + 4 = 64 bits

// Bus protocol variables
extern int BaseAddress;
extern uint8_t StartAddress;
extern uint8_t EndAddress;
extern bool InputConfig;
extern uint64_t CurrentByteState[2];
extern uint64_t WorkingByteState[2];
extern uint64_t AndingByte;
extern uint64_t MaskByte;
extern uint64_t InitialMaskByte;
extern int ClockCount;
extern int CurrentStateSync;
extern int CurrentStateCLK;

// Temporary variables
extern uint64_t temp;
extern uint64_t temp2;
extern int i;
extern int j;

/**
 * @Summary
 *   Initializes the device to the default states
 */
void SYSTEM_Initialize(void);

/**
 * @Summary
 *   Initializes the oscillator to 32MHz HFINTOSC
 */
void OSCILLATOR_Initialize(void);

/**
 * @Summary
 *   Initializes the PMD module
 */
void PMD_Initialize(void);

/**
 * @Summary
 *   Scans the keyboard matrix and stores results in CurrentByteState
 * @Description
 *   Drives each column low one at a time, reads all rows,
 *   and assembles the 64-bit result
 */
void ScanMatrix(void);

#endif  /* MCC_H */
/**
 End of File
*/
