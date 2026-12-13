/*
 * leviasynth_patch.h: ASM Leviasynth file layouts: single banks (.Leviasynth),
 * Multi banks (.Leviasynthmulti) and the patch body they share.
 *
 * Documentation in C form. It mirrors FORMAT.md and is checked against it with
 * static asserts on every block offset. WORK IN PROGRESS: fields commented
 * "inferred" or "unknown" may change. See the README for confidence levels.
 *
 * - All multi-byte values are little-endian. Patch fields are signed 16-bit
 *   words. On a big-endian host, swap each field after reading.
 * - Structs are packed (no padding) and map the bytes 1:1.
 * - Value scalings live in leviasynth_values.h, lists in leviasynth_enums.h.
 * - "spec" marks a name taken from ASM's Leviasynth SysEx Specification
 *   (revision 1.2), used for words that are constant in every patch seen.
 * - Comments give the stored value, or "0-128", "+-64", "+-128" for displayed ranges:
 *   0-128 is stored 0-1024 (/8); +-64 and +-128 are stored 0-1024 with 512 = 0 (/8, /4).
 *
 * Part of https://github.com/chrislongo/asm-leviasynth-reference.
 * Licence: MIT (include/LICENSE). The Markdown documentation is CC BY 4.0.
 * SPDX-License-Identifier: MIT
 */
#ifndef LEVIASYNTH_PATCH_H
#define LEVIASYNTH_PATCH_H

#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
#define LEVIA_STATIC_ASSERT(c, m) static_assert(c, m)
#else
#define LEVIA_STATIC_ASSERT(c, m) _Static_assert(c, m)
#endif

#pragma pack(push, 1)

/* ------------------------------------------------------------------------ */
/* 1. Bank container                                                         */
/* ------------------------------------------------------------------------ */

#define LEVIA_BANK_MAGIC "LEVIASINGLEBANK" /* 15 chars + NUL = 16 bytes */

typedef struct {
    char     magic[16];      /* 0x00 "LEVIASINGLEBANK\0" */
    uint8_t  reserved[4];    /* 0x10 0 */
    uint8_t  factory_flag;   /* 0x14 1 in ASM factory packs, 0 in user banks */
    uint32_t patch_count;    /* 0x15 n */
    uint32_t data_offset;    /* 0x19 = 0x1D + 12 * n */
    /* 0x1D: levia_bank_entry entries[n], then patch data */
} levia_bank_header;
/* patch_count and data_offset sit at odd offsets (0x15, 0x19). On strict-alignment targets
   don't take pointers to them; read them with levia_read_u32le() instead. */

typedef struct {
    uint32_t slot;           /* position in this file (single exports: 0); the patch keeps its own location */
    uint32_t offset;         /* from data_offset */
    uint32_t size;           /* >= LEVIA_PATCH_BODY_SIZE; anything past it is the extension chunk */
} levia_bank_entry;

LEVIA_STATIC_ASSERT(sizeof(levia_bank_header) == 0x1D, "bank header size");
LEVIA_STATIC_ASSERT(sizeof(levia_bank_entry) == 12, "bank entry size");

/* ------------------------------------------------------------------------ */
/* 3. Oscillator: 8 x 112 bytes at 0x0AE                                     */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t mode;             /* w0  LEVIA_OSCMODE_* (Osc 1: only used in Custom algorithm mode) */
    int16_t wave;             /* w1  0-322, leviasynth_enums.h LEVIA_WAVE_* */
    int16_t invert;           /* w2  0/1 */
    int16_t ratio;            /* w3  knob position in 1/16ths, see levia_ratio() */
    int16_t semitone;         /* w4  -36..+36 */
    int16_t freq_hz;          /* w5  whole Hz 0-10000 (pitch mode Frequency) */
    int16_t freq_hundredths;  /* w6  0-99 */
    int16_t feedback;         /* w7  512 = 0%, see levia_feedback_pct() */
    int16_t env_level;        /* w8  +-128, 512 = 0 */
    int16_t init_level;       /* w9  0-1024 = 0.0-128.0, adds to env_level */
    int16_t polyat;           /* w10  +-64, 512 = 0 */
    int16_t pitch_mode;       /* w11 LEVIA_PITCH_* */
    int16_t direct_out;       /* w12 0/1 */
    int16_t phase;            /* w13 0-360 degrees */
    int16_t ratio_fine;       /* w14 x100, -5000..10000: percent of the ratio (2.00:50.00 = 3x) */
    int16_t cents;            /* w15 -50..+50 */
    int16_t keytrack;         /* w16 200 = 0% (300 = 100%) */
    int16_t solo;             /* w17 0/1 */
    int16_t mute;             /* w18 0/1 */
    int16_t attack;           /* w19 display table t9 (Fast) */
    int16_t decay;            /* w20 table t11 */
    int16_t sustain;          /* w21 0-1024 = 0.0-128.0 */
    int16_t release;          /* w22 table t11 */
    int16_t delay;            /* w23 0-127, table t13 (Fast); Slow: 2 x t13 up to 90 */
    int16_t hold;             /* w24 table t9 (Fast) */
    int16_t speed_mode;       /* w25 0 Fast, 1 Slow (Slow: levia_slow_attack_s/_decay_s) */
    int16_t bpm_sync;         /* w26 0/1 */
    int16_t sync_attack;      /* w27 synced divisions, table t10 (used when bpm_sync = 1) */
    int16_t sync_decay;       /* w28 */
    int16_t sync_release;     /* w29 */
    int16_t sync_delay;       /* w30 */
    int16_t sync_hold;        /* w31 */
    int16_t velocity;         /* w32 +-64, 512 = 0 (the spec calls it EnvLevel) */
    int16_t attack_curve;     /* w33 0-128, table t8 (96 = Log 32) */
    int16_t decay_curve;      /* w34 0-128, table t12 (96 = Exp 32) */
    int16_t quantize;         /* w35 0-8 */
    int16_t release_curve;    /* w36 0-128, table t12 */
    int16_t legato;           /* w37 0/1 */
    int16_t reset;            /* w38 0/1 */
    int16_t freerun;          /* w39 0/1 */
    int16_t loop;             /* w40 0 Off, n = n+1 loops, 50 Inf */
    int16_t env_source;       /* w41 LEVIA_ENVSRC_* */
    int16_t pan;              /* w42 +-64, 512 = 0 (needs Osc Stereo) */
    int16_t velocity_curve;   /* w43 64 = Linear */
    int16_t velocity_to_env;  /* w44 +-64, 512 = 0 */
    int16_t stage_loop;       /* w45 LEVIA_STAGELOOP_*, INIT 3 */
    int16_t trigger[4];       /* w46-w49 LEVIA_TRIG_* */
    int16_t tap_trigger;      /* w50 spec TapTrigger; 0 in every patch seen */
    int16_t keyscale_break;   /* w51 MIDI note, 60 = C4 */
    int16_t keyscale_lower;   /* w52 0-1024 = 0-100%; 1024 (INIT) = no scaling, 0 = most */
    int16_t keyscale_lcurve;  /* w53 64 = Linear */
    int16_t keyscale_ucurve;  /* w54 64 = Linear */
    int16_t keyscale_upper;   /* w55 as keyscale_lower */
} levia_osc;

LEVIA_STATIC_ASSERT(sizeof(levia_osc) == 112, "osc block size");

/* ------------------------------------------------------------------------ */
/* 7. Envelope: 5 x 58 bytes at 0x56E                                        */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t attack;           /* w0  table t9 (unchanged when BPM sync is on) */
    int16_t decay;            /* w1  table t11 */
    int16_t sustain;          /* w2  0-1024 = 0.0-128.0 */
    int16_t release;          /* w3  table t11 */
    int16_t bpm_sync;         /* w4  0/1 */
    int16_t delay;            /* w5  0-127, table t13 (Fast); Slow: 2 x t13 up to 90 */
    int16_t hold;             /* w6  table t9 (Fast) */
    int16_t speed_mode;       /* w7  0 Fast, 1 Slow */
    int16_t level;            /* w8  0-1024 = 0.0-128.0 */
    int16_t sync_attack;      /* w9  synced attack, table t10 (used when bpm_sync = 1) */
    int16_t sync_decay;       /* w10 synced segments, table t10 */
    int16_t sync_release;     /* w11 */
    int16_t sync_delay;       /* w12 */
    int16_t sync_hold;        /* w13 */
    int16_t attack_curve;     /* w14 table t8 */
    int16_t decay_curve;      /* w15 table t12 */
    int16_t quantize;         /* w16 0-8 */
    int16_t release_curve;    /* w17 table t12 */
    int16_t legato;           /* w18 0/1 */
    int16_t reset;            /* w19 0/1 */
    int16_t freerun;          /* w20 0/1 */
    int16_t loop;             /* w21 0 Off, n = n+1 loops, 50 Inf */
    int16_t velocity_curve;   /* w22 64 = Linear */
    int16_t velocity_to_env;  /* w23 +-64 */
    int16_t stage_loop;       /* w24 LEVIA_STAGELOOP_* */
    int16_t trigger[4];       /* w25-w28 LEVIA_TRIG_* */
} levia_env;

LEVIA_STATIC_ASSERT(sizeof(levia_env) == 58, "envelope block size");

/* ------------------------------------------------------------------------ */
/* 8. LFO: 5 x 164 bytes at 0x690                                            */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t wave;             /* w0  LEVIA_LFOWAVE_* */
    int16_t rate;             /* w1  Slow: levia_lfo_rate_slow_hz(), Fast: levia_lfo_rate_fast_hz() */
    int16_t bpm_sync;         /* w2  0/1 */
    int16_t trig_sync;        /* w3  0 Poly, 1 Single, 2 Off */
    int16_t speed_mode;       /* w4  0 Slow, 1 Fast */
    int16_t delay;            /* w5  0-127, table t13 */
    int16_t fade_in;          /* w6  0-127, 100 ms per step */
    int16_t quantize;         /* w7  0-8 */
    int16_t phase;            /* w8  0-360 degrees */
    int16_t phase_stagger;    /* w9  0-360 degrees */
    int16_t level;            /* w10 0-1024 = 0.0-128.0 */
    int16_t sync_rate;        /* w11 synced rate, levia_lfo_sync_index() (INIT 20 = 1/1) */
    int16_t sync_delay;       /* w12 synced delay, levia_lfo_sync_time_index() */
    int16_t sync_fade_in;     /* w13 synced fade-in, levia_lfo_sync_time_index() */
    int16_t steps;            /* w14 2-64 */
    int16_t smooth;           /* w15 0-127 */
    int16_t one_shot;         /* w16 0 Off, 1 On, 2 Step */
    int16_t semi_lock;        /* w17 0/1 */
    int16_t step_value[64];   /* w18-w81 +-64, 512 = 0 */
} levia_lfo;

LEVIA_STATIC_ASSERT(sizeof(levia_lfo) == 164, "LFO block size");

/* ------------------------------------------------------------------------ */
/* 6. Effects                                                                */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t type;             /* LEVIA_FX_* */
    int16_t preset;           /* knob 2, 0-based */
    int16_t param[5];         /* knobs 3-7, meaning depends on type (VALUES.md) */
    int16_t sidechain;        /* +14 Compressor Sidechain: 0 Off, 1 BPM Duck, 2 Tap, 3 Mod In 1, 4 Mod In 2 */
    int16_t dry_wet;          /* 0-1024 = 0-100% */
} levia_fx;

LEVIA_STATIC_ASSERT(sizeof(levia_fx) == 18, "FX block size");

typedef struct {
    int16_t type;             /* LEVIA_DELAY_* */
    int16_t bpm_sync;         /* 0/1 */
    int16_t time;             /* table t5 (unsynced) */
    int16_t feedback;         /* 0-128 */
    int16_t feedback_tone;    /* 0-128 */
    int16_t wet_tone;         /* +-64 */
    int16_t division;         /* 0-20, synced */
    int16_t dry_wet;          /* 0-1024 = 0-100% */
} levia_delay;

typedef struct {
    int16_t type;             /* LEVIA_REVERB_* */
    int16_t time;             /* table t40 */
    int16_t tone;             /* +-64 */
    int16_t hi_damp;          /* 0-128 */
    int16_t lo_damp;          /* 0-128 */
    int16_t pre_delay;        /* table t39 */
    int16_t dry_wet;          /* 0-1024 = 0-100% */
} levia_reverb;

/* ------------------------------------------------------------------------ */
/* 2-11. The patch body: 5120 bytes                                          */
/* ------------------------------------------------------------------------ */

#define LEVIA_PATCH_BODY_SIZE 5120

typedef struct {
    /* 2. Header */
    uint16_t sys_version;      /* 0x000 0x0078 on 1.2.x saves; varies on old factory patches */
    uint16_t location;         /* 0x002 bank * 128 + slot */
    char     name[20];         /* 0x004 NUL-padded; no NUL when all 20 used */
    char     author[20];       /* 0x018 */
    char     category[20];     /* 0x02C text, e.g. "Pad" */
    uint8_t  favourite;        /* 0x040 1 = favourite (spec); 0 in every patch seen */
    uint8_t  colour;           /* 0x041 1-32 (INIT 16) */
    char     patch_type[2];    /* 0x042 "FM" */
    int16_t  patch_tempo;      /* 0x044 spec Tempo, not the arp tempo; 0 in every patch seen */

    /* Voice pages */
    int16_t  polyphony;        /* 0x046 LEVIA_POLY_* */
    int16_t  voice_limit;      /* 0x048 1-16 (Poly modes) */
    int16_t  density;          /* 0x04A 1-16 (Unison modes) */
    int16_t  unison_detune;    /* 0x04C 0-127 */
    int16_t  panner;           /* 0x04E LEVIA_PANNER_* */
    int16_t  panner_width;     /* 0x050 0-127 */
    int16_t  pitch_bend;       /* 0x052 0-24 */
    int16_t  vintage_digital;  /* 0x054 0/1 */
    int16_t  osc_stereo;       /* 0x056 0/1 */
    int16_t  osc_pan;          /* 0x058 0 Carrier Only, 1 Mod Only, 2 Both */
    int16_t  carrier_detune;   /* 0x05A cents + 64 */
    int16_t  vibrato_amount;   /* 0x05C x10 (0-120 = 0.0-12.0) */
    int16_t  vibrato_rate;     /* 0x05E unsynced, 0-127: levia_vibrato_rate_hz() */
    int16_t  vibrato_rate_sync;/* 0x060 0 1/4, 1 1/8, 2 1/16 ... 15 1/32 D (ENUMS.md) */
    int16_t  vibrato_bpm;      /* 0x062 0/1 */
    int16_t  vibrato_wave;     /* 0x064 0 Sine, 1 Triangle, 2 Square, 3 S&H, 4 Noise */
    int16_t  glide;            /* 0x066 0 Off, 1 Glide(Time), 2 Glide(Distance), 3 Gliss(Time), 4 Gliss(Distance) */
    int16_t  glide_time;       /* 0x068 0-127 */
    int16_t  glide_curve;      /* 0x06A 64 = Linear */
    int16_t  glide_legato;     /* 0x06C 0/1 */
    int16_t  bit_depth;        /* 0x06E 0 Off, 1 16, 2 12, 3 10, 4 9, 5 8 ... 9 4 (10, 11 also show 4) */
    int16_t  snap;             /* 0x070 0/1, on by default */
    int16_t  analog_feel;      /* 0x072 0-127 */
    int16_t  panner_mode;      /* 0x074 0 Sequential, 1 Reset */
    int16_t  random_phase;     /* 0x076 0/1 */
    int16_t  key_lock;         /* 0x078 1-12 = C..B */
    int16_t  scale;            /* 0x07A 0 Custom, 1 Chromatic, 2-38 preset scales, 39-70 microtuning slots */
    int16_t  sustain_pedal;    /* 0x07C 0 Sustain, 1 Sostenuto, 2 Mod Only */
    int16_t  scale_key;        /* 0x07E spec ScaleKey; 0 in every patch seen */
    int16_t  scale_note[7];    /* 0x080 spec ScaleEditNote2-8; 0 in every patch seen */
    int16_t  voice_mod[16];    /* 0x08E per-voice offsets, 128 = 0 */

    /* 3. Oscillators */
    levia_osc osc[8];          /* 0x0AE */

    /* 4. Algorithm */
    int16_t  algorithm_mode;   /* 0x42E 0 Single, 1 Morph, 2 Custom */
    int16_t  algorithm;        /* 0x430 1-144 */
    int16_t  morph_position;   /* 0x432 0-1024 = 1.00-8.00 */
    int16_t  morph_list[8];    /* 0x434 0 Off, 1 Silence, n = algorithm n-1 */
    int16_t  custom_grid[8][8];/* 0x444 [row][col] = 1: osc (8-row) modulates osc (col+1); used when algorithm_mode == 2 */

    /* 5. Filters and VCA */
    int16_t  df_type;          /* 0x4C4 LEVIA_DFILTER_* */
    int16_t  df_morph;         /* 0x4C6 0-128 (SEM and Vowel types) */
    int16_t  df_cutoff;        /* 0x4C8 0-128 */
    int16_t  df_reso;          /* 0x4CA 0-128 */
    int16_t  df_env1_amt;      /* 0x4CC +-64 */
    int16_t  df_vel_to_env;    /* 0x4CE +-64 */
    int16_t  df_lfo1_amt;      /* 0x4D0 +-64 */
    int16_t  df_keytrack;      /* 0x4D2 512 = 0%, 768 = 100% */
    int16_t  df_drive;         /* 0x4D4 0-128 */
    int16_t  df_drive_post;    /* 0x4D6 0 Pre, 1 Post */
    int16_t  df_vowel_order;   /* 0x4D8 0-7 */
    int16_t  df_polyat;        /* 0x4DA +-64 */
    int16_t  df_level;         /* 0x4DC 0-128 (64 = unity) */
    int16_t  af_pre_drive;     /* 0x4DE 0-128 */
    int16_t  af_cutoff;        /* 0x4E0 0-128 */
    int16_t  af_reso;          /* 0x4E2 0-128 */
    int16_t  af_env2_amt;      /* 0x4E4 +-64 */
    int16_t  af_vel_to_env;    /* 0x4E6 +-64 */
    int16_t  af_lfo2_amt;      /* 0x4E8 +-64 */
    int16_t  af_keytrack;      /* 0x4EA 512 = 0%, 768 = 100% */
    int16_t  af_polyat;        /* 0x4EC +-64 */
    int16_t  vca_oscs_level;   /* 0x4EE 0-128 */
    int16_t  vca_vel_to_env;   /* 0x4F0 +-64 */
    int16_t  vca_polyat;       /* 0x4F2 +-64 */
    int16_t  vca_lfo3_amt;     /* 0x4F4 +-64 */
    int16_t  vca_level;        /* 0x4F6 0-128 */
    int16_t  vca_init_level;   /* 0x4F8 0-128 */
    int16_t  patch_level;      /* 0x4FA 0-128 */

    /* 6. Effects */
    levia_fx     pre_fx;       /* 0x4FC */
    levia_delay  delay;        /* 0x50E */
    levia_reverb reverb;       /* 0x51E */
    levia_fx     post_fx;      /* 0x52C */
    /* Macro name presets (checked) and ribbon (inferred from the Hydrasynth layout and the corpus) */
    int16_t  macro_name_preset[8]; /* 0x53E 0 = Custom Name, n = preset list entry n (7 = Air) */
    int16_t  ribbon_mode;      /* 0x54E LEVIA_RIBBON_* (keyboard model) */
    int16_t  theremin_keyspan; /* 0x550 INIT 1 */
    int16_t  theremin_octave;  /* 0x552 INIT 4 (likely +4 offset) */
    int16_t  ribbon_mod_hold;  /* 0x554 0/1 */
    int16_t  theremin_quantize;/* 0x556 */
    int16_t  theremin_glide;   /* 0x558 */
    int16_t  theremin_wheel_volume; /* 0x55A INIT 1 */
    int16_t  ribbon_scale_key; /* 0x55C 1-12 = C..B */
    int16_t  ribbon_scale;     /* 0x55E as scale, INIT 1 = Chromatic */
    int16_t  ribbon_scale_note[7]; /* 0x560 notes 2-8, 0 = Off */

    /* 7-8. Envelopes and LFOs */
    levia_env env[5];          /* 0x56E ENV 1 -> D.Filter, 2 -> A.Filter, 3 -> VCA */
    levia_lfo lfo[5];          /* 0x690 LFO 1 -> D.Filter, 2 -> A.Filter, 3 -> VCA */

    /* 9. Arpeggiator and tempo */
    int16_t  tempo;            /* 0x9C4 x10 (300-2400) */
    int16_t  arp_division;     /* 0x9C6 LEVIA_ARPDIV_* */
    int16_t  arp_swing;        /* 0x9C8 50-75 % */
    int16_t  arp_gate;         /* 0x9CA 5-150 % */
    int16_t  arp_octave_mode;  /* 0x9CC 0 Up, 1 Dn, 2 UpDn, 3 Alt, 4 Alt2, 5 Random */
    int16_t  arp_octaves;      /* 0x9CE 1-6 */
    int16_t  arp_mode;         /* 0x9D0 LEVIA_ARPMODE_* */
    int16_t  arp_length;       /* 0x9D2 0 Default, 1-32 */
    int16_t  arp_tap_rhythm;   /* 0x9D4 0/1 */
    int16_t  arp_phrase;       /* 0x9D6 1-128: factory phrases, then user phrases (128 = U64) */
    int16_t  arp_ratchet;      /* 0x9D8 0-127, shown as stored */
    int16_t  arp_chance;       /* 0x9DA 0-100 % */
    int16_t  arp_step_offset;  /* 0x9DC -64..+64 */
    int16_t  arp_entropy;      /* 0x9DE 0 Off, 1-80 V1.01-V4.20 (20 each), 81-100 V5.01-V8.05 (5 each) */
    int16_t  arp_on;           /* 0x9E0 0/1 */
    int16_t  arp_latch;        /* 0x9E2 0/1 */
    int16_t  arp_clock_lock;   /* 0x9E4 0/1, INIT 1 */
    int16_t  reserved9e6;      /* 0x9E6 always 0; copy as read */
    int16_t  pad_play_mode;    /* 0x9E8 LEVIA_PADMODE_* */
    int16_t  pad_key;          /* 0x9EA 0 = C .. 11 = B */
    int16_t  pad_scale;        /* 0x9EC scale code - 2 (no Custom, Chromatic); INIT 15 = Dorian */
    int16_t  pad_offset;       /* 0x9EE shown as stored, INIT 0 */
    int16_t  chord_random_vel; /* 0x9F0 0-127 */
    int16_t  chord_flam_ms;    /* 0x9F2 0-200 */
    int16_t  chord_button;     /* 0x9F4 0/1, Chord button lit when saved */
    int16_t  chord_count;      /* 0x9F6 notes in the chord, 0 = none */
    int16_t  chord_notes[16];  /* 0x9F8 semitones from the root, root first */

    /* 10. Mod matrix: route i is index i-1 */
    int16_t  mod_depth[32];    /* 0xA18 +-128, 512 = 0 */
    int16_t  mod_source[32];   /* 0xA58 LEVIA_SRC_* */
    int16_t  mod_dest[32];     /* 0xA98 LEVIA_DST_* */

    /* 11. Macros: assignment j of macro m is index 8*m + j */
    int16_t  macro_depth[64];  /* 0xAD8 +-128 */
    int16_t  macro_dest[64];   /* 0xB58 LEVIA_DST_* */
    int16_t  macro_button[64]; /* 0xBD8 +-128, 512 = 0 */
    int16_t  macro_knob[8];    /* 0xC58 0-1024 = 0.0-128.0 */
    int16_t  macro_button_on[8];/* 0xC68 0/1, button lit when saved */
    char     macro_name[8][10];/* 0xC78 NUL-terminated */
    int16_t  octave_shift;     /* 0xCC8 -3..+3 */
    int16_t  bias_env_level;   /* 0xCCA spec BiasEnvLevel; 512 in every patch seen */
    int16_t  bias_attack;      /* 0xCCC 512 */
    int16_t  bias_decay;       /* 0xCCE 512 */
    int16_t  bias_release;     /* 0xCD0 512 */
    uint8_t  reserved[LEVIA_PATCH_BODY_SIZE - 0xCD2]; /* 0xCD2 always zero */
} levia_patch;

/* 12. Extension chunk: from byte 5120 to the end of the patch (FORMAT.md §12) */
typedef struct {
    uint32_t length;          /* = patch size - 5120 */
    uint16_t header_size;     /* 12 */
    uint16_t version;         /* copy of levia_patch.sys_version */
    char     magic[4];        /* "ASM\0" */
    /* then records: u16 length, u16 type, payload */
} levia_ext_header;

/* Payload of the 0x00 record: SEQ Settings page 1 (per sequence), in knob order. Tempo is 0x9C4. */
typedef struct {
    uint16_t unknown0;        /* 20 */
    uint16_t time_signature;  /* 0-15 = 1/4..16/4, 16-31 = 1/8..16/8, 32-47 = 1/16..16/16; INIT 3 = 4/4 */
    uint16_t overdub;         /* 0/1, INIT 1 */
    uint16_t play_reset_lfo;  /* 0/1, INIT 1 */
    uint16_t lock_global;     /* machine-wide; copy as read */
    uint16_t chordscale_post; /* 0 Pre-SEQ, 1 Post-SEQ */
    uint16_t play_series;     /* 0 Parallel, 1 Series */
    uint16_t gate_first;      /* 0 MultiTrig First, 1 Gate First */
} levia_seq_settings;

enum {
    LEVIA_EXT_SETTINGS = 0x00,  /* SEQ Settings page 1: levia_seq_settings */
    LEVIA_EXT_TRACK    = 0x1A,  /* two of them: Track 1, then Track 2 */
    LEVIA_EXT_MACRO    = 0x1E   /* Macro track: 13 header words, then step blocks (§12.2) */
};

/* 12.1 Sequencer track: the payload of a 0x1A record. This header, then `length` step blocks. */
typedef struct {
    uint16_t rate;            /* +0  arp Division list: 10 = 1/16 (default), 9 = 1/8 */
    uint16_t length;          /* +2  steps; this many step blocks follow */
    uint16_t recorded;        /* +4  0 = never recorded: ignore any note in its step 1 */
    int16_t  transpose;       /* +6  semitones */
    uint16_t swing;           /* +8  % (default 50) */
    uint16_t mode;            /* +10 0 Forward, 1 Backward, 2 FW & BW, 3 FW2 & BW2, 4 ZigZag, 5 Random Once, 6 Random, 7 Random2 */
    uint16_t length2;         /* +12 same as length */
    int16_t  step_offset;     /* +14 */
    uint8_t  unknown16[3];    /* +16 always 0 */
    uint8_t  unknown19;       /* +19 1 by default, 2 or 3 on some factory tracks; no audible effect, copy as read */
    uint16_t unknown20;       /* +20 16 on nearly every track; no audible effect, copy as read */
} levia_seq_track;

/* Step block: this header, then `count` elements, each starting with its own u16 size.
   Elements under 42 bytes are levia_seq_note; 42 bytes and up are lanes (inferred):
   type byte at +15, bytes +4..+14 leftover memory, +16 a 48-bit slice mask in a
   24-byte field, +40 u8 (usually 48), +41 u8 n (the mask's bit count), then n u16 samples. */
typedef struct {
    uint16_t size;            /* +0  whole block, header included */
    uint16_t unknown2;        /* +2  always 18 */
    uint16_t gate;            /* +4  % (default 50) */
    uint16_t multitrig;       /* +6  (default 0) */
    int16_t  drift;           /* +8  (default 0) */
    uint16_t probability;     /* +10 % (default 100) */
    uint16_t deviation;       /* +12 E. Deviation % (default 0) */
    uint16_t mute;            /* +14 0 Play, 1 Mute */
    uint16_t count;           /* +16 number of elements */
} levia_seq_step;

typedef struct {
    uint16_t size;            /* +0  22 + curve_count, padded to even */
    uint16_t unknown2;        /* +2  16 */
    uint16_t note;            /* +4  MIDI note number */
    uint16_t unknown6;
    uint16_t velocity;        /* +8  1-127 */
    uint16_t release_velocity;/* +10 note-off velocity 0-127, 64 when step-recorded */
    uint8_t  flags[3];        /* +12 step-recorded: 1, 2, 2 */
    uint8_t  unknown15;       /* +15 1 on most steps of a held note */
    uint32_t curve_mask;      /* +16 which of 32 slices of the step hold a sample; bit count = curve_count */
    uint8_t  unknown20;       /* +20 13 on most steps of a held note */
    uint8_t  curve_count;     /* +21 n; n poly aftertouch values 0-127 follow at +22, padded to even */
} levia_seq_note;

/* Macro track (record 0x1E): this header, then `length` step blocks. */
typedef struct {
    uint16_t rate;            /* arp Division list, 10 = 1/16 */
    uint16_t unknown1;        /* 8 */
    uint16_t length;
    uint16_t recorded;        /* 1 once recorded */
    uint16_t sample_hold;     /* 0 Off, 1..32 = 32..1 */
    uint16_t bit_redux;       /* 0 Off, 1..5 = 24, 16, 8, 4, 2 */
    uint16_t mode;            /* as the note tracks */
    uint16_t length2;         /* length again */
    int16_t  step_offset;
    uint16_t swing;           /* % */
    uint16_t scale;           /* %, 100 default */
    uint8_t  midi_rx, midi_tx;/* 0 Default, else channel */
    uint16_t local;           /* 0 Off, 1 Global, 2 Upper, 3 Lower */
} levia_macro_track;

/* Macro track (record 0x1E) step block: u16 size, u16 unknown[3] (8, 8, 8), then 16 lanes.
   An empty lane is 6 bytes (06 00 06 00 E8 03); a lane with data starts with this header
   and is followed by `count` u8 samples 0-200 (100 = no change), padded to an even size. */
typedef struct {
    uint16_t size;            /* +0  16 + count, padded to even */
    uint16_t unknown2;        /* +2  6 */
    uint16_t unknown4;        /* +4  0xFFFF */
    uint8_t  mask[6];         /* +6  48-bit mask of the slices holding a sample; bit count = count */
    uint16_t unknown12;       /* +12 0 */
    uint8_t  slices;          /* +14 48 */
    uint8_t  count;           /* +15 */
} levia_macro_lane;

#pragma pack(pop)

/* 13. Multi bank (.Leviasynthmulti): levia_bank_header with magic
   "LEVIAMULTIBANK\0\0" and data_offset = 0x1D + 28 * n, then n of these: */
#define LEVIA_MULTIBANK_MAGIC "LEVIAMULTIBANK"
#pragma pack(push, 1)
typedef struct {
    uint32_t slot;
    uint32_t header_offset, header_size;   /* 256-byte levia_multi_header */
    uint32_t upper_offset, upper_size;     /* a patch, as in a single bank */
    uint32_t lower_offset, lower_size;
} levia_multi_entry;

typedef struct {
    uint16_t sys_version;      /* 0x00 */
    uint16_t location;         /* 0x02 Multi number 0-639 */
    char     name[20];         /* 0x04 */
    char     author[20];       /* 0x18 */
    char     category[20];     /* 0x2C */
    uint8_t  favourite;        /* 0x40 */
    uint8_t  colour;           /* 0x41 */
    char     patch_type[2];    /* 0x42 "FM"; the Multi settings start at 0x44 */
    int16_t  keysplit_mode;    /* 0x44 0 Dual, 1 KeySplit */
    int16_t  velocity_split;   /* 0x46 0/1 (Dual) */
    int16_t  lower_max_vel;    /* 0x48 */
    int16_t  upper_min_vel;    /* 0x4A */
    int16_t  lower_level;      /* 0x4C dB*10 + 360 */
    int16_t  upper_level;      /* 0x4E dB*10 + 360 */
    int16_t  lower_fade;       /* 0x50 as shown */
    int16_t  upper_fade;       /* 0x52 as shown */
    int16_t  split_note;       /* 0x54 MIDI note (60 = C4) */
    int16_t  crossfade;        /* 0x56 half the value shown */
    int16_t  lower_octave;     /* 0x58 +4 offset */
    int16_t  upper_octave;     /* 0x5A +4 offset */
    int16_t  balance;          /* 0x5C +-64, 512 = 0 */
    int16_t  arp_assign;       /* 0x5E 1 Upper, 2 Lower (0 shows Upper) */
    int16_t  sustain_pedal;    /* 0x60 LEVIA_MULTI_* */
    int16_t  ribbon;           /* 0x62 LEVIA_MULTI_* */
    int16_t  pitch_bend;       /* 0x64 LEVIA_MULTI_* */
    int16_t  mod_wheel;        /* 0x66 LEVIA_MULTI_* */
    int16_t  macro_part[8];    /* 0x68 Macros 1-8, LEVIA_MULTI_* */
    int16_t  lower_pan;        /* 0x78 +-64, 512 = 0 */
    int16_t  upper_pan;        /* 0x7A +-64, 512 = 0 */
    uint8_t  reserved[0x100 - 0x7C];
} levia_multi_header;

/* Multi part routing (sustain pedal, ribbon, pitch bend, mod wheel, macro parts) */
enum { LEVIA_MULTI_BOTH = 0, LEVIA_MULTI_UPPER = 1, LEVIA_MULTI_LOWER = 2 };
#pragma pack(pop)
LEVIA_STATIC_ASSERT(sizeof(levia_seq_settings) == 16, "seq settings size");
LEVIA_STATIC_ASSERT(sizeof(levia_seq_track) == 22, "seq track header size");
LEVIA_STATIC_ASSERT(sizeof(levia_seq_step) == 18, "seq step header size");
LEVIA_STATIC_ASSERT(sizeof(levia_seq_note) == 22, "seq note size");
LEVIA_STATIC_ASSERT(sizeof(levia_macro_lane) == 16, "macro lane size");
LEVIA_STATIC_ASSERT(sizeof(levia_macro_track) == 26, "macro track header size");
LEVIA_STATIC_ASSERT(sizeof(levia_multi_entry) == 28, "multi entry size");
LEVIA_STATIC_ASSERT(sizeof(levia_multi_header) == 256, "multi header size");
LEVIA_STATIC_ASSERT(offsetof(levia_multi_header, keysplit_mode) == 0x44, "multi mode offset");
LEVIA_STATIC_ASSERT(offsetof(levia_multi_header, arp_assign) == 0x5E, "multi arp assign offset");
LEVIA_STATIC_ASSERT(offsetof(levia_multi_header, macro_part) == 0x68, "multi macro offset");
LEVIA_STATIC_ASSERT(offsetof(levia_multi_header, lower_pan) == 0x78, "multi pan offset");

/* Every block offset in FORMAT.md, checked at compile time. */
#define LEVIA_CHECK(field, off) LEVIA_STATIC_ASSERT(offsetof(levia_patch, field) == (off), #field " offset")
LEVIA_CHECK(name, 0x004);
LEVIA_CHECK(colour, 0x041);
LEVIA_CHECK(polyphony, 0x046);
LEVIA_CHECK(sustain_pedal, 0x07C);
LEVIA_CHECK(voice_mod, 0x08E);
LEVIA_CHECK(osc, 0x0AE);
LEVIA_CHECK(algorithm_mode, 0x42E);
LEVIA_CHECK(algorithm, 0x430);
LEVIA_CHECK(custom_grid, 0x444);
LEVIA_CHECK(df_type, 0x4C4);
LEVIA_CHECK(patch_level, 0x4FA);
LEVIA_CHECK(pre_fx, 0x4FC);
LEVIA_CHECK(delay, 0x50E);
LEVIA_CHECK(reverb, 0x51E);
LEVIA_CHECK(post_fx, 0x52C);
LEVIA_CHECK(env, 0x56E);
LEVIA_CHECK(lfo, 0x690);
LEVIA_CHECK(tempo, 0x9C4);
LEVIA_CHECK(arp_tap_rhythm, 0x9D4);
LEVIA_CHECK(arp_entropy, 0x9DE);
LEVIA_CHECK(chord_count, 0x9F6);
LEVIA_CHECK(chord_notes, 0x9F8);
LEVIA_CHECK(octave_shift, 0xCC8);
LEVIA_CHECK(mod_depth, 0xA18);
LEVIA_CHECK(mod_source, 0xA58);
LEVIA_CHECK(mod_dest, 0xA98);
LEVIA_CHECK(macro_depth, 0xAD8);
LEVIA_CHECK(macro_dest, 0xB58);
LEVIA_CHECK(macro_button, 0xBD8);
LEVIA_CHECK(macro_knob, 0xC58);
LEVIA_CHECK(macro_name, 0xC78);
LEVIA_CHECK(vintage_digital, 0x054);
LEVIA_CHECK(af_pre_drive, 0x4DE);
LEVIA_CHECK(macro_name_preset, 0x53E);
LEVIA_CHECK(ribbon_mode, 0x54E);
LEVIA_CHECK(ribbon_scale_note, 0x560);
LEVIA_CHECK(arp_clock_lock, 0x9E4);
LEVIA_CHECK(reserved9e6, 0x9E6);
LEVIA_CHECK(pad_play_mode, 0x9E8);
LEVIA_CHECK(pad_offset, 0x9EE);
LEVIA_CHECK(chord_button, 0x9F4);
LEVIA_CHECK(macro_button_on, 0xC68);
LEVIA_CHECK(patch_tempo, 0x044);
LEVIA_CHECK(scale_key, 0x07E);
LEVIA_CHECK(bias_env_level, 0xCCA);
LEVIA_CHECK(reserved, 0xCD2);
LEVIA_STATIC_ASSERT(sizeof(levia_patch) == LEVIA_PATCH_BODY_SIZE, "patch body size");
#undef LEVIA_CHECK

#endif /* LEVIASYNTH_PATCH_H */
