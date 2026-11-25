#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <stdint.h>
#include <stdbool.h>

// Audio engine constants
#define SAMPLE_RATE_HZ      32000   // 32 kHz provides ~15 kHz audio bandwidth & clean I2C headroom
#define AUDIO_BLOCK_SIZE    64      // 2.0 ms latency per block at 32 kHz
#define SCOPE_BUFFER_SIZE   160     // Downsampled waveform points for TFT LCD oscilloscope

// Effect bitmask flags
#define FX_OVERDRIVE        (1 << 0)
#define FX_TREMOLO          (1 << 1)
#define FX_DELAY            (1 << 2)
#define FX_PITCH_MOD        (1 << 3)

typedef struct {
    // Active mode & effect states (Written by Core 0, Read by Core 1)
    volatile uint8_t  active_effects;     // Bitmask of FX_* flags
    volatile bool     tuner_mode;         // True = mute effects & run pitch detection
    volatile uint8_t  active_preset_slot; // 0 to 3

    // Normalized potentiometer parameters [0.0f, 1.0f] (Written by Core 0, Read by Core 1)
    volatile float    pot_drive_depth;    // Pot 1: Overdrive gain / Pitch-mod depth
    volatile float    pot_mod_rate;       // Pot 2: Tremolo LFO rate / Delay time
    volatile float    pot_mix_feedback;   // Pot 3: Wet/Dry mix / Delay feedback

    // Telemetry & Visualization (Written by Core 1, Read by Core 0)
    int16_t           scope_samples[SCOPE_BUFFER_SIZE];
    volatile bool     scope_ready;
    volatile float    input_peak_level;   // [0.0f, 1.0f] for clipping indicator

    // Tuner Output (Written by Core 0 Tuner Task, Read by Core 0 UI)
    float             detected_freq_hz;
    char              note_name[4];       // e.g., "E2 ", "A2 ", "D3 ", "G3 ", "B3 ", "E4 "
    float             cents_offset;       // [-50.0f, +50.0f]
    bool              signal_valid;       // True if guitar input exceeds noise gate
} SystemState_t;

// Persistent Preset Structure stored in EEPROM via PIO (16 bytes per slot)
typedef struct __attribute__((packed)) {
    uint16_t magic;         // 0xA55A validity tag
    uint8_t  effects_mask;
    uint8_t  reserved;
    float    pot1;
    float    pot2;
    float    pot3;
    uint8_t  crc8;          // Checksum for data integrity
} PedalPreset_t;

#endif
