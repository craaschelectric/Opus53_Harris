// ConfigData.h
// Organ-specific configuration data
// Replace this file for each installation

#ifndef CONFIG_DATA_H
#define CONFIG_DATA_H

#include "Config.h"

// ============================================================
// Chain Configuration (parallel arrays)
// ============================================================
//   Chain 0: Multidrop input (keyboards + pistons), 144 bits
//   Chain 1: 595 output (SAM coils), 64 bits
//   Chain 2: 597 input (SAM sense), 26 bits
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
constexpr uint8_t  BACKLIGHT_PIN              = 1;    // HIGH = backlight on
constexpr uint8_t  SCREEN1_BACKLIGHT_SECONDS = 10;    // Backlight on-time in Screen 1 (standby)

// ============================================================
// Display Options
// ============================================================

constexpr bool HIDE_CONFIG_SCREEN = true;  // true = no Config button, Save spans full width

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

constexpr uint16_t SHIFT_INPUT_ADDR     = 0x08A;  // CWB address (placeholder)
constexpr uint8_t  SHIFT_MIDI_CHANNEL   = MIDI_CH_KEYBOARD_BASE;  // 0-indexed
constexpr uint8_t  SHIFT_MIDI_NOTE      = 127;

// ============================================================
// Touch Button MIDI Configuration
// ============================================================

constexpr uint8_t SAVE_BUTTON_MIDI_CHANNEL = MIDI_CH_KEYBOARD_BASE + 2;  // 0-indexed
constexpr uint8_t SAVE_BUTTON_MIDI_NOTE    = 125;

// ============================================================
// SET Piston Configuration
// ============================================================
// Physical input that sends MIDI while held and shows "SET" on display.
// NoteOn on press, NoteOff on release.

constexpr uint16_t SET_INPUT_ADDR      = 0x040;  // CWB address (placeholder - adjust per wiring)
constexpr uint8_t  SET_MIDI_CHANNEL    = MIDI_CH_KEYBOARD_BASE + 2;  // 0-indexed
constexpr uint8_t  SET_MIDI_NOTE       = 124;

// ============================================================
// Keyboard Configuration (parallel arrays)
// ============================================================
// Each entry is a contiguous range of input bits on a scan chain.
// MIDI note sent = lowNote + (bit position - startBit)
// Pistons are simply keyboard entries with their own channel/notes.

constexpr uint8_t NUM_KEYBOARDS = 5;

const uint8_t  kbdChain[MAX_KEYBOARDS]       = {  0,  0,    0,   0,0   };
const uint16_t kbdStartBit[MAX_KEYBOARDS]    = {  0,  0x48,0x41,0x85, 0x8B};
const uint16_t kbdEndBit[MAX_KEYBOARDS]      = { 0x3C,0x84,0x43,0x89,0x91};
const uint8_t  kbdMidiChannel[MAX_KEYBOARDS] = {
    MIDI_CH_KEYBOARD_BASE + 0,  // SW
    MIDI_CH_KEYBOARD_BASE + 1,  // Gt
    MIDI_CH_KEYBOARD_BASE + 2,  // Pistons
    MIDI_CH_KEYBOARD_BASE + 2,  // Pistons
    MIDI_CH_KEYBOARD_BASE + 2,  // Pistons

};
const uint8_t  kbdLowNote[MAX_KEYBOARDS]     = { 36,  36, 0, 8, 16};
const uint8_t  kbdVelocity[MAX_KEYBOARDS]    = {127, 127, 127, 127, 127};

// ============================================================
// Stop Configuration (parallel arrays)
// ============================================================
// 26 stops. Coils on chain 1 (595 output), sense on chain 2 (597 input).
//
// Stops are mapped to MIDI:
//   stopIndex 0-127  → MIDI_CH_STOPS_1, note = stopIndex
//   stopIndex 128-255 → MIDI_CH_STOPS_2, note = stopIndex - 128
//
// Sense 1 = ON (hardware polarity handled by inputInvertMask).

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
0x044,  // III Zimbel [14]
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
0x135   // Pos/HW [25]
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
0x134   // Pos/HW [25]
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
// SAM Retry Configuration
// ============================================================
// After a coil pulse ends, sense is checked against expected state.
// If mismatch, coil re-fires with pulse extended by SAM_RETRY_PULSE_INCREMENT_MS
// each attempt, up to SAM_RETRY_MAX total retries.

constexpr bool     SAM_RETRY_ENABLED = false;  // true = retry on sense mismatch
constexpr uint8_t  SAM_RETRY_MAX = 5;
constexpr uint16_t SAM_RETRY_PULSE_INCREMENT_MS = 100;

// ============================================================
// Input Inversion Mask
// ============================================================
// XOR mask applied to inputBuffer after each scan.
// Set bits to 1 to invert the corresponding input.
// Indexed as inputInvertMask[chain][word].
// Only words covering active input bits need non-zero entries.

const uint16_t inputInvertMask[MAX_CHAINS][WORDS_PER_CHAIN] = {
    // Chain 0: Multidrop input (keyboards + pistons), 144 bits = 9 words
    { 0xFFFF, 0xFFFF,0xFFFF,0xFFFF,0xFFEF,0xFFFF,0xFFFF,0xFFFF,0xFFFF },
    // Chain 1: 595 output (not an input chain, ignored)
    { 0 },
    // Chain 2: 597 input (SAM sense), 26 bits = 2 words
    { 0x4000, 0x0010, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
      0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
};

// ============================================================
// SysEx Configuration
// ============================================================
// Hauptwerk SysEx format: F0 7D 01 <lcd#> 00 <ascii data...> F7

constexpr uint8_t HW_SYSEX_MFG_ID  = 0x7D;
constexpr uint8_t HW_SYSEX_MSG_TYPE = 0x01;

// ============================================================
// Display Line Configuration (3 lines, each from SysEx)
// ============================================================
// Each line extracts text from a SysEx message matching displayLineLCD[].
// displayLineLabel[] is shown as a prefix on the TFT display.

constexpr uint8_t NUM_DISPLAY_LINES = 3;

const uint8_t displayLineLCD[NUM_DISPLAY_LINES]    = { 0x00, 0x02, 0x01 };
const uint8_t displayLineOffset[NUM_DISPLAY_LINES] = {    5,    5, 5 };
const uint8_t displayLineLen[NUM_DISPLAY_LINES]    = {   16,   16 ,16};
const char* const displayLineLabel[NUM_DISPLAY_LINES] = { "Mem", "SAVE", "Ready" };

#endif // CONFIG_DATA_H
