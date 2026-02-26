# SerialPedalMatrix - MIDI Pedal Board Scanner

## Project Overview

This project implements a 12-row × 3-column key matrix scanner for an organ pedalboard, outputting standard MIDI messages via serial UART at 31250 baud.

**Target MCU:** PIC18F46Q10 TQFP @ 64 MHz internal oscillator

**Note Range:** MIDI notes 36 (C2) to 71 (B4) - 36 notes total

---

## Hardware Configuration

### Pin Assignments

#### Row Inputs (active-low with internal pull-ups)
Directly sense pressed keys when corresponding column is driven low.

| Row | Pin | Port Bit | MIDI Notes (Cols 0,1,2) |
|-----|-----|----------|-------------------------|
| 0   | RA0 | PORTA.0  | 36, 48, 60              |
| 1   | RA2 | PORTA.2  | 37, 49, 61              |
| 2   | RA4 | PORTA.4  | 38, 50, 62              |
| 3   | RA6 | PORTA.6  | 39, 51, 63              |
| 4   | RC0 | PORTC.0  | 40, 52, 64              |
| 5   | RC2 | PORTC.2  | 41, 53, 65              |
| 6   | RD0 | PORTD.0  | 42, 54, 66              |
| 7   | RD2 | PORTD.2  | 43, 55, 67              |
| 8   | RD4 | PORTD.4  | 44, 56, 68              |
| 9   | RD6 | PORTD.6  | 45, 57, 69              |
| 10  | RC4 | PORTC.4  | 46, 58, 70              |
| 11  | RC6 | PORTC.6  | 47, 59, 71              |

#### Column Outputs (directly driven, active-low select)
Push-pull outputs on PORTA odd bits. Idle HIGH, driven LOW to scan.

| Column | Pin | Port Bit | MIDI Note Range |
|--------|-----|----------|-----------------|
| 0      | RA1 | PORTA.1  | 36-47 (C2-B2)   |
| 1      | RA3 | PORTA.3  | 48-59 (C3-B3)   |
| 2      | RA5 | PORTA.5  | 60-71 (C4-B4)   |

**Note:** PORTA is shared between rows (even bits 0,2,4,6) and columns (odd bits 1,3,5).

#### MIDI Output
| Function | Pin | Notes |
|----------|-----|-------|
| TX       | RC7 | EUSART1 via PPS, 31250 baud |

---

## MIDI Note Mapping Formula

```
MIDI Note = (Column × 12) + Row + 36
```

Where:
- `Column` = 0 to 2
- `Row` = 0 to 11
- Result = 36 to 71

Each column represents one octave of 12 notes:
- Column 0: C2-B2 (notes 36-47)
- Column 1: C3-B3 (notes 48-59)
- Column 2: C4-B4 (notes 60-71)

---

## Register Configuration Details

### UART Configuration for 31250 Baud MIDI

**System Clock:** 64 MHz HFINTOSC

**Baud Rate Calculation:**
```
Using BRG16=1 (16-bit generator) and BRGH=1 (high speed):
Baud = FOSC / (4 × (SPxBRG + 1))
31250 = 64000000 / (4 × (SPxBRG + 1))
SPxBRG = 511 = 0x01FF

Verification: 64000000 / (4 × 512) = 31250 Hz (exact!)
```

**Register Values:**

| Register  | Value | Description |
|-----------|-------|-------------|
| BAUD1CON  | 0x08  | BRG16=1 (16-bit baud generator) |
| SP1BRGL   | 0xFF  | Low byte of 511 |
| SP1BRGH   | 0x01  | High byte of 511 |
| TX1STA    | 0x24  | TXEN=1, BRGH=1, async 8-bit |
| RC1STA    | 0x80  | SPEN=1, receiver disabled |
| RC7PPS    | 0x09  | Route TX1 to RC7 |

### Timer0 Configuration (8ms Period)

**Timer Calculation:**
```
Clock source: FOSC/4 = 16 MHz
Prescaler: 1:512
Timer tick rate: 16 MHz / 512 = 31.25 kHz (32 µs per tick)
Period register: TMR0H = 249

Period = (TMR0H + 1) × 32 µs = 250 × 32 µs = 8000 µs = 8 ms
```

**Register Values:**

| Register | Value | Description |
|----------|-------|-------------|
| T0CON1   | 0x49  | FOSC/4 clock, 1:512 prescaler, sync |
| T0CON0   | 0x80  | Timer enabled, 8-bit mode, 1:1 postscaler |
| TMR0H    | 0xF9  | Period register = 249 |
| TMR0L    | 0x00  | Counter register (auto-reloads) |

### Pin Configuration

**Row Inputs (PORTA bits 0,2,4,6):**
```c
TRISA |= 0x55;      // Input mode
ANSELA &= ~0x55;    // Digital mode
WPUA |= 0x55;       // Weak pull-ups enabled
```

**Row Inputs (PORTC bits 0,2,4,6):**
```c
TRISC |= 0x55;      // Input mode
ANSELC &= ~0x55;    // Digital mode
WPUC |= 0x55;       // Weak pull-ups enabled
```

**Row Inputs (PORTD bits 0,2,4,6):**
```c
TRISD |= 0x55;      // Input mode
ANSELD &= ~0x55;    // Digital mode
WPUD |= 0x55;       // Weak pull-ups enabled
```

**Column Outputs (PORTA bits 1,3,5):**
```c
LATA |= 0x2A;       // Initial state HIGH (inactive)
TRISA &= ~0x2A;     // Output mode
ANSELA &= ~0x2A;    // Digital mode
ODCONA &= ~0x2A;    // Push-pull drivers
```

---

## Scanning Algorithm

### Matrix Scan Sequence (per 8ms timer period)

1. **For each column (0, 1, 2):**
   - Drive column LOW (select via RA1, RA3, or RA5)
   - Wait 10 µs for settling
   - Read all 12 row inputs
   - Drive column HIGH (deselect)
   
2. **Debouncing (2-sample):**
   - Compare current reading to previous reading
   - If they match AND differ from stable state → accept change
   - This requires 16ms (2 × 8ms) for state change confirmation

3. **MIDI Message Generation:**
   - On key press: Send Note On (0x90, note, 0x7F)
   - On key release: Send Note Off (0x80, note, 0x00)

### Timing Analysis

| Operation | Duration | Notes |
|-----------|----------|-------|
| Full matrix scan | ~45 µs | 3 columns × 15 µs each |
| MIDI message (3 bytes) | 960 µs | At 31250 baud |
| Maximum scan period usage | < 1 ms | Well under 8 ms budget |
| Debounce time | 16 ms | 2 consecutive matching readings |
| Worst-case latency | 8 ms | Key press to MIDI output |

---

## Design Decisions

### Polled Timer vs Interrupt-Driven

The implementation uses polled timer operation (checking TMR0IF in the main loop) rather than interrupts. This is appropriate because:
- There are no other tasks competing for CPU time
- No MIDI input processing required
- Simpler code with no ISR complexity
- Power consumption is not a concern (mains-powered organ console)

### Blocking UART Transmit

The UART uses blocking transmit (wait for buffer ready before sending). This is acceptable because:
- Typical usage: 1-2 pedal notes at a time
- Even 5 simultaneous note changes: ~4.8ms blocking time
- No other time-critical tasks to service
- A circular buffer would add complexity without solving a real problem

---

## MIDI Message Format

### Note On (Key Press)
```
Byte 1: 0x90 (Note On, Channel 1)
Byte 2: Note number (36-71)
Byte 3: 0x7F (Velocity = 127)
```

### Note Off (Key Release)
```
Byte 1: 0x80 (Note Off, Channel 1)
Byte 2: Note number (36-71)
Byte 3: 0x00 (Velocity = 0)
```

---

## Files Modified from MCC Generated Code

1. **main.c** - Complete rewrite with matrix scanning logic
2. **mcc_generated_files/pin_manager.c** - Changed PPS from RC6 to RC7
3. **mcc_generated_files/eusart1.c** - Changed baud rate from ~9600 to 31250

---

## Building and Programming

1. Open project in MPLAB X IDE
2. Select PIC18F46Q10 as target device
3. Build project (XC8 compiler)
4. Program using PICkit or ICD programmer

---

## Potential Enhancements

1. **Running Status:** MIDI allows omitting repeated status bytes to reduce bandwidth.

2. **Velocity Sensing:** If hardware supports two contacts per key, velocity could be calculated from timing.

3. **MIDI Channel Selection:** Could add DIP switches or jumpers to select MIDI channel 1-16.

4. **Active Sensing:** Could send 0xFE every 300ms per MIDI spec for connection monitoring.
