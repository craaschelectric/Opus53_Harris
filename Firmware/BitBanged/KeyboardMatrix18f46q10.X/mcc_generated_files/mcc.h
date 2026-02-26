/**
  @Generated PIC10 / PIC12 / PIC16 / PIC18 MCUs Header File

  @Company:
    Craasch Electric

  @File Name:
    mcc.h

  @Summary:
    12x6 Matrix Keyboard Scanner Configuration (68-bit output)

  @Description:
    Matrix Configuration:
    - 12 Rows (directly connected inputs with pullups):
        Row 0:  RA0     Row 6:  RA3
        Row 1:  RC0     Row 7:  RC3
        Row 2:  RA1     Row 8:  RA4
        Row 3:  RC1     Row 9:  RC4
        Row 4:  RA2     Row 10: RA5
        Row 5:  RC2     Row 11: RC5
    
    - 6 Columns (directly connected outputs, directly driven low to scan):
        Col 0: RD1      Col 3: RD6
        Col 1: RD5      Col 4: RD3
        Col 2: RD2      Col 5: RD7 (only 4 rows on this column)
    
    - 4 Additional Direct Inputs (directly connected with pullups):
        Bit 64: RA6
        Bit 65: RA7
        Bit 66: RC6
        Bit 67: RC7
    
    - Bus Signals (directly connected):
        CLK:    RB5 (interrupt-on-change for clock edges)
        SYNC:   RB2 (sync pulse)
        PEROUT: RB4 (peripheral output - data to bus master)
    
    - Base Address: Hard-coded at compile time (see BASE_ADDRESS define)
        
    Output: 68 bits total (64 from matrix + 4 direct inputs)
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
#define MATRIX_BITS     64      // 12*5 + 4 = 64 bits from matrix
#define EXTRA_BITS      5       // RA6, RA7, RC6, RC7,Rb0
#define TOTAL_BITS      69      // Total output bits
#define REVERSE_BITS    0      // Reverses the row bits

// ============================================================================
// BASE ADDRESS CONFIGURATION
// Change this value to set the base address for this board
// ============================================================================
#define BASE_ADDRESS    0       // Set to 0, 68, 136, etc. as needed

// Bus protocol variables
extern int BaseAddress;
extern uint8_t StartAddress;
extern uint8_t EndAddress;
extern bool InputConfig;
extern int ClockCount;
extern int CurrentStateSync;
extern int CurrentStateCLK;
// Bus protocol variables
int BaseAddress = BASE_ADDRESS;     // From mcc.h define
uint8_t StartAddress = 0;
uint8_t EndAddress = 71;            // 68 bits: 0-67
bool InputConfig = true;            // true = we output data to bus
uint8_t CurrentByteState[10] = {0};  // [0] = bits 0-63, [1] = bits 64-67
uint8_t WorkingByteState[10] = {0};
uint8_t MaskByte=0;
int ClockCount = 0;
int CurrentStateSync = 0;
int CurrentStateCLK = 0;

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
 *   Initializes the oscillator to 64MHz HFINTOSC
 */
void OSCILLATOR_Initialize(void);

/**
 * @Summary
 *   Initializes the PMD module
 */
void PMD_Initialize(void);

/**
 * @Summary
 *   Scans the keyboard matrix and extra inputs, stores results in CurrentByteState
 * @Description
 *   Drives each column low one at a time, reads all rows,
 *   reads the 4 extra inputs, and assembles the 68-bit result
 */
void ScanMatrix(void);

#endif  /* MCC_H */
/**
 End of File
*/
