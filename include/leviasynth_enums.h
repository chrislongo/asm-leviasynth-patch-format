/*
 * leviasynth_enums.h: ASM Leviasynth lists (codes stored in a patch).
 *
 * Documentation in C form, mirroring ENUMS.md. WORK IN PROGRESS: check ENUMS.md for
 * which codes were read off the synth. Out-of-range codes do occur in real patches;
 * always bounds-check.
 *
 * Part of https://github.com/chrislongo/asm-leviasynth-patch-format.
 * Licence: MIT (include/LICENSE). The Markdown documentation is CC BY 4.0.
 * SPDX-License-Identifier: MIT
 */
#ifndef LEVIASYNTH_ENUMS_H
#define LEVIASYNTH_ENUMS_H

/* Oscillator waveform (levia_osc.wave), 0-322. First index of each group;
 * the order is the manual's table read down the left column, then the right. */
typedef enum {
    LEVIA_WAVE_SINE = 0,
    LEVIA_WAVE_TRIANGLE = 1,
    LEVIA_WAVE_TRISAW = 2,
    LEVIA_WAVE_SAW = 3,
    LEVIA_WAVE_SQUARE = 4,
    LEVIA_WAVE_FAEBEAR_1 = 5, /* Faebear 1-4: 5-8 */
    LEVIA_WAVE_RANN_1 = 9, /* RanN 1-11: 9-19 */
    LEVIA_WAVE_SALEX_1 = 20, /* Salex 1-7: 20-26 */
    LEVIA_WAVE_HUNTER_1 = 27, /* Hunter 1-3: 27-29 */
    LEVIA_WAVE_CALISHURI_1 = 30, /* Calishuri 1-6: 30-35 */
    LEVIA_WAVE_SQUAD_1 = 36, /* Squad 1-5: 36-40 */
    LEVIA_WAVE_SPOTGWEN_1 = 41, /* Spotgwen 1-5: 41-45 */
    LEVIA_WAVE_PEPNOSEE_1 = 46, /* PepnoSee 1-4: 46-49 */
    LEVIA_WAVE_ARTREX_1 = 50, /* Artrex 1-6: 50-55 */
    LEVIA_WAVE_OLLIECUT_1 = 56, /* Olliecut 1-3: 56-58 */
    LEVIA_WAVE_RAMPADAM_1 = 59, /* Rampadam 1-7: 59-65 */
    LEVIA_WAVE_RODIMI_1 = 66, /* Rodimi 1-8: 66-73 */
    LEVIA_WAVE_JENRAMP_1 = 74, /* JenRamp 1-4: 74-77 */
    LEVIA_WAVE_HOLLOW_1 = 78, /* Hollow 1-3: 78-80 */
    LEVIA_WAVE_SWITCH_1 = 81, /* Switch 1-11: 81-91 */
    LEVIA_WAVE_MODERNPW_1 = 92, /* ModernPW 1-21: 92-112 */
    LEVIA_WAVE_KINETIC_1 = 113, /* Kinetic 1-19: 113-131 */
    LEVIA_WAVE_PULSE_1 = 132, /* Pulse 1-6: 132-137 */
    LEVIA_WAVE_HORIZON_1 = 138, /* Horizon 1-8: 138-145 */
    LEVIA_WAVE_SYNCLAV_1 = 146, /* SyncLav 1-5: 146-150 */
    LEVIA_WAVE_ESQUIRE_1 = 151, /* Esquire 1-4: 151-154 */
    LEVIA_WAVE_CHRIMEY_1 = 155, /* ChriMey 1-6: 155-160 */
    LEVIA_WAVE_SPECT_A_1 = 161, /* Spect A 1-7: 161-167 */
    LEVIA_WAVE_SPECT_X_1 = 168, /* Spect X 1-7: 168-174 */
    LEVIA_WAVE_KLANGOR_1 = 175, /* Klangor 1-5: 175-179 */
    LEVIA_WAVE_INDUCT_1 = 180, /* Induct 1-3: 180-182 */
    LEVIA_WAVE_SCORPIO_1 = 183, /* Scorpio 1-9: 183-191 */
    LEVIA_WAVE_BELVIEW_1 = 192, /* Belview 1-5: 192-196 */
    LEVIA_WAVE_CHENDOM_1 = 197, /* Chendom 1-8: 197-204 */
    LEVIA_WAVE_GLEFAN_1 = 205, /* Glefan 1-7: 205-211 */
    LEVIA_WAVE_SQARBEL_1 = 212, /* Sqarbel 1-2: 212-213 */
    LEVIA_WAVE_OBOB_1 = 214, /* Obob 1-3: 214-216 */
    LEVIA_WAVE_INGVAY_1 = 217, /* Ingvay 1-3: 217-219 */
    LEVIA_WAVE_PARTICL_1 = 220, /* Particl 1-3: 220-222 */
    LEVIA_WAVE_VOKZ_1 = 223, /* Vokz 1-6: 223-228 */
    LEVIA_WAVE_FLUX_1 = 229, /* Flux 1-5: 229-233 */
    LEVIA_WAVE_ALWEG_1 = 234, /* Alweg 1-8: 234-241 */
    LEVIA_WAVE_TRONIC_1 = 242, /* Tronic 1-6: 242-247 */
    LEVIA_WAVE_DUOTONE_1 = 248, /* Duotone 1-6: 248-253 */
    LEVIA_WAVE_BOBANAB_1 = 254, /* Bobanab 1-4: 254-257 */
    LEVIA_WAVE_MELOTIC_1 = 258, /* Melotic 1-7: 258-264 */
    LEVIA_WAVE_CLUSTER_1 = 265, /* Cluster 1-8: 265-272 */
    LEVIA_WAVE_MICOTEN_1 = 273, /* Micoten 1-5: 273-277 */
    LEVIA_WAVE_ORLAND_1 = 278, /* Orland 1-8: 278-285 */
    LEVIA_WAVE_NEUTON_1 = 286, /* Neuton 1-7: 286-292 */
    LEVIA_WAVE_XFER_1 = 293, /* Xfer 1-7: 293-299 */
    LEVIA_WAVE_RESYN_1 = 300, /* Resyn 1-4: 300-303 */
    LEVIA_WAVE_SANO_1 = 304, /* Sano 1-4: 304-307 */
    LEVIA_WAVE_SQUROO_1 = 308, /* SquRoo 1-15: 308-322 */
    LEVIA_WAVE_COUNT = 323
} levia_wave;

static const char *const levia_wave_names[] = {
    "Sine", "Triangle", "TriSaw", "Saw", "Square", "Faebear 1", "Faebear 2", "Faebear 3",
    "Faebear 4", "RanN 1", "RanN 2", "RanN 3", "RanN 4", "RanN 5", "RanN 6", "RanN 7", "RanN 8",
    "RanN 9", "RanN 10", "RanN 11", "Salex 1", "Salex 2", "Salex 3", "Salex 4", "Salex 5",
    "Salex 6", "Salex 7", "Hunter 1", "Hunter 2", "Hunter 3", "Calishuri 1", "Calishuri 2",
    "Calishuri 3", "Calishuri 4", "Calishuri 5", "Calishuri 6", "Squad 1", "Squad 2", "Squad 3",
    "Squad 4", "Squad 5", "Spotgwen 1", "Spotgwen 2", "Spotgwen 3", "Spotgwen 4", "Spotgwen 5",
    "PepnoSee 1", "PepnoSee 2", "PepnoSee 3", "PepnoSee 4", "Artrex 1", "Artrex 2", "Artrex 3",
    "Artrex 4", "Artrex 5", "Artrex 6", "Olliecut 1", "Olliecut 2", "Olliecut 3", "Rampadam 1",
    "Rampadam 2", "Rampadam 3", "Rampadam 4", "Rampadam 5", "Rampadam 6", "Rampadam 7", "Rodimi 1",
    "Rodimi 2", "Rodimi 3", "Rodimi 4", "Rodimi 5", "Rodimi 6", "Rodimi 7", "Rodimi 8", "JenRamp 1",
    "JenRamp 2", "JenRamp 3", "JenRamp 4", "Hollow 1", "Hollow 2", "Hollow 3", "Switch 1",
    "Switch 2", "Switch 3", "Switch 4", "Switch 5", "Switch 6", "Switch 7", "Switch 8", "Switch 9",
    "Switch 10", "Switch 11", "ModernPW 1", "ModernPW 2", "ModernPW 3", "ModernPW 4", "ModernPW 5",
    "ModernPW 6", "ModernPW 7", "ModernPW 8", "ModernPW 9", "ModernPW 10", "ModernPW 11",
    "ModernPW 12", "ModernPW 13", "ModernPW 14", "ModernPW 15", "ModernPW 16", "ModernPW 17",
    "ModernPW 18", "ModernPW 19", "ModernPW 20", "ModernPW 21", "Kinetic 1", "Kinetic 2",
    "Kinetic 3", "Kinetic 4", "Kinetic 5", "Kinetic 6", "Kinetic 7", "Kinetic 8", "Kinetic 9",
    "Kinetic 10", "Kinetic 11", "Kinetic 12", "Kinetic 13", "Kinetic 14", "Kinetic 15",
    "Kinetic 16", "Kinetic 17", "Kinetic 18", "Kinetic 19", "Pulse 1", "Pulse 2", "Pulse 3",
    "Pulse 4", "Pulse 5", "Pulse 6", "Horizon 1", "Horizon 2", "Horizon 3", "Horizon 4",
    "Horizon 5", "Horizon 6", "Horizon 7", "Horizon 8", "SyncLav 1", "SyncLav 2", "SyncLav 3",
    "SyncLav 4", "SyncLav 5", "Esquire 1", "Esquire 2", "Esquire 3", "Esquire 4", "ChriMey 1",
    "ChriMey 2", "ChriMey 3", "ChriMey 4", "ChriMey 5", "ChriMey 6", "Spect A 1", "Spect A 2",
    "Spect A 3", "Spect A 4", "Spect A 5", "Spect A 6", "Spect A 7", "Spect X 1", "Spect X 2",
    "Spect X 3", "Spect X 4", "Spect X 5", "Spect X 6", "Spect X 7", "Klangor 1", "Klangor 2",
    "Klangor 3", "Klangor 4", "Klangor 5", "Induct 1", "Induct 2", "Induct 3", "Scorpio 1",
    "Scorpio 2", "Scorpio 3", "Scorpio 4", "Scorpio 5", "Scorpio 6", "Scorpio 7", "Scorpio 8",
    "Scorpio 9", "Belview 1", "Belview 2", "Belview 3", "Belview 4", "Belview 5", "Chendom 1",
    "Chendom 2", "Chendom 3", "Chendom 4", "Chendom 5", "Chendom 6", "Chendom 7", "Chendom 8",
    "Glefan 1", "Glefan 2", "Glefan 3", "Glefan 4", "Glefan 5", "Glefan 6", "Glefan 7", "Sqarbel 1",
    "Sqarbel 2", "Obob 1", "Obob 2", "Obob 3", "Ingvay 1", "Ingvay 2", "Ingvay 3", "Particl 1",
    "Particl 2", "Particl 3", "Vokz 1", "Vokz 2", "Vokz 3", "Vokz 4", "Vokz 5", "Vokz 6", "Flux 1",
    "Flux 2", "Flux 3", "Flux 4", "Flux 5", "Alweg 1", "Alweg 2", "Alweg 3", "Alweg 4", "Alweg 5",
    "Alweg 6", "Alweg 7", "Alweg 8", "Tronic 1", "Tronic 2", "Tronic 3", "Tronic 4", "Tronic 5",
    "Tronic 6", "Duotone 1", "Duotone 2", "Duotone 3", "Duotone 4", "Duotone 5", "Duotone 6",
    "Bobanab 1", "Bobanab 2", "Bobanab 3", "Bobanab 4", "Melotic 1", "Melotic 2", "Melotic 3",
    "Melotic 4", "Melotic 5", "Melotic 6", "Melotic 7", "Cluster 1", "Cluster 2", "Cluster 3",
    "Cluster 4", "Cluster 5", "Cluster 6", "Cluster 7", "Cluster 8", "Micoten 1", "Micoten 2",
    "Micoten 3", "Micoten 4", "Micoten 5", "Orland 1", "Orland 2", "Orland 3", "Orland 4",
    "Orland 5", "Orland 6", "Orland 7", "Orland 8", "Neuton 1", "Neuton 2", "Neuton 3", "Neuton 4",
    "Neuton 5", "Neuton 6", "Neuton 7", "Xfer 1", "Xfer 2", "Xfer 3", "Xfer 4", "Xfer 5", "Xfer 6",
    "Xfer 7", "Resyn 1", "Resyn 2", "Resyn 3", "Resyn 4", "Sano 1", "Sano 2", "Sano 3", "Sano 4",
    "SquRoo 1", "SquRoo 2", "SquRoo 3", "SquRoo 4", "SquRoo 5", "SquRoo 6", "SquRoo 7", "SquRoo 8",
    "SquRoo 9", "SquRoo 10", "SquRoo 11", "SquRoo 12", "SquRoo 13", "SquRoo 14", "SquRoo 15",
};

/* levia_osc.mode */
typedef enum {
    LEVIA_OSCMODE_PHASE_MOD = 0,
    LEVIA_OSCMODE_FREQ_MOD = 1,
    LEVIA_OSCMODE_PW_MOD = 2,
    LEVIA_OSCMODE_HTE_SYNC = 3,
    LEVIA_OSCMODE_PD_SQUARE = 4,
    LEVIA_OSCMODE_PD_SAW = 5,
    LEVIA_OSCMODE_PD_SAW_PULSE = 6,
} levia_osc_mode;

/* levia_patch.algorithm_mode */
typedef enum {
    LEVIA_ALGOMODE_SINGLE = 0,
    LEVIA_ALGOMODE_MORPH = 1,
    LEVIA_ALGOMODE_CUSTOM = 2,
} levia_algorithm_mode;

/* levia_osc.pitch_mode */
typedef enum {
    LEVIA_PITCH_SEMITONE = 0,
    LEVIA_PITCH_RATIO = 1,
    LEVIA_PITCH_FREQUENCY = 2,
} levia_pitch_mode;

/* levia_osc.env_source */
typedef enum {
    LEVIA_ENVSRC_SELF = 0,
    LEVIA_ENVSRC_ENV1 = 1,
    LEVIA_ENVSRC_ENV2 = 2,
    LEVIA_ENVSRC_ENV3 = 3,
} levia_env_source;

/* Envelope trigger sources */
typedef enum {
    LEVIA_TRIG_OFF = 0,
    LEVIA_TRIG_NOTE_ON = 1,
    LEVIA_TRIG_LFO1 = 2,
    LEVIA_TRIG_LFO2 = 3,
    LEVIA_TRIG_LFO3 = 4,
    LEVIA_TRIG_LFO4 = 5,
    LEVIA_TRIG_LFO5 = 6,
    LEVIA_TRIG_RIBBON_ON = 7,
    LEVIA_TRIG_RIBBON_RELEASE = 8,
    LEVIA_TRIG_SUSPED_ON = 9,
    LEVIA_TRIG_MOD_IN1 = 10,
    LEVIA_TRIG_MOD_IN2 = 11,
} levia_trigger;

/* Stage loop */
typedef enum {
    LEVIA_STAGELOOP_DELAY_ATTACK = 1,
    LEVIA_STAGELOOP_DELAY_HOLD = 2,
    LEVIA_STAGELOOP_DELAY_DECAY = 3,
} levia_stage_loop;

/* levia_patch.df_type */
typedef enum {
    LEVIA_DFILTER_SEM_LP_BP_HP = 0,
    LEVIA_DFILTER_SEM_LP_NO_HP = 1,
    LEVIA_DFILTER_HP_MS20 = 2,
    LEVIA_DFILTER_HP_3LER = 3,
    LEVIA_DFILTER_HP_STN12 = 4,
    LEVIA_DFILTER_BP_3LER = 5,
    LEVIA_DFILTER_BP_STN12 = 6,
    LEVIA_DFILTER_LP_LDR12 = 7,
    LEVIA_DFILTER_LP_LDR24 = 8,
    LEVIA_DFILTER_LP_FAT12 = 9,
    LEVIA_DFILTER_LP_FAT24 = 10,
    LEVIA_DFILTER_LP_GATE = 11,
    LEVIA_DFILTER_LP_MS20 = 12,
    LEVIA_DFILTER_LP_3LER = 13,
    LEVIA_DFILTER_LP_STN12 = 14,
    LEVIA_DFILTER_LP_1POLE = 15,
    LEVIA_DFILTER_LP_8POLE = 16,
    LEVIA_DFILTER_VOWEL = 17,
} levia_dfilter;

/* levia_fx.type */
typedef enum {
    LEVIA_FX_BYPASS = 0,
    LEVIA_FX_CHORUS = 1,
    LEVIA_FX_FLANGER = 2,
    LEVIA_FX_ROTARY = 3,
    LEVIA_FX_PHASER = 4,
    LEVIA_FX_LOFI = 5,
    LEVIA_FX_TREMOLO = 6,
    LEVIA_FX_EQ = 7,
    LEVIA_FX_COMPRESSOR = 8,
    LEVIA_FX_DISTORT = 9,
} levia_fx_type;

/* levia_fx.sidechain (Compressor only) */
typedef enum {
    LEVIA_SIDECHAIN_OFF = 0,
    LEVIA_SIDECHAIN_BPM_DUCK = 1,
    LEVIA_SIDECHAIN_TAP = 2,
    LEVIA_SIDECHAIN_MOD_IN_1 = 3,
    LEVIA_SIDECHAIN_MOD_IN_2 = 4,
} levia_fx_sidechain;

/* levia_patch.pad_play_mode */
typedef enum {
    LEVIA_PADMODE_CHROMATIC_PIANO = 0,
    LEVIA_PADMODE_CHROMATIC_SCALE = 1,
    LEVIA_PADMODE_SCALE_ONLY = 2,
} levia_pad_play_mode;

/* levia_patch.ribbon_mode (inferred: Hydrasynth list; keyboard model only) */
typedef enum {
    LEVIA_RIBBON_PITCH_BEND = 0,
    LEVIA_RIBBON_THEREMIN = 1,
    LEVIA_RIBBON_MOD_ONLY = 2,
} levia_ribbon_mode;

/* levia_delay.type: Hydrasynth order, not the manual's */
typedef enum {
    LEVIA_DELAY_BASIC_MONO = 0,
    LEVIA_DELAY_BASIC_STEREO = 1,
    LEVIA_DELAY_PAN = 2,
    LEVIA_DELAY_LRC = 3,
    LEVIA_DELAY_REVERSE = 4,
} levia_delay_type;

/* levia_reverb.type: neither the manual's order nor the Hydrasynth's (all four checked) */
typedef enum {
    LEVIA_REVERB_ROOM = 0,
    LEVIA_REVERB_HALL = 1,
    LEVIA_REVERB_PLATE = 2,
    LEVIA_REVERB_CLOUD = 3,
} levia_reverb_type;

/* levia_lfo.wave */
typedef enum {
    LEVIA_LFOWAVE_SINE = 0,
    LEVIA_LFOWAVE_TRIANGLE = 1,
    LEVIA_LFOWAVE_SAW_UP = 2,
    LEVIA_LFOWAVE_SAW_DOWN = 3,
    LEVIA_LFOWAVE_SQUARE = 4,
    LEVIA_LFOWAVE_PULSE27 = 5,
    LEVIA_LFOWAVE_PULSE13 = 6,
    LEVIA_LFOWAVE_SAMPLE_HOLD = 7,
    LEVIA_LFOWAVE_NOISE = 8,
    LEVIA_LFOWAVE_RANDOM = 9,
    LEVIA_LFOWAVE_STEP = 10,
} levia_lfo_wave;

/* levia_patch.polyphony */
typedef enum {
    LEVIA_POLY_ROTATE = 0,
    LEVIA_POLY_REASSIGN = 1,
    LEVIA_POLY_MONO = 2,
    LEVIA_POLY_MONO_LO = 3,
    LEVIA_POLY_MONO_HI = 4,
    LEVIA_POLY_UNISON = 5,
    LEVIA_POLY_UNISON_LO = 6,
    LEVIA_POLY_UNISON_HI = 7,
    LEVIA_POLY_UNISON_POLY = 8,
} levia_polyphony;

/* levia_patch.panner */
typedef enum {
    LEVIA_PANNER_ALTER_LOOP = 0,
    LEVIA_PANNER_ALTER_LOOP_MIR = 1,
    LEVIA_PANNER_ALTER = 2,
    LEVIA_PANNER_ALTER_MIR = 3,
    LEVIA_PANNER_ALTER_REV = 4,
    LEVIA_PANNER_ALTER_REV_MIR = 5,
    LEVIA_PANNER_ROTATE_LOOP = 6,
    LEVIA_PANNER_ROTATE_LOOP_MIR = 7,
    LEVIA_PANNER_ROTATE = 8,
    LEVIA_PANNER_ROTATE_MIR = 9,
    LEVIA_PANNER_SIDES = 10,
    LEVIA_PANNER_SIDES_MIR = 11,
    LEVIA_PANNER_SIDES_REV = 12,
    LEVIA_PANNER_SIDES_REV_MIR = 13,
    LEVIA_PANNER_RANDOM = 14,
    LEVIA_PANNER_MOD_ONLY = 15,
} levia_panner;

/* levia_patch.arp_division (64 = 64 quarter notes) */
typedef enum {
    LEVIA_ARPDIV_64 = 0,
    LEVIA_ARPDIV_32 = 1,
    LEVIA_ARPDIV_24 = 2,
    LEVIA_ARPDIV_16 = 3,
    LEVIA_ARPDIV_12 = 4,
    LEVIA_ARPDIV_8 = 5,
    LEVIA_ARPDIV_1_1 = 6,
    LEVIA_ARPDIV_1_2 = 7,
    LEVIA_ARPDIV_1_4 = 8,
    LEVIA_ARPDIV_1_8 = 9,
    LEVIA_ARPDIV_1_16 = 10,
    LEVIA_ARPDIV_1_32 = 11,
    LEVIA_ARPDIV_1_1T = 12,
    LEVIA_ARPDIV_1_2T = 13,
    LEVIA_ARPDIV_1_4T = 14,
    LEVIA_ARPDIV_1_8T = 15,
    LEVIA_ARPDIV_1_16T = 16,
    LEVIA_ARPDIV_1_32T = 17,
} levia_arp_division;

/* levia_patch.arp_mode */
typedef enum {
    LEVIA_ARPMODE_UP = 0,
    LEVIA_ARPMODE_DOWN = 1,
    LEVIA_ARPMODE_UP_DOWN = 2,
    LEVIA_ARPMODE_UP_AND_DOWN = 3,
    LEVIA_ARPMODE_ORDER = 4,
    LEVIA_ARPMODE_RAND_ONCE = 5,
    LEVIA_ARPMODE_RANDOM = 6,
    LEVIA_ARPMODE_CHORD = 7,
    LEVIA_ARPMODE_PHRASE = 8,
} levia_arp_mode;


/* levia_patch.scale: 0 Custom, 1 Chromatic, 2-38 preset scales (38 = Hirajoshi), 39-70 the 32 microtuning slots.
   A slot shows its tuning's name, or "Micro #n" when unnamed. */
static const char *const levia_scale_names[] = {
    "Custom", "Chromatic", "Major", "BeBop Maj", "BeBop", "Mixolydian", "Harmonic Major", "Lydian",
    "Lydian Aug", "Acoustic", "Pentatonic Maj", "Locrian Maj", "Prometheus", "Whole Tone",
    "Melodic Minor", "Half Diminished", "Aeolian", "Dorian", "Harmonic Minor", "Algerian", "Gypsy",
    "Hungarian", "Ukranian", "Dim. Whole Tone", "Locrian", "Neapolitan Major", "Neapolitan Minor",
    "Phrygian", "Flamenco", "Persian", "Phrygian Dominant", "Enigmatic", "Tritone", "In", "Insen",
    "Augmented", "Blues", "Pentatonic Minor", "Hirajoshi",
};

/* Mod matrix sources (levia_patch.mod_source) */
typedef enum {
    LEVIA_SRC_NONE = 0,
    LEVIA_SRC_ENV1 = 1,           /* ENV 1-5: 1-5 */
    LEVIA_SRC_LFO1 = 6,           /* LFO 1-5: 6-10 */
    LEVIA_SRC_LFO1_UNIPOLAR = 11,  /* LFO 1+ to 5+: 11-15 */
    LEVIA_SRC_OSC1_ENV = 16,      /* Osc 1-8 Env: 16-23 */
    LEVIA_SRC_KEYTRACK = 24,
    LEVIA_SRC_POLYAT = 25,
    LEVIA_SRC_MONOAT = 26,
    LEVIA_SRC_VELOCITY_ON = 27,
    LEVIA_SRC_VELOCITY_OFF = 28,
    LEVIA_SRC_VOICE_MOD = 29,
    LEVIA_SRC_VOICE_MOD_UNIPOLAR = 30,
    LEVIA_SRC_MOD_WHEEL = 31,
    LEVIA_SRC_PITCH_BEND = 32,
    LEVIA_SRC_RIBBON_ABS = 33,
    LEVIA_SRC_RIBBON_ABS_UNIPOLAR = 34,
    LEVIA_SRC_RIBBON_REL = 35,
    LEVIA_SRC_MPE_X = 36,
    LEVIA_SRC_MPE_Y_REL = 37,
    LEVIA_SRC_MPE_Y_ABS = 38,
    LEVIA_SRC_EXP_PEDAL = 39,
    LEVIA_SRC_SUS_PEDAL = 40,
    LEVIA_SRC_CV_MOD_IN1 = 41,
    LEVIA_SRC_CV_MOD_IN2 = 42,
    LEVIA_SRC_CC0 = 43            /* MIDI CC 0-127: 43-170 */
} levia_mod_source;

/* Mod matrix and macro destinations (levia_patch.mod_dest, macro_dest).
 * Blocks in order; see ENUMS.md for the names inside each block. */
typedef enum {
    LEVIA_DST_NONE = 0,
    LEVIA_DST_OSC1 = 1,           /* Osc n param p: 1 + 14*(n-1) + p, p below */
    LEVIA_DST_ALL_OSC = 113,      /* All Osc param p: 113 + p */
    LEVIA_DST_CARRIERS_INIT = 127,
    LEVIA_DST_CARRIERS_ENV = 128,
    LEVIA_DST_MODULATORS_INIT = 129,
    LEVIA_DST_MODULATORS_ENV = 130,
    LEVIA_DST_DFILTER = 131,      /* Cutoff, Resonance, Morph, Drive, ENV1 Amt, LFO1 Amt, Level */
    LEVIA_DST_AFILTER = 138,      /* Cutoff, Resonance, Pre-drive, ENV2 Amt, LFO2 Amt */
    LEVIA_DST_VCA = 143,          /* Level, Initial Level, LFO3 Amt */
    LEVIA_DST_PRE_FX = 146,       /* Param 1, Param 2, Dry/Wet */
    LEVIA_DST_DELAY = 149,        /* Time, Feedback, Wet Tone, Feedback Tone, Dry/Wet */
    LEVIA_DST_REVERB = 154,       /* Time, Tone, High Damp, Low Damp, Dry/Wet */
    LEVIA_DST_POST_FX = 159,      /* Param 1, Param 2, Dry/Wet */
    LEVIA_DST_ENV1 = 162,         /* Env n param p: 162 + 9*(n-1) + p */
    LEVIA_DST_LFO1 = 207,         /* LFO n param p: 207 + 4*(n-1) + p (Rate, Level, Smooth, Steps) */
    LEVIA_DST_VOICE = 227,        /* Unison Detune, Pan, Analog Feel, Pitch Bend, Vibrato Amt, Vibrato Rate,
                                     Glide Toggle, Glide Time, Glide Curve, Panner Width */
    LEVIA_DST_MOD_DEPTH1 = 237,   /* Mod route r depth: 237 + r - 1 */
    LEVIA_DST_MACRO1 = 269,       /* Macro 1-8 */
    LEVIA_DST_ALGORITHM = 277,
    LEVIA_DST_ALGO_MORPH = 278,
    LEVIA_DST_ARP = 279,          /* Mode, Division, Swing, Gate, Octave, Octave Mode, Length, Phrase,
                                     Entropy Shuffle, Ratchet, Chance */
    LEVIA_DST_SEQ1 = 290,
    LEVIA_DST_SEQ2 = 301,
    LEVIA_DST_SEQ_MACRO = 312,
    LEVIA_DST_CV_OUT1 = 320,
    LEVIA_DST_CC0 = 322
} levia_mod_dest;

/* Oscillator parameter p within an oscillator's destination block */
typedef enum {
    LEVIA_OSCDST_INIT_LEVEL = 0,
    LEVIA_OSCDST_ENV_LEVEL = 1,
    LEVIA_OSCDST_PITCH = 2,
    LEVIA_OSCDST_RATIO = 3,
    LEVIA_OSCDST_FINE = 4,
    LEVIA_OSCDST_FEEDBACK = 5,
    LEVIA_OSCDST_PHASE = 6,
    LEVIA_OSCDST_PAN = 7,
    LEVIA_OSCDST_WAVE = 8,
    LEVIA_OSCDST_ATTACK = 9,
    LEVIA_OSCDST_HOLD = 10,
    LEVIA_OSCDST_DECAY = 11,
    LEVIA_OSCDST_SUSTAIN = 12,
    LEVIA_OSCDST_RELEASE = 13,
} levia_osc_dest_param;

/* Envelope parameter p within an envelope's destination block */
typedef enum {
    LEVIA_ENVDST_ATTACK = 0,
    LEVIA_ENVDST_HOLD = 1,
    LEVIA_ENVDST_DECAY = 2,
    LEVIA_ENVDST_SUSTAIN = 3,
    LEVIA_ENVDST_RELEASE = 4,
    LEVIA_ENVDST_LEVEL = 5,
    LEVIA_ENVDST_ATTACK_CURVE = 6,
    LEVIA_ENVDST_DECAY_CURVE = 7,
    LEVIA_ENVDST_RELEASE_CURVE = 8,
} levia_env_dest_param;

#endif /* LEVIASYNTH_ENUMS_H */
