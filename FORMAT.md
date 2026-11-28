# ASM Leviasynth `.Leviasynth` file format

> **Work in progress.** Incomplete, and fields marked ~ or ? may be wrong. See the [README](README.md).

Covers ASM Leviasynth single-bank files (`.Leviasynth`) written by ASM Manager and ASM Leviasynth Desktop firmware 1.2.x. Multi files (`.Leviasynthmulti`) and backups (`.Leviasynthbackup`) aren't covered yet.

**Conventions**
- All multi-byte values are **little-endian**. Patch fields are **signed 16-bit words** unless noted.
- Offsets are from the start of the patch (§2 onwards) or the file (§1), in hex.
- "w*n*" is word *n* of a block, at byte offset 2·*n* in that block.
- Confidence: **✓** confirmed on hardware or by several independent checks · **~** strong inference · **?** guess.
- [VALUES.md](VALUES.md) covers how raw numbers turn into what the screen shows, and [ENUMS.md](ENUMS.md) has the lists.

---

## 1. Bank container ✓

| Offset | Size | Field |
|---|---|---|
| 0x00 | 16 | magic `"LEVIASINGLEBANK\0"` |
| 0x10 | 4 | 0 |
| 0x14 | 1 | 1 in ASM's factory packs, 0 in banks saved by users |
| 0x15 | u32 | number of patches *n* (0 for an empty bank, 128 in a full factory bank) |
| 0x19 | u32 | base offset of patch data (= 0x1D + 12·*n*) |
| 0x1D | 12·*n* | index entries: `u32 slot`, `u32 offset` (from base), `u32 size` |

A single-patch export is the same container with *n* = 1.

Each patch is a fixed **5120-byte body** (§2–§11), optionally followed by an **extension chunk** (§12). Patches saved by firmware 1.2.x are 5542 bytes (5120 + 422). Older factory patches are mostly exactly 5120, with a few larger ones that carry sequencer data.

---

## 2. Patch header (0x000–0x0AF)

| Offset | Field | |
|---|---|---|
| 0x00 | u16 format/build stamp. 0x0078 on 1.2.x saves; varies (0x14xx–0x1Bxx) on older factory patches. Not a checksum | ~ |
| 0x02 | u16 storage location = bank·128 + slot | ✓ |
| 0x04 | name, 20 bytes, NUL-padded | ✓ |
| 0x18 | author, 20 bytes | ✓ |
| 0x2C | category, 20 bytes of text (`Pad`, `Keys`, `Bass Lead`, …) | ✓ |
| 0x41 | byte 1–32, probably the patch colour (the Hydrasynth stores colour 1–32 in its header) | ~ |
| 0x42 | `"FM"`, in every patch seen | ~ |
| 0x46 | Polyphony ([ENUMS](ENUMS.md#polyphony)) | ✓ |
| 0x48 | Voice Limit 1–16 (Poly modes) | ✓ |
| 0x4A | Density 1–16 (Unison modes) | ✓ |
| 0x4C | Unison Detune 0–127 | ✓ |
| 0x4E | Panner ([ENUMS](ENUMS.md#panner)) | ✓ |
| 0x50 | Panner Width 0–127 | ✓ |
| 0x52 | Pitch Bend range 0–24 | ✓ |
| 0x54 | Vintage Digital 0/1 (the only switch left after T12c) | ✓ |
| 0x56 | Osc Stereo 0/1 | ✓ |
| 0x58 | Osc Pan 0 Carrier Only, 1 Mod Only, 2 Both | ✓ |
| 0x5A | Carrier Detune, 64 = 0 cents (±20) | ✓ |
| 0x5C | Vibrato Amount ×10 (0–120 = 0.0–12.0) | ✓ |
| 0x5E | Vibrato Rate, unsynced (Hydrasynth table t44, 0.30–10.00 Hz) | ~ |
| 0x60 | Vibrato Rate, synced (1/4, 1/8, 1/16, …; Hydrasynth list) | ✓ |
| 0x62 | Vibrato BPM 0/1 | ✓ |
| 0x64 | Vibrato Wave 0 Sine, 1 Triangle, 2 Square, 3 S&H, 4 Noise | ✓ |
| 0x66 | Glide (0 Off, 3 = "Gliss(Time)"; others unconfirmed) | ~ |
| 0x68 | Glide Time 0–127 | ✓ |
| 0x6A | Glide Curve, 64 = Linear (84 = Log 20) | ✓ |
| 0x6C | Glide Legato 0/1 | ✓ |
| 0x6E | Bit Depth (0 Off, 1 16, 2 12, 3 10, 4 9, 5 8 … 11 2) | ✓ |
| 0x70 | Snap 0/1, on by default | ✓ |
| 0x72 | Analog Feel 0–127 | ✓ |
| 0x74 | Panner Mode 0 Sequential (default), 1 Reset | ✓ |
| 0x76 | Random Phase 0/1 | ✓ |
| 0x78 | Key Lock 1–12 = C … B | ✓ |
| 0x7A | Scale: 0 Custom, 1 Chromatic, then the manual's preset scales (7 = Lydian), then microtunings | ✓ |
| 0x7C | Sustain Pedal 0 Sustain, 1 Sostenuto, 2 Mod Only | ✓ |
| 0x8E | 16 × VoiceMod offsets, one per voice (128 = 0) | ~ |

---

## 3. Oscillators: 8 × 112 bytes at 0x0B0 ✓ layout

Oscillator *k* (1–8) starts at `0x0B0 + 112·(k−1)`: 56 words.

| w | Field | | w | Field | |
|---|---|---|---|---|---|
| 0 | waveform 0–322 ([ENUMS](ENUMS.md#waveforms)) | ✓ | 28–30 | (part of the BPM-sync group) | ? |
| 1 | invert waveform 0/1 | ✓ | 31 | Velocity ±64 | ✓ |
| 2 | ratio knob position ([VALUES](VALUES.md#oscillator-ratio)) | ✓ | 32 | attack curve | ✓ |
| 3 | semitone −36…+36 | ✓ | 33 | decay curve | ✓ |
| 4 | frequency, whole Hz 0–10000 | ✓ | 34 | envelope quantize 0–8 | ~ |
| 5 | frequency, hundredths 0–99 | ✓ | 35 | release curve | ✓ |
| 6 | feedback, 512 = 0% | ✓ | 36 / 37 / 38 | legato / reset / freerun | ~ |
| 7 | ENV Level ±128 | ✓ | 39 | envelope loop 0 = Off, 2–49, 50 = Inf | ~ |
| 8 | Initial Level 0–128 | ✓ | 40 | ENV Source 0 Self, 1–3 Env 1–3 | ✓ |
| 9 | PolyAT ±64 | ✓ | 41 | Pan ±64 (only used with Osc Stereo on) | ✓ |
| 10 | pitch mode 0 Semitone, 1 Ratio, 2 Frequency | ✓ | 42 | velocity curve | ~ |
| 11 | Direct Out 0/1 | ✓ | 43 | Velocity > ENV ±64 | ~ |
| 12 | phase 0–360° | ✓ | 44 | stage loop 1 Dly>Atk, 2 Dly>Hold, 3 Dly>Dec | ~ |
| 13 | ratio fine, ×100 (−5000…10000 = −50.00…+100.00) | ✓ | 45–48 | trigger sources 1–4 ([ENUMS](ENUMS.md#envelope-trigger-sources)) | ~ |
| 14 | cents −50…+50 | ✓ | 49 | always 0 | |
| 15 | keytrack, 200 = 0% (300 = 100%) | ✓ | 50 | keyscale breakpoint, MIDI note (60 = C4) | ✓ |
| 16, 17 | unknown 0/1 (rarely set) | ? | 51 | keyscale lower depth 0–1024 = 0–100% | ✓ |
| 18 | attack | ✓ | 52 / 53 | keyscale lower / upper curve | ✓ |
| 19 | decay | ✓ | 54 | keyscale upper depth | ✓ |
| 20 | sustain 0–128 | ✓ | 55 | **Mode** 0 PM, 1 FM, 2 PWM, 3 HTE Sync, 4 PD Square, 5 PD Saw, 6 PD Saw Pulse | ✓ |
| 21 | release | ✓ | | | |
| 22 | delay (0–127 table) | ~ | | | |
| 23 | hold | ~ | | | |
| 24 | Speed Mode? (rarely set) | ? | | | |
| 25 | BPM Sync 0/1. When on, the time words hold a division index | ~ | | | |
| 26–27 | (BPM-sync related, usually 0) | ? | | | |

The pitch shown depends on w10: Semitone → w3 st + w14 ct; Ratio → w2 + w13; Frequency → w4.w5 Hz.

---

## 4. Algorithm (0x430–0x4C3)

| Offset | Field | |
|---|---|---|
| 0x430 | algorithm number 1–144 (preset algorithms) | ✓ |
| 0x432 | morph position (0–700?) | ? |
| 0x434 | 8 morph-list slots: 0 = Off, 1 = Silence, *n* = algorithm *n*−1 | ~ |
| 0x444 | custom routing grid, 8×8 words | ✓ |

**Custom grid:** the cell at `0x444 + 2·(8·row + col)` is 1 when **oscillator (8 − row) modulates oscillator (col + 1)**. Row 0 is Osc 8 as the modulator, and column 0 is Osc 1 as the carrier. There's no separate "custom" flag: any non-zero cell means the patch uses a custom algorithm. Direct Out is per oscillator (§3 w11), not part of the grid.

---

## 5. Filters and VCA (0x4C4–0x4FB)

| Offset | Field | |
|---|---|---|
| 0x4C4 | digital filter type 0–17 ([ENUMS](ENUMS.md#digital-filter-types)) | ✓ |
| 0x4C6 | digital cutoff 0–128 | ~ |
| 0x4C8, 0x4CA | digital resonance and morph (which is which is unconfirmed) | ? |
| 0x4CC | ENV 1 Amt ±64 | ~ |
| 0x4CE | Velocity > ENV ±64 | ~ |
| 0x4D0 | PolyAT ±64 | ~ |
| 0x4D2 | keytrack (512 = 0%, 768 = 100%) | ~ |
| 0x4D4 | drive 0–128 (only on non-SEM, non-Vowel types) | ~ |
| 0x4D6 | drive position 0 Pre, 1 Post | ~ |
| 0x4D8 | vowel order 0–7 | ✓ |
| 0x4DA | LFO 1 Amt ±64 | ~ |
| 0x4DC | digital filter level 0–128 (64 = unity). Also shown on the VCA page | ✓ |
| 0x4DE | analog pre-drive 0–128 (default 16.0) | ✓ |
| 0x4E0 | analog cutoff 0–128 | ✓ |
| 0x4E2 | analog resonance 0–128 | ~ |
| 0x4E4 | ENV 2 Amt ±64 | ~ |
| 0x4E6 | Velocity > ENV ±64 | ~ |
| 0x4E8 | PolyAT ±64 | ~ |
| 0x4EA | analog keytrack (512 = 0%, 768 = 100%, the default) | ✓ |
| 0x4EC | LFO 2 Amt ±64 | ~ |
| 0x4EE | VCA: OSCs Level 0–128 | ✓ |
| 0x4F0 | VCA: Velocity > ENV ±64 | ✓ |
| 0x4F2 | VCA: PolyAT ±64 | ✓ |
| 0x4F4 | VCA: LFO 3 Amt ±64 | ✓ |
| 0x4F6 | VCA Level 0–128 | ✓ |
| 0x4F8 | VCA Initial Level 0–128 | ✓ |
| 0x4FA | Patch Level 0–128 | ✓ |

---

## 6. Effects (0x4FC–0x53D)

### Pre-FX at 0x4FC, Post-FX at 0x52C ✓

| Word | Field |
|---|---|
| +0 | type 0–9 ([ENUMS](ENUMS.md#fx-types)) |
| +2 | preset (knob 2), 0-based |
| +4 … +12 | 5 parameters: knobs 3–7 for the selected type ([VALUES](VALUES.md#fx-parameters)) |
| +14 | unknown (usually 0) |
| +16 | Dry/Wet 0–1024 = 0–100% |

### Delay at 0x50E ✓

| Offset | Field |
|---|---|
| 0x50E | type ([ENUMS](ENUMS.md#delay-types)) |
| 0x510 | BPM Sync 0/1 |
| 0x512 | time (unsynced) |
| 0x514 | feedback 0–128 |
| 0x516 | feedback tone 0–128 |
| 0x518 | wet tone ±64 |
| 0x51A | synced division 0–20 |
| 0x51C | Dry/Wet |

### Reverb at 0x51E ✓

| Offset | Field |
|---|---|
| 0x51E | type ([ENUMS](ENUMS.md#reverb-types)) |
| 0x520 | time |
| 0x522 | tone ±64 |
| 0x524 | hi damp 0–128 |
| 0x526 | lo damp 0–128 |
| 0x528 | pre-delay |
| 0x52A | Dry/Wet |

The delay and reverb field orders match the Hydrasynth's, not the knob order in the manual.

0x53E–0x54F: 9 words, values 0–124, purpose unknown. 0x550–0x56D: near-constant (`1 4 0 0 0 1 1 1 0 …`), unknown.

---

## 7. Envelopes 1–5: 5 × 58 bytes at 0x56E ✓ layout

Envelope *k* starts at `0x56E + 58·(k−1)`: 29 words. ENV 1 is pre-wired to the digital filter, ENV 2 to the analog filter and ENV 3 to the VCA.

| w | Field | | w | Field | |
|---|---|---|---|---|---|
| 0 | attack | ✓ | 14 | attack curve | ✓ |
| 1 | decay | ✓ | 15 | decay curve | ✓ |
| 2 | sustain 0–128 | ✓ | 16 | quantize 0–8 | ~ |
| 3 | release | ✓ | 17 | release curve | ✓ |
| 4 | BPM Sync 0/1 (Hydrasynth position) | ~ | 18 / 19 / 20 | legato / reset / freerun | ~ |
| 5 | delay (0–127 table) | ~ | 21 | loop 0 Off … 50 Inf | ~ |
| 6 | hold | ~ | 22 | velocity curve | ~ |
| 7 | Speed Mode? (rarely set) | ? | 23 | Velocity > ENV ±64 | ~ |
| 8 | level 0–128 | ✓ | 24 | stage loop 1–3 | ~ |
| 9–13 | usually 0 (BPM-sync related?) | ? | 25–28 | trigger sources 1–4 | ~ |

The oscillator envelopes in §3 hold the same set of fields, in a slightly different order.

---

## 8. LFOs 1–5: 5 × 164 bytes at 0x690 ✓

LFO *k* starts at `0x690 + 164·(k−1)`: 82 words. LFO 1 is pre-wired to the digital filter, LFO 2 to the analog filter and LFO 3 to the VCA.

| w | Field | |
|---|---|---|
| 0 | wave 0–10 ([ENUMS](ENUMS.md#lfo-waves)) | ✓ |
| 1 | rate ([VALUES](VALUES.md#lfo-rate)) | ✓ |
| 2 | BPM Sync 0/1 (by elimination; the Hydrasynth has it here) | ~ |
| 3 | trig sync 0 Poly, 1 Single, 2 Off | ✓ |
| 4 | Speed Mode 0 Slow, 1 Fast | ✓ |
| 5 | delay (0–127 table) | ~ |
| 6 | fade-in (0–127 table) | ~ |
| 7 | quantize 0–8 | ~ |
| 8 | phase 0–360° | ✓ |
| 9 | phase stagger | ~ |
| 10 | level 0–128 | ✓ |
| 11–13 | BPM-sync settings (w11 default 20) | ? |
| 14 | steps 2–64 | ✓ |
| 15 | smooth 0–127 | ✓ |
| 16 | one-shot 0 Off, 1 On, 2 Step | ✓ |
| 17 | semi lock 0/1 | ~ |
| 18–81 | 64 step values, ±64 (512 = 0) | ✓ |

---

## 9. Arpeggiator and tempo (0x9C4–0xA17)

| Offset | Field | |
|---|---|---|
| 0x9C4 | tempo ×10 (300–2400 = 30.0–240.0 BPM) | ✓ |
| 0x9C6 | division ([ENUMS](ENUMS.md#arp-divisions)) | ✓ |
| 0x9C8 | swing 50–75 % | ✓ |
| 0x9CA | gate 5–150 % | ✓ |
| 0x9CC | octave mode | ~ |
| 0x9CE | octave range 1–6 | ✓ |
| 0x9D0 | mode ([ENUMS](ENUMS.md#arp-modes)) | ✓ |
| 0x9D2 | length | ~ |
| 0x9D4 | tap trig? | ? |
| 0x9D6 | phrase | ~ |
| 0x9D8 | ratchet | ~ |
| 0x9DA | chance | ~ |
| 0x9E0, 0x9E2 | arp on / latch? | ? |

Some synths have a global tempo lock: the screen may then show the system tempo instead of the one stored in the patch.

---

## 10. Mod matrix: 32 routes ✓

| Offset | Field |
|---|---|
| 0xA18 | 32 × depth, ±128 (512 = 0) |
| 0xA58 | 32 × source ([ENUMS](ENUMS.md#mod-sources)) |
| 0xA98 | 32 × destination ([ENUMS](ENUMS.md#mod-destinations)) |

Route *i* (1–32) is entry *i*−1 in each array. An empty route has source 0, destination 0 and depth 512.

---

## 11. Macros: 8 macros × 8 assignments ✓

| Offset | Field | |
|---|---|---|
| 0xAD8 | 64 × depth ±128 | ✓ |
| 0xB58 | 64 × destination (same list as the mod matrix) | ✓ |
| 0xBD8 | 64 × button value (512 default) | ~ |
| 0xC58 | 8 × knob position 0–1024 | ~ |
| 0xC68 | 8 words, unknown (0) | ? |
| 0xC78 | 8 × name, 10 bytes each, NUL-terminated (`"Macro 1"` …) | ✓ |
| 0xCC8 | small signed value −3…2, unknown | ? |
| 0xCCA | 4 words, always 512 | |
| 0xCD2–0x13FF | always zero | |

Assignment *j* (0–7) of macro *m* (0–7) is entry `8·m + j` in each 64-entry array.

---

## 12. Extension chunk (byte 5120 to the end of the patch) ~

Holds sequencer and arpeggiator data. Present on every 1.2.x save (422 bytes by default) and on factory patches that carry sequences.

```
u32   chunk length (= patch size − 5120)
u16   12          header size
u16   copy of patch word 0x00
char  "ASM\0"
...   records: u16 length, u16 type, payload
```

Record types seen: 0x10, 0x12, 0x16, 0x1A, 0x2A, 0x30. Sequence patches carry 22-byte type-0x10 records that look like notes. Otherwise this is undecoded.
