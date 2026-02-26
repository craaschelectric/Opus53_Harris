/**
  @Generated PIC10 / PIC12 / PIC16 / PIC18 MCUs Header File

  @Company:
    Craasch Electric

  @File Name:
    mcc.h

  @Summary:
    12x6 Matrix Keyboard Scanner Configuration with Hardware SPI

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
    
    - Bus Signals (Hardware SPI mode):
        CLK:    RB5 (SCK1 via PPS, IOC falling edge for TRIS control)
        SYNC:   RB2 (IOC rising edge for frame sync)
        PEROUT: RB4 (SDO1 via PPS, open-drain, TRIS-gated)
        MSTOUT: RB3 (SDI1 via PPS - directly connected)
    
    - Address Select:
        RC7: Base address select (low=0, high=0x40) with internal pullup
        
    Output: 64 bits total (12 rows * 5 full columns + 4 rows on column 5)
    
    Hardware SPI Operation:
        - SPI1 configured as slave, clocked by external CLK
        - Output data shifted out on CLK edges via SPI shift register
        - TRIS bit gates when SDO drives the bus (only during address window)
        - Push-pull drive when active (fast edges), tri-state when inactive
        - SYNC rising edge: latch scan data, preload SPI, reset bit counter
        - CLK falling edge: update TRIS for next bit's address check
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
#define LAST_COL_ROWS   1       // Last column only has 1 row (Row 0)
#define DIRECT_INPUTS   8       // PA6, PA7, PC6, PC7, RB0, RB1, RD0, RD4
#define TOTAL_BITS      72      // 12*5 + 1 + 8 = 69 bits, padded to 72 (9 bytes)

// SPI buffer size (72 bits = 9 bytes)
#define SPI_BUFFER_SIZE 9

// Bus protocol variables
extern uint8_t BaseAddress;         // Starting bit position (0 or 64)
extern uint8_t BitCount;            // Number of bits this device owns (64)
extern uint8_t EndAddress;          // BaseAddress + BitCount - 1

// SPI output buffer (byte-oriented for hardware SPI)
extern volatile uint8_t SPIOutputBuffer[SPI_BUFFER_SIZE];

// Frame state tracking
extern volatile uint16_t FrameBitPosition;  // Current bit position in frame (0-255)
extern volatile uint8_t SPIByteIndex;       // Current byte being shifted (0-31)
extern volatile bool FrameInProgress;       // True while processing a frame

// Legacy compatibility (for ScanMatrix)
extern uint64_t CurrentByteState[2];
extern uint64_t WorkingByteState[2];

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
 *   Initializes SPI1 as slave for bus communication
 */
void SPI1_Initialize(void);

/**
 * @Summary
 *   Scans the keyboard matrix and stores results in CurrentByteState
 * @Description
 *   Drives each column low one at a time, reads all rows,
 *   and assembles the 64-bit result
 */
void ScanMatrix(void);

/**
 * @Summary
 *   Converts 64-bit scan result to byte buffer for SPI
 * @Description
 *   Copies CurrentByteState[0] to SPIOutputBuffer[0-7]
 *   Handles bit ordering for SPI transmission (MSB first per byte)
 */
void PrepareOutputBuffer(void);

#endif  /* MCC_H */
/**
 End of File
*/
