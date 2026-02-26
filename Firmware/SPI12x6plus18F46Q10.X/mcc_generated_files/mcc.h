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
    - 12 Rows (inputs with pullups):
        Row 0:  RA0     Row 6:  RA3
        Row 1:  RC0     Row 7:  RC3
        Row 2:  RA1     Row 8:  RA4
        Row 3:  RC1     Row 9:  RC4
        Row 4:  RA2     Row 10: RA5
        Row 5:  RC2     Row 11: RC5
    
    - 6 Columns (outputs):
        Col 0: RD1      Col 3: RD6
        Col 1: RD5      Col 4: RD3
        Col 2: RD2      Col 5: RD7 (only Row 0 connected)
    
    - 8 Direct Inputs (active low):
        PA6, PA7, PC6, PC7, RB0, RB1, RD0, RD4
    
    - Bus Signals (Hardware SPI mode):
        CLK:    RB5 (SCK1 via PPS, IOC falling edge for TRIS control)
        SYNC:   RB2 (IOC rising edge for frame sync)
        PEROUT: RB4 (SDO1 via PPS, push-pull, TRIS-gated)
        MSTOUT: RB3 (SDI1 via PPS)
    
    Hardware SPI Operation:
        - SPI1 slave mode, clocked by external CLK
        - TRIS gates SDO onto bus only during address window
        - Push-pull drive when active, tri-state when inactive
        - SYNC rising edge: scan matrix, preload SPI buffer
        - CLK falling edge: update TRIS for next bit
*/

#ifndef MCC_H
#define MCC_H

#include <xc.h>
#include "device_config.h"
#include "pin_manager.h"
#include <stdint.h>
#include <stdbool.h>
#include "interrupt_manager.h"

//=============================================================================
// MAGIC NUMBERS - Configure these for your application
//=============================================================================

// Base address: starting bit position on the bus for this device
#define BASE_ADDRESS    0

// Total bits: number of bits this device outputs
// 12 rows x 5 columns + 1 row on column 5 + 8 direct inputs = 69 bits
// Padded to 72 for byte alignment
#define BIT_COUNT       72

//=============================================================================
// DERIVED VALUES - Do not modify
//=============================================================================

// SPI buffer size in bytes (rounded up to whole bytes)
#define SPI_BUFFER_SIZE ((BIT_COUNT + 7) / 8)

//=============================================================================
// Function Prototypes
//=============================================================================

void SYSTEM_Initialize(void);
void OSCILLATOR_Initialize(void);
void PMD_Initialize(void);
void SPI1_Initialize(void);
void ScanMatrix(void);
void PrepareOutputBuffer(void);

#endif  /* MCC_H */
/**
 End of File
*/
