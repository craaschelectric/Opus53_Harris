// ConfigData.h
// Organ-specific configuration data
// Replace this file for each installation

#ifndef CONFIG_DATA_H
#define CONFIG_DATA_H

#include "Config.h"

// ============================================================
// Chain Configuration (parallel arrays)
// ============================================================
//   Chain 0: Multidrop input (keyboards + pistons), 128 bits
//   Chain 1: 595 output (SAM coils), 128 bits
//   Chain 2: 597 input (SAM sense), 128 bits
// Pin 255 = unused (don't-care for unidirectional chains)

constexpr uint8_t NUM_CHAINS = 3;

const uint8_t  chainDataInPin[MAX_CHAINS]  = {  4, 255,  25 };// KbdIn, (unused), SensIn
const uint8_t  chainDataOutPin[MAX_CHAINS] = {255,  22, 255 };// (unused), CoilData, (unused)
const uint8_t  chainClockPin[MAX_CHAINS]   = {  6,   0,  27 };// KbdCLK, CoilCLK, SensCLK
const uint8_t  chainSyncPin[MAX_CHAINS]    = {  5,  21,  26 };// KbdLOAD, CoilLOAD, SensLOAD
const uint16_t chainBitsUsed[MAX_CHAINS]   = {144, 64, 26 };
const uint8_t  chainType[MAX_CHAINS]       = { CHAIN_TYPE_MULTIDROP, CHAIN_TYPE_SHIFTREG, CHAIN_TYPE_MULTIDROP };
const uint8_t  chainDir[MAX_CHAINS]        = { CHAIN_DIR_INPUT, CHAIN_DIR_OUTPUT, CHAIN_DIR_INPUT };

// ============================================================
// Power Management & Display Backlight
// ============================================================

constexpr uint8_t  POWER_SUPPLY_PIN          = 19;    // LOW = power on, HIGH = power off
constexpr uint8_t  BACKLIGHT_ON              = 1;    // HIGH = backlight on
constexpr uint8_t  SCREEN1_BACKLIGHT_SECONDS = 10;    // Backlight on-time in Screen 1 (standby)

// ============================================================
// Heartbeat Configuration
// ============================================================
// Hauptwerk sends periodic MIDI to indicate it's running.
// Mode (toggle/simple) and timeout are stored in EEPROM.
// Note and channel are fixed per installation.

constexpr uint8_t  HEARTBEAT_MIDI_CHANNEL = 0;   // 0-indexed channel
constexpr uint8_t  HEARTBEAT_MIDI_NOTE    = 0;   // Note number

// ============================================================
// MIDI Channel Assignments (0-indexed)
// ============================================================

constexpr uint8_t MIDI_CH_STOPS_1       = 0;   // Stops 0-127
constexpr uint8_t MIDI_CH_STOPS_2       = 1;   // Stops 128-255
constexpr uint8_t MIDI_CH_EXPRESSION    = 11;  // Expression CCs

// Keyboard MIDI channels (per keyboard entry)
constexpr uint8_t MIDI_CH_KEYBOARD_BASE = 3;   // Keyboards start at channel 4

// SHIFT offset: when SHIFT is held, MIDI channel += this value
constexpr uint8_t SHIFT_CHANNEL_OFFSET  = 8;

// ============================================================
// SHIFT Piston Configuration
// ============================================================
// A single special-purpose input bit. When held with another input,
// that input sends on channel + SHIFT_CHANNEL_OFFSET instead.
// If pressed and released alone, sends its own noteOn/noteOff.

constexpr uint16_t SHIFT_INPUT_ADDR     = ADDR_DISABLED;  // CWB address (placeholder)
constexpr uint8_t  SHIFT_MIDI_CHANNEL   = MIDI_CH_KEYBOARD_BASE;  // 0-indexed
constexpr uint8_t  SHIFT_MIDI_NOTE      = 127;

// ============================================================
// Keyboard Configuration (parallel arrays)
// ============================================================
// Each entry is a contiguous range of input bits on a scan chain.
// MIDI note sent = lowNote + (bit position - startBit)
// Pistons are simply keyboard entries with their own channel/notes.

constexpr uint8_t NUM_KEYBOARDS = 6; // Gt 1-60, Gt 61, Sw 1-48, Sw 49-60, Sw 61, Pistons

const uint8_t  kbdChain[MAX_KEYBOARDS]       = {  0,  2,    0,    0,  2,   2 };
const uint16_t kbdStartBit[MAX_KEYBOARDS]    = {  0,  0x21,0x48,0x3C, 0x20, 0x60};
const uint16_t kbdEndBit[MAX_KEYBOARDS]      = { 59,  0x21,0x77,0x47, 0x20, 0x77};
const uint8_t  kbdMidiChannel[MAX_KEYBOARDS] = {
    MIDI_CH_KEYBOARD_BASE + 0,  // Gt 1-60
    MIDI_CH_KEYBOARD_BASE + 0,  // Gt 61
    MIDI_CH_KEYBOARD_BASE + 1,      // Sw 1-48
    MIDI_CH_KEYBOARD_BASE + 1,      // Sw 49-60
    MIDI_CH_KEYBOARD_BASE + 1,      // Sw 61
    MIDI_CH_KEYBOARD_BASE + 2       // Pistons
};
const uint8_t  kbdLowNote[MAX_KEYBOARDS]     = { 36,  96, 36, 84, 96, 0 };
const uint8_t  kbdVelocity[MAX_KEYBOARDS]    = {127, 127, 127, 127, 127, 127 };

// ============================================================
// Stop Configuration (parallel arrays)
// ============================================================
// 49 stops. Coils on chain 1 (595 output), sense on chain 2 (597 input).
// Addresses from SAM discovery tool.
//
// Stops are mapped to MIDI:
//   stopIndex 0-127  → MIDI_CH_STOPS_1, note = stopIndex
//   stopIndex 128-255 → MIDI_CH_STOPS_2, note = stopIndex - 128
//
// Sense LOW = tab ON for SAM stops.

constexpr uint8_t NUM_STOPS = 26;

// Physical sense input (CWB address) - chain 2 input
const uint16_t stopSenseAddr[MAX_STOPS] = {
0x218,  // 16 Subbass [0]
0x216,  // 8 Prinzipal [1]
0x201,  // 8 Flute [2]
0x203,  // 4 Choralbass [3]
0x205,  // 2 Octav [4]
0x209,  // III Mixture [5]
0x207,  // 16 Dulzian [6]
0x20B,  // 4 Krummhorn [7]
0x20D,  // HW/P [8]
0x20F,  // Pos/P [9]
0x210,  // 8 Flute [10]
0x200,  // 4 Koppel [11]
0x212,  // 2 Prinzipal [12]
0x202,  // 1 1/3 Quint [13]
0x214,  // III Zimbel [14]
0x204,  // 8 Krummhorn [15]
0x219,  // Trem [16]
0x206,  // 8 Prinzipal [17]
0x211,  // 8 Rohrflute [18]
0x208,  // 4 Octave [19]
0x213,  // 2 2/3 Nasat [20]
0x20A,  // 2 Octav [21]
0x215,  // 1 3/5 Terz [22]
0x217,  // IV Scharf [23]
0x20C,  // 16 Dulzian [24]
0x20E,  // Pos/HW [25]
};

// SAM ON coil output (CWB address) - chain 1 output
const uint16_t stopOnCoilAddr[MAX_STOPS] = {
0x117,  // 16 Subbass [0]
0x115,  // 8 Prinzipal [1]
0x113,  // 8 Flute [2]
0x111,  // 4 Choralbass [3]
0x10E,  // 2 Octav [4]
0x10C,  // III Mixture [5]
0x10A,  // 16 Dulzian [6]
0x108,  // 4 Krummhorn [7]
0x126,  // HW/P [8]
0x124,  // Pos/P [9]
0x122,  // 8 Flute [10]
0x11E,  // 4 Koppel [11]
0x11C,  // 2 Prinzipal [12]
0x11A,  // 1 1/3 Quint [13]
0x12C,  // III Zimbel [14]
0x12A,  // 8 Krummhorn [15]
0x128,  // Trem [16]
0x132,  // 8 Prinzipal [17]
0x130,  // 8 Rohrflute [18]
0x12E,  // 4 Octave [19]
0x13E,  // 2 2/3 Nasat [20]
0x13C,  // 2 Octav [21]
0x13A,  // 1 3/5 Terz [22]
0x138,  // IV Scharf [23]
0x136,  // 16 Dulzian [24]
0x135  // Pos/HW [25]

};

// SAM OFF coil output (CWB address) - chain 1 output
const uint16_t stopOffCoilAddr[MAX_STOPS] = {
0x118,  // 16 Subbass [0]
0x116,  // 8 Prinzipal [1]
0x114,  // 8 Flute [2]
0x112,  // 4 Choralbass [3]
0x10F,  // 2 Octav [4]
0x10D,  // III Mixture [5]
0x10B,  // 16 Dulzian [6]
0x109,  // 4 Krummhorn [7]
0x127,  // HW/P [8]
0x125,  // Pos/P [9]
0x123,  // 8 Flute [10]
0x11F,  // 4 Koppel [11]
0x11D,  // 2 Prinzipal [12]
0x11B,  // 1 1/3 Quint [13]
0x12D,  // III Zimbel [14]
0x12B,  // 8 Krummhorn [15]
0x129,  // Trem [16]
0x133,  // 8 Prinzipal [17]
0x131,  // 8 Rohrflute [18]
0x12F,  // 4 Octave [19]
0x13F,  // 2 2/3 Nasat [20]
0x13D,  // 2 Octav [21]
0x13B,  // 1 3/5 Terz [22]
0x139,  // IV Scharf [23]
0x137,  // 16 Dulzian [24]
0x134  // Pos/HW [25]
};

// Light output (ADDR_DISABLED for all SAM stops - no separate indicators)
const uint16_t stopLightAddr[MAX_STOPS] = {
    ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED,
    ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED,
    ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED,
    ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED,
    ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED,
    ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED, ADDR_DISABLED,
    ADDR_DISABLED, ADDR_DISABLED
};

// Per-stop SAM pulse time override (0 = use default SAM_PULSE_MS)
const uint16_t stopPulseMs[MAX_STOPS] = { 0 };

// ============================================================
// Expression Configuration
// ============================================================
// Two types:
//   EXPR_ANALOG:   Reads analog pin, CC = raw >> 3 (0-127)
//   EXPR_DISCRETE: Counts HIGH inputs in CWB range, CC = count of HIGHs
//
// Both types send all intermediate CC values when value changes.

constexpr uint8_t NUM_EXPRESSIONS = 2;  // Example: 2 analog + 1 discrete

// Type: EXPR_ANALOG or EXPR_DISCRETE
const uint8_t exprType[MAX_EXPRESSIONS] = { EXPR_DISCRETE , EXPR_DISCRETE };

// Common: MIDI CC number, channel, deadband
const uint8_t exprMidiCC[MAX_EXPRESSIONS]      = { 11, 12};
const uint8_t exprMidiChannel[MAX_EXPRESSIONS]  = { MIDI_CH_EXPRESSION, MIDI_CH_EXPRESSION };
const uint8_t exprDeadband[MAX_EXPRESSIONS]     = { 0, 0 };  // 0 deadband for discrete (every change matters)

// Analog-only: pin (ignored for discrete)
const uint8_t exprAnalogPin[MAX_EXPRESSIONS]    = { 43, 43 };

// Discrete-only: start and end CWB addresses (ignored for analog)
// CC value = number of HIGH inputs in [start..end] range. All on same chain.
const uint16_t exprDiscreteStart[MAX_EXPRESSIONS] = { ADDR_DISABLED, ADDR_DISABLED };  // Placeholder CWB
const uint16_t exprDiscreteEnd[MAX_EXPRESSIONS]   = { ADDR_DISABLED, ADDR_DISABLED };  // Placeholder CWB

// ============================================================
// SysEx Configuration
// ============================================================
// Hauptwerk SysEx format: F0 7D 01 <lcd#> 00 <ascii data...> F7

constexpr uint8_t HW_SYSEX_MFG_ID  = 0x7D;
constexpr uint8_t HW_SYSEX_MSG_TYPE = 0x01;

// ============================================================
// Display Line Configuration (4 lines, each from SysEx)
// ============================================================

const uint8_t displayLineLCD[4]    = { 0x05, 0x05, 0xFF, 0xFF };
const uint8_t displayLineOffset[4] = {    5,   25,    0,    0 };
const uint8_t displayLineLen[4]    = {   16,   16,    0,    0 };
const char* const displayLineLabel[4]  = { "Memory", "Crescendo", "", "" };

#endif // CONFIG_DATA_H
