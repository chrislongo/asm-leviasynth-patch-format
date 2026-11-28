/*
 * leviasynth_patch.h: ASM Leviasynth `.Leviasynth` single-bank file layout.
 *
 * Documentation in C form. It mirrors FORMAT.md and is checked against it with
 * static asserts on every block offset. WORK IN PROGRESS: fields commented
 * "inferred" or "unknown" may change. See the README for confidence levels.
 *
 * - All multi-byte values are little-endian. Patch fields are signed 16-bit
 *   words. On a big-endian host, swap each field after reading.
 * - Structs are packed (no padding) and map the bytes 1:1.
 * - Value scalings live in leviasynth_values.h, lists in leviasynth_enums.h.
 *
 * Not affiliated with or endorsed by Ashun Sound Machines (ASM).
 * Part of https://github.com/chrislongo/asm-leviasynth-patch-format (CC BY 4.0).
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

typedef struct {
    uint32_t slot;           /* storage slot */
    uint32_t offset;         /* from data_offset */
    uint32_t size;           /* >= LEVIA_PATCH_BODY_SIZE; anything past it is the extension chunk */
} levia_bank_entry;

LEVIA_STATIC_ASSERT(sizeof(levia_bank_header) == 0x1D, "bank header size");
LEVIA_STATIC_ASSERT(sizeof(levia_bank_entry) == 12, "bank entry size");

/* ------------------------------------------------------------------------ */
/* 3. Oscillator: 8 x 112 bytes at 0x0B0                                     */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t wave;             /* w0  0-322, leviasynth_enums.h LEVIA_WAVE_* */
    int16_t invert;           /* w1  0/1 */
    int16_t ratio;            /* w2  knob position in 1/16ths, see levia_ratio() */
    int16_t semitone;         /* w3  -36..+36 */
    int16_t freq_hz;          /* w4  whole Hz 0-10000 (pitch mode Frequency) */
    int16_t freq_hundredths;  /* w5  0-99 */
    int16_t feedback;         /* w6  512 = 0%, see levia_feedback_pct() */
    int16_t env_level;        /* w7  +-128, 512 = 0 */
    int16_t init_level;       /* w8  0-1024 = 0.0-128.0 */
    int16_t polyat;           /* w9  +-64, 512 = 0 */
    int16_t pitch_mode;       /* w10 LEVIA_PITCH_* */
    int16_t direct_out;       /* w11 0/1 */
    int16_t phase;            /* w12 0-360 degrees */
    int16_t ratio_fine;       /* w13 x100, -5000..10000 */
    int16_t cents;            /* w14 -50..+50 */
    int16_t keytrack;         /* w15 200 = 0% (300 = 100%) */
    int16_t unknown16;        /* w16 0/1, rarely set (unknown) */
    int16_t unknown17;        /* w17 0/1, rarely set (unknown) */
    int16_t attack;           /* w18 display table t9 (Fast) */
    int16_t decay;            /* w19 table t11 */
    int16_t sustain;          /* w20 0-1024 = 0.0-128.0 */
    int16_t release;          /* w21 table t11 */
    int16_t delay;            /* w22 0-127, table t13 (inferred) */
    int16_t hold;             /* w23 table t9 (inferred) */
    int16_t speed_mode;       /* w24 rarely set; Slow? (unknown) */
    int16_t bpm_sync;         /* w25 0/1 (inferred) */
    int16_t unknown26[5];     /* w26-w30 BPM-sync related, usually 0 */
    int16_t velocity;         /* w31 +-64, 512 = 0 */
    int16_t attack_curve;     /* w32 0-128, table t8 (96 = Log 32) */
    int16_t decay_curve;      /* w33 0-128, table t12 (96 = Exp 32) */
    int16_t quantize;         /* w34 0-8 (inferred) */
    int16_t release_curve;    /* w35 0-128, table t12 */
    int16_t legato;           /* w36 0/1 (inferred) */
    int16_t reset;            /* w37 0/1 (inferred) */
    int16_t freerun;          /* w38 0/1 (inferred) */
    int16_t loop;             /* w39 0 Off, 2-49, 50 Inf (inferred) */
    int16_t env_source;       /* w40 LEVIA_ENVSRC_* */
    int16_t pan;              /* w41 +-64, 512 = 0 (needs Osc Stereo) */
    int16_t velocity_curve;   /* w42 64 = Linear (inferred) */
    int16_t velocity_to_env;  /* w43 +-64 (inferred) */
    int16_t stage_loop;       /* w44 LEVIA_STAGELOOP_* (inferred) */
    int16_t trigger[4];       /* w45-w48 LEVIA_TRIG_* (inferred) */
    int16_t unknown49;        /* w49 always 0 */
    int16_t keyscale_break;   /* w50 MIDI note, 60 = C4 */
    int16_t keyscale_lower;   /* w51 0-1024 = 0-100% */
    int16_t keyscale_lcurve;  /* w52 64 = Linear */
    int16_t keyscale_ucurve;  /* w53 64 = Linear */
    int16_t keyscale_upper;   /* w54 0-1024 = 0-100% */
    int16_t mode;             /* w55 LEVIA_OSCMODE_* */
} levia_osc;

LEVIA_STATIC_ASSERT(sizeof(levia_osc) == 112, "osc block size");

/* ------------------------------------------------------------------------ */
/* 7. Envelope: 5 x 58 bytes at 0x56E                                        */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t attack;           /* w0  table t9; BPM sync on: t10 index */
    int16_t decay;            /* w1  table t11 */
    int16_t sustain;          /* w2  0-1024 = 0.0-128.0 */
    int16_t release;          /* w3  table t11 */
    int16_t bpm_sync;         /* w4  0/1 (inferred) */
    int16_t delay;            /* w5  0-127, table t13 (inferred) */
    int16_t hold;             /* w6  table t9 (inferred) */
    int16_t speed_mode;       /* w7  rarely set (unknown) */
    int16_t level;            /* w8  0-1024 = 0.0-128.0 */
    int16_t unknown9[5];      /* w9-w13 usually 0 */
    int16_t attack_curve;     /* w14 table t8 */
    int16_t decay_curve;      /* w15 table t12 */
    int16_t quantize;         /* w16 0-8 (inferred) */
    int16_t release_curve;    /* w17 table t12 */
    int16_t legato;           /* w18 (inferred) */
    int16_t reset;            /* w19 (inferred) */
    int16_t freerun;          /* w20 (inferred) */
    int16_t loop;             /* w21 0 Off .. 50 Inf (inferred) */
    int16_t velocity_curve;   /* w22 64 = Linear (inferred) */
    int16_t velocity_to_env;  /* w23 +-64 (inferred) */
    int16_t stage_loop;       /* w24 (inferred) */
    int16_t trigger[4];       /* w25-w28 (inferred) */
} levia_env;

LEVIA_STATIC_ASSERT(sizeof(levia_env) == 58, "envelope block size");

/* ------------------------------------------------------------------------ */
/* 8. LFO: 5 x 164 bytes at 0x690                                            */
/* ------------------------------------------------------------------------ */

typedef struct {
    int16_t wave;             /* w0  LEVIA_LFOWAVE_* */
    int16_t rate;             /* w1  see levia_lfo_rate_slow_hz(); Fast: VALUES.md */
    int16_t bpm_sync;         /* w2  0/1 (by elimination) */
    int16_t trig_sync;        /* w3  0 Poly, 1 Single, 2 Off */
    int16_t speed_mode;       /* w4  0 Slow, 1 Fast */
    int16_t delay;            /* w5  0-127, table t13 (inferred) */
    int16_t fade_in;          /* w6  0-127, table t16 (inferred) */
    int16_t quantize;         /* w7  0-8 (inferred) */
    int16_t phase;            /* w8  0-360 degrees */
    int16_t phase_stagger;    /* w9  (inferred) */
    int16_t level;            /* w10 0-1024 = 0.0-128.0 */
    int16_t sync_settings[3]; /* w11-w13 BPM-sync related (w11 default 20) */
    int16_t steps;            /* w14 2-64 */
    int16_t smooth;           /* w15 0-127 */
    int16_t one_shot;         /* w16 0 Off, 1 On, 2 Step */
    int16_t semi_lock;        /* w17 0/1 (inferred) */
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
    int16_t unknown;          /* usually 0 */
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
    uint16_t build_stamp;      /* 0x000 0x0078 on 1.2.x saves; varies on old factory patches */
    uint16_t location;         /* 0x002 bank * 128 + slot */
    char     name[20];         /* 0x004 NUL-padded */
    char     author[20];       /* 0x018 */
    char     category[20];     /* 0x02C text, e.g. "Pad" */
    uint8_t  unknown40;        /* 0x040 */
    uint8_t  colour;           /* 0x041 1-32 (inferred) */
    char     tag[4];           /* 0x042 "FM" */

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
    int16_t  vibrato_rate;     /* 0x05E unsynced, table t44 (inferred) */
    int16_t  vibrato_rate_sync;/* 0x060 1/4, 1/8, 1/16 ... */
    int16_t  vibrato_bpm;      /* 0x062 0/1 */
    int16_t  vibrato_wave;     /* 0x064 0 Sine, 1 Triangle, 2 Square, 3 S&H, 4 Noise */
    int16_t  glide;            /* 0x066 0 Off, 3 Gliss(Time); others unconfirmed */
    int16_t  glide_time;       /* 0x068 0-127 */
    int16_t  glide_curve;      /* 0x06A 64 = Linear */
    int16_t  glide_legato;     /* 0x06C 0/1 */
    int16_t  bit_depth;        /* 0x06E 0 Off, 1 16, 2 12, 3 10, 4 9, 5 8 ... 11 2 */
    int16_t  snap;             /* 0x070 0/1, on by default */
    int16_t  analog_feel;      /* 0x072 0-127 */
    int16_t  panner_mode;      /* 0x074 0 Sequential, 1 Reset */
    int16_t  random_phase;     /* 0x076 0/1 */
    int16_t  key_lock;         /* 0x078 1-12 = C..B */
    int16_t  scale;            /* 0x07A 0 Custom, 1 Chromatic, ... */
    int16_t  sustain_pedal;    /* 0x07C 0 Sustain, 1 Sostenuto, 2 Mod Only */
    int16_t  unknown7e[8];     /* 0x07E */
    int16_t  voice_mod[16];    /* 0x08E per-voice offsets, 128 = 0 (inferred) */
    int16_t  unknown_ae;       /* 0x0AE */

    /* 3. Oscillators */
    levia_osc osc[8];          /* 0x0B0 */

    /* 4. Algorithm */
    int16_t  algorithm;        /* 0x430 1-144 */
    int16_t  morph_position;   /* 0x432 (unknown scale) */
    int16_t  morph_list[8];    /* 0x434 0 Off, 1 Silence, n = algorithm n-1 (inferred) */
    int16_t  custom_grid[8][8];/* 0x444 [row][col] = 1: osc (8-row) modulates osc (col+1) */

    /* 5. Filters and VCA */
    int16_t  df_type;          /* 0x4C4 LEVIA_DFILTER_* */
    int16_t  df_cutoff;        /* 0x4C6 0-128 (inferred) */
    int16_t  df_reso_or_morph; /* 0x4C8 resonance or morph (unconfirmed) */
    int16_t  df_morph_or_reso; /* 0x4CA the other one */
    int16_t  df_env1_amt;      /* 0x4CC +-64 */
    int16_t  df_vel_to_env;    /* 0x4CE +-64 */
    int16_t  df_polyat;        /* 0x4D0 +-64 */
    int16_t  df_keytrack;      /* 0x4D2 512 = 0%, 768 = 100% */
    int16_t  df_drive;         /* 0x4D4 0-128 */
    int16_t  df_drive_post;    /* 0x4D6 0 Pre, 1 Post */
    int16_t  df_vowel_order;   /* 0x4D8 0-7 */
    int16_t  df_lfo1_amt;      /* 0x4DA +-64 */
    int16_t  df_level;         /* 0x4DC 0-128 (64 = unity) */
    int16_t  af_pre_drive;     /* 0x4DE 0-128 */
    int16_t  af_cutoff;        /* 0x4E0 0-128 */
    int16_t  af_reso;          /* 0x4E2 0-128 */
    int16_t  af_env2_amt;      /* 0x4E4 +-64 */
    int16_t  af_vel_to_env;    /* 0x4E6 +-64 */
    int16_t  af_polyat;        /* 0x4E8 +-64 */
    int16_t  af_keytrack;      /* 0x4EA 512 = 0%, 768 = 100% */
    int16_t  af_lfo2_amt;      /* 0x4EC +-64 */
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
    int16_t  unknown53e[24];   /* 0x53E */

    /* 7-8. Envelopes and LFOs */
    levia_env env[5];          /* 0x56E ENV 1 -> D.Filter, 2 -> A.Filter, 3 -> VCA */
    levia_lfo lfo[5];          /* 0x690 LFO 1 -> D.Filter, 2 -> A.Filter, 3 -> VCA */

    /* 9. Arpeggiator and tempo */
    int16_t  tempo;            /* 0x9C4 x10 (300-2400) */
    int16_t  arp_division;     /* 0x9C6 LEVIA_ARPDIV_* */
    int16_t  arp_swing;        /* 0x9C8 50-75 % */
    int16_t  arp_gate;         /* 0x9CA 5-150 % */
    int16_t  arp_octave_mode;  /* 0x9CC (inferred) */
    int16_t  arp_octaves;      /* 0x9CE 1-6 */
    int16_t  arp_mode;         /* 0x9D0 LEVIA_ARPMODE_* */
    int16_t  arp_length;       /* 0x9D2 (inferred) */
    int16_t  arp_unknown9d4;   /* 0x9D4 */
    int16_t  arp_phrase;       /* 0x9D6 (inferred) */
    int16_t  arp_ratchet;      /* 0x9D8 (inferred) */
    int16_t  arp_chance;       /* 0x9DA (inferred) */
    int16_t  arp_unknown9dc[2];/* 0x9DC */
    int16_t  arp_on;           /* 0x9E0 (unknown) */
    int16_t  arp_latch;        /* 0x9E2 (unknown) */
    int16_t  unknown9e4[26];   /* 0x9E4 */

    /* 10. Mod matrix: route i is index i-1 */
    int16_t  mod_depth[32];    /* 0xA18 +-128, 512 = 0 */
    int16_t  mod_source[32];   /* 0xA58 LEVIA_SRC_* */
    int16_t  mod_dest[32];     /* 0xA98 LEVIA_DST_* */

    /* 11. Macros: assignment j of macro m is index 8*m + j */
    int16_t  macro_depth[64];  /* 0xAD8 +-128 */
    int16_t  macro_dest[64];   /* 0xB58 LEVIA_DST_* */
    int16_t  macro_button[64]; /* 0xBD8 512 default (inferred) */
    int16_t  macro_knob[8];    /* 0xC58 0-1024 (inferred) */
    int16_t  unknownc68[8];    /* 0xC68 */
    char     macro_name[8][10];/* 0xC78 NUL-terminated */
    int16_t  unknowncc8;       /* 0xCC8 */
    int16_t  constantcca[4];   /* 0xCCA always 512 */
    uint8_t  reserved[LEVIA_PATCH_BODY_SIZE - 0xCD2]; /* 0xCD2 always zero */
} levia_patch;

/* 12. Extension chunk: from byte 5120 to the end of the patch (undecoded) */
typedef struct {
    uint32_t length;          /* = patch size - 5120 */
    uint16_t header_size;     /* 12 */
    uint16_t build_stamp;     /* copy of levia_patch.build_stamp */
    char     magic[4];        /* "ASM\0" */
    /* then records: u16 length, u16 type, payload */
} levia_ext_header;

#pragma pack(pop)

/* Every block offset in FORMAT.md, checked at compile time. */
#define LEVIA_CHECK(field, off) LEVIA_STATIC_ASSERT(offsetof(levia_patch, field) == (off), #field " offset")
LEVIA_CHECK(name, 0x004);
LEVIA_CHECK(colour, 0x041);
LEVIA_CHECK(polyphony, 0x046);
LEVIA_CHECK(sustain_pedal, 0x07C);
LEVIA_CHECK(voice_mod, 0x08E);
LEVIA_CHECK(osc, 0x0B0);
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
LEVIA_CHECK(mod_depth, 0xA18);
LEVIA_CHECK(mod_source, 0xA58);
LEVIA_CHECK(mod_dest, 0xA98);
LEVIA_CHECK(macro_depth, 0xAD8);
LEVIA_CHECK(macro_dest, 0xB58);
LEVIA_CHECK(macro_button, 0xBD8);
LEVIA_CHECK(macro_knob, 0xC58);
LEVIA_CHECK(macro_name, 0xC78);
LEVIA_CHECK(reserved, 0xCD2);
LEVIA_STATIC_ASSERT(sizeof(levia_patch) == LEVIA_PATCH_BODY_SIZE, "patch body size");
#undef LEVIA_CHECK

#endif /* LEVIASYNTH_PATCH_H */
