/*
 * leviasynth_values.h: ASM Leviasynth value scalings (stored word -> shown value).
 *
 * Documentation in C form, mirroring VALUES.md. WORK IN PROGRESS.
 *
 * Times and FX values use the Hydrasynth's display tables, which the
 * Leviasynth shares. They aren't copied here: take them from
 * hydrasynth-editor (MIT, src/params/generated.ts, DISPLAY_TABLES) or
 * Edisyn (Apache-2.0, ASMHydrasynth.java), and keep their licence notice.
 * The LEVIA_TABLE_* numbers are hydrasynth-editor's DISPLAY_TABLES indices.
 *
 * Part of https://github.com/chrislongo/asm-leviasynth-patch-format.
 * Licence: MIT (include/LICENSE). The Markdown documentation is CC BY 4.0.
 * SPDX-License-Identifier: MIT
 */
#ifndef LEVIASYNTH_VALUES_H
#define LEVIASYNTH_VALUES_H

#include <math.h>
#include <stdint.h>

/* Hydrasynth display tables (index = raw value), by hydrasynth-editor index. */
enum {
    LEVIA_TABLE_DELAY_TIME   = 5,  /* delay time, 1.0 ms - 3.00 s */
    LEVIA_TABLE_DRY_WET      = 7,  /* 0.0 - 100.0 % */
    LEVIA_TABLE_ATTACK_CURVE = 8,  /* Exp -64 .. Log 64 */
    LEVIA_TABLE_ATTACK       = 9,  /* env attack and hold, Fast: 0 ms - 36 s */
    LEVIA_TABLE_SYNC         = 10, /* BPM-synced env segment, 0-27 */
    LEVIA_TABLE_DECAY        = 11, /* env decay and release, Fast: 0 ms - 60 s */
    LEVIA_TABLE_CURVE        = 12, /* decay/release curve, Log -64 .. Exp 64 */
    LEVIA_TABLE_ENV_DELAY    = 13, /* env and LFO delay (Fast), 0-127 -> 0 ms - 32 s; Slow env delay is 2x */
    /* LFO fade-in is NOT t16: it is 100 ms per step (raw * 100 ms). */
    LEVIA_TABLE_LFO_SYNC     = 18, /* BPM-synced LFO rate: 64, 32 ... 1/64 T (0-26) */
    LEVIA_TABLE_FX_RATE      = 28, /* chorus/flanger/phaser/tremolo/rotary rate, Hz */
    LEVIA_TABLE_LOFI_CUTOFF  = 29,
    LEVIA_TABLE_LOFI_RESO    = 30,
    LEVIA_TABLE_LOFI_OUTPUT  = 31, /* index raw - 58 */
    LEVIA_TABLE_LOFI_SAMPLE  = 32, /* index raw - 1 */
    LEVIA_TABLE_EQ_GAIN      = 33,
    LEVIA_TABLE_GAIN_DB      = 34, /* EQ mid gain, distort output */
    LEVIA_TABLE_EQ_XOVER_LO  = 35, /* index raw - 16 */
    LEVIA_TABLE_EQ_XOVER_HI  = 36, /* index raw - 32 */
    LEVIA_TABLE_COMP_RATIO   = 37, /* index raw - 51 */
    LEVIA_TABLE_COMP_THRESH  = 38,
    LEVIA_TABLE_PRE_DELAY    = 39, /* reverb pre-delay, 0.5 - 250 ms */
    LEVIA_TABLE_REVERB_TIME  = 40  /* 120 ms - 90 s, Freeze */
    /* The unsynced vibrato rate is not t44: see levia_vibrato_rate_hz(). */
};

/* 0-1024 -> 0.0-128.0 (levels, cutoff, sustain, feedback amounts...) */
static inline double levia_level(int16_t raw) { return raw / 8.0; }

/* 512-centred -> -64.0..+64.0 (amounts, velocity, PolyAT, pan) */
static inline double levia_bipolar64(int16_t raw) { return (raw - 512) / 8.0; }

/* 512-centred -> -128.0..+128.0 (osc ENV level, mod-matrix and macro depth) */
static inline double levia_bipolar128(int16_t raw) { return (raw - 512) / 4.0; }

/* Oscillator keytrack, percent (200 = 0%) */
static inline int levia_osc_keytrack_pct(int16_t raw) { return raw - 200; }

/* Filter keytrack, percent (512 = 0%, 768 = 100%) */
static inline double levia_filter_keytrack_pct(int16_t raw) { return (raw - 512) * 200.0 / 512.0; }

/* Oscillator feedback, percent (512 = 0%; below 512 is negative) */
static inline double levia_feedback_pct(int16_t raw) { return (raw - 512) / 512.0 * 100.0; }

/* Keyscale depth, percent (0-1024) */
static inline double levia_keyscale_pct(int16_t raw) { return raw / 10.24; }

/* Keyscale, velocity and glide curves: 64 = Linear */
static inline int levia_curve(int16_t raw) { return raw - 64; }

/* Tempo in BPM (300-2400) */
static inline double levia_tempo(int16_t raw) { return raw / 10.0; }

/* Dry/Wet percent (0-1024) */
static inline double levia_dry_wet_pct(int16_t raw) { return raw / 10.24; }

/* Carrier detune in cents (64 = 0) */
static inline int levia_carrier_detune(int16_t raw) { return raw - 64; }

/*
 * Oscillator ratio as shown (pitch mode Ratio). The word is a knob position
 * in 1/16ths, rounded DOWN to the allowed steps: 0.25, then every 0.5 up to 64.
 * Ratio fine is levia_osc.ratio_fine / 100.0.
 */
static inline double levia_ratio(int16_t raw)
{
    double r = raw / 16.0;
    if (r < 0.5) return 0.25;
    r = (double)(int)(r * 2.0) / 2.0;
    return r > 64.0 ? 64.0 : r;
}

/* Synced LFO rate (lfo.sync_rate) -> index into table t18 (64, 32 ... 1/64 T),
   or -1 for Slow 0-12. Fast reads t18 directly; Slow is the same list 13 places on
   (13 = 64 ... 26 = 1/4). Slow 0-12: levia_lfo_sync_slow_bars(). */
static inline int levia_lfo_sync_index(int16_t raw, int fast)
{
    int i = fast ? raw : raw - 13;
    return (i >= 0 && i <= 26) ? i : -1;
}

/* Slow synced LFO rate 0-12 -> bars: 0 = 272, 1 = 256 ... 12 = 80. */
static inline int levia_lfo_sync_slow_bars(int16_t raw) { return 272 - 16 * raw; }

/* Synced LFO delay / fade-in (lfo.sync_delay, lfo.sync_fade_in) -> index into table t10.
   Slow starts 13 places on (1 = 1/4). 0 = 0. */
static inline int levia_lfo_sync_time_index(int16_t raw, int fast)
{
    return raw == 0 ? 0 : (fast ? raw : raw + 13);
}

/* LFO rate in Slow mode (levia_lfo.speed_mode == 0), Hz: three straight stretches,
   exact at all 21 points read. */
static inline double levia_lfo_rate_slow_hz(int16_t raw)
{
    if (raw <= 300) return raw / 100.0;
    if (raw <= 648) return 3.0 + (raw - 300) * 0.02;
    return 9.96 + (raw - 648) * 0.04;
}

/* Voice vibrato rate, unsynced (0x5E), Hz: five straight stretches, exact at 13 points read. */
static inline double levia_vibrato_rate_hz(int16_t raw)
{
    if (raw <= 20) return 0.10 + 0.01 * raw;
    if (raw <= 55) return 0.30 + 0.02 * (raw - 20);
    if (raw <= 75) return 1.00 + 0.05 * (raw - 55);
    if (raw <= 99) return 2.00 + 0.1 * (raw - 75);
    return 4.40 + 0.2 * (raw - 99);
}

/* LFO rate in Fast mode, Hz: four straight stretches, exact at every point read. */
static inline double levia_lfo_rate_fast_hz(int16_t raw)
{
    if (raw <= 150) return 5.0 + 0.02 * raw;
    if (raw <= 250) return 8.0 + 0.05 * (raw - 150);
    if (raw <= 428) return 13.0 + 0.1 * (raw - 250);
    return 30.8 + 0.2 * (raw - 428);
}

/* Little-endian reads for the unaligned u32s of the bank header (0x15, 0x19) and any
   field read straight from a byte buffer. */
static inline uint32_t levia_read_u32le(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}
static inline int16_t levia_read_i16le(const uint8_t *p) { return (int16_t)(p[0] | p[1] << 8); }

/* Algorithm morph position (0x432): 0-1024 -> 1.00-8.00 */
static inline double levia_morph_position(int16_t raw) { return 1.0 + raw / 1024.0 * 7.0; }

/* Delay synced division (0x51A, 0-20): index into display table t10 */
static inline int levia_delay_sync_index(int16_t raw) { return raw + 1; }

/* Arp Entropy Shuffle (0x9DE): 0 Off; 1-80 = V1.01-V4.20 (20 per version);
   81-100 = V5.01-V8.05 (5 per version). Returns 0 for Off, else sets *version and *variant. */
static inline int levia_entropy(int16_t raw, int *version, int *variant)
{
    if (raw <= 0) return 0;
    if (raw <= 80) { *version = 1 + (raw - 1) / 20; *variant = 1 + (raw - 1) % 20; return 1; }
    *version = 5 + (raw - 81) / 5; *variant = 1 + (raw - 81) % 5; return 1;
}

/* Multi part level (Multi header 0x4C / 0x4E), dB: -36.0 ... +12.0, 360 = 0 dB (inferred) */
static inline double levia_multi_level_db(int16_t raw) { return (raw - 360) / 10.0; }

/* Envelope times in Slow mode (Speed Mode = Slow), seconds, from step = raw >> 3.
   Straight stretches with round step sizes, exact at every point read (VALUES.md). */
static inline double levia_slow_time_s(int step, const int *brk, const double *at, const double *per, int n)
{
    int i = n - 1;
    while (i > 0 && step < brk[i]) i--;
    return at[i] + per[i] * (step - brk[i]);
}
static inline double levia_slow_attack_s(int16_t raw) /* Attack and Hold */
{
    static const int    brk[] = { 0, 20, 35, 45, 55, 70, 106, 113 };
    static const double at[]  = { 0, 2, 5, 10, 20, 50, 230, 300 };
    static const double per[] = { 0.1, 0.2, 0.5, 1, 2, 5, 10, 20 };
    return levia_slow_time_s(raw >> 3, brk, at, per, 8);
}
static inline double levia_slow_decay_s(int16_t raw) /* Decay and Release */
{
    static const int    brk[] = { 0, 20, 35, 45, 55, 70, 76, 98 };
    static const double at[]  = { 0, 2, 5, 10, 20, 50, 80, 300 };
    static const double per[] = { 0.1, 0.2, 0.5, 1, 2, 5, 10, 20 };
    return levia_slow_time_s(raw >> 3, brk, at, per, 8);
}
/* Slow Delay (0-127, not stepped): 2 x display table t13 up to raw 90. Above that, straight
   steps: 0.512 s to 99, 1 s to 106, 2 s to 126, then 60 s. Returns -1 for raw <= 90 (use 2 x t13). */
static inline double levia_slow_delay_high_s(int16_t raw)
{
    if (raw <= 90) return -1;
    if (raw <= 99) return 5.12 + 0.512 * (raw - 90);
    if (raw <= 106) return 10.0 + (raw - 100);
    if (raw <= 126) return 18.0 + 2.0 * (raw - 107);
    return 60.0;
}

/*
 * Measured from recordings (VALUES.md, "Oscillator behaviour"): phase-mod depth in radians
 * of a modulator at ENV/Initial level `level` (0-128, the two add) and frequency `hz`.
 * Vintage Digital off. About 7 % accurate. Carrier loudness, by contrast, is linear in level.
 */
static inline double levia_pm_index(double level, double hz)
{
    double l = level / 128.0;
    return 7.33 * l * l / sqrt(1.0 + (hz / 625.0) * (hz / 625.0));
}

/* The same with Vintage Digital on (measured with Bit Depth 12): no frequency roll-off. */
static inline double levia_pm_index_vintage(double level)
{
    double l = level / 128.0;
    return 23.7 * l * l;
}

/* Osc Velocity +64: level change in dB at velocity 20/40/60/80/100 (0 at 127).
 * +32 gives about a quarter of these. */
static const int    levia_velocity_points[]   = { 20, 40, 60, 80, 100, 127 };
static const double levia_velocity_db_max[]   = { -15.8, -10.0, -5.9, -3.9, -1.9, 0.0 };

/* Custom algorithm grid: does oscillator `mod` (1-8) modulate `car` (1-8)?
 * Only meaningful when algorithm_mode == LEVIA_ALGOMODE_CUSTOM. */
#define LEVIA_GRID_LINK(patch, mod, car) ((patch)->custom_grid[8 - (mod)][(car) - 1] != 0)

#endif /* LEVIASYNTH_VALUES_H */
