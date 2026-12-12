# ASM Leviasynth file formats

> **Work in progress.** Incomplete, and fields marked ~ or ? may be wrong. See the [README](README.md).

Covers ASM Leviasynth single-bank files (`.Leviasynth`), Multi banks (`.Leviasynthmulti`, §13) and backups (`.Leviasynthbackup`, §14), as written by ASM Manager and ASM Leviasynth Desktop firmware 1.2.x.

ASM's Leviasynth SysEx Specification (revision 1.2, 2 December 2026) gives the same 5120-byte patch layout as a C structure. It agrees with every offset here, and its field names are used below for the few words that are constant in every saved patch, marked "(spec)". See [SysEx spec](METHOD.md#asms-sysex-specification).

**Conventions**
- All multi-byte values are **little-endian**. Patch fields are **signed 16-bit words** unless noted.
- Offsets are from the start of the patch (§2 onwards) or the file (§1), in hex.
- "w*n*" is word *n* of a block, at byte offset 2·*n* in that block.
- Confidence: **✓** confirmed on hardware or by several independent checks · **~** strong inference · **?** guess. No mark: constant in every patch seen (not a setting).
- **Ranges are what the screen shows.** Three scalings cover almost every field that differs in storage: **0–128** is stored 0–1024 (÷ 8), **±64** is stored 0–1024 with 512 = 0 (÷ 8), and **±128** is stored 0–1024 with 512 = 0 (÷ 4). Everything else (0–127, 1–16, 0–24, list codes) is stored as shown, and fields with their own rule say so (`64 = 0`, `×10`, a table). [VALUES.md](VALUES.md) has the details.
- **Speed Mode polarity differs:** envelopes store 0 = Fast, 1 = Slow; LFOs store 0 = Slow, 1 = Fast.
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

A single-patch export is the same container with *n* = 1, base 0x29 and slot 0.

The index `slot` is where the patch sits in this file; the patch's own location word (§2, 0x02) keeps the bank and slot it was saved from. A single-patch export, for example, has index slot 0 but keeps the location it was saved from (say 0x0206).

**Writing banks:** there is no checksum anywhere. Re-encoding a bank from this layout reproduces it byte for byte, as long as the byte at 0x14 is kept, and files written this way load on the synth (see [VERIFICATION.md](VERIFICATION.md#writing-files)).

Each patch is a fixed **5120-byte body** (§2–§11), optionally followed by an **extension chunk** (§12). Patches saved by firmware 1.2.x are 5542 bytes (5120 + 422). Older factory patches are mostly exactly 5120, with a few larger ones that carry sequencer data.

---

## 2. Patch header (0x000–0x0AD)

| Offset | Field | |
|---|---|---|
| 0x00 | u16 system version (spec: SysVer). 0x0078 on 1.2.x saves; varies (0x14xx–0x1Bxx) on older factory patches. Not a checksum | ✓ (spec) |
| 0x02 | u16 storage location = bank·128 + slot | ✓ |
| 0x04 | name, 20 bytes, NUL-padded | ✓ |
| 0x18 | author, 20 bytes | ✓ |
| 0x2C | category, 20 bytes of text (`Pad`, `Keys`, `Bass Lead`, …) | ✓ |
| 0x40 | favourite flag, 1 = favourite (spec). 0 in every patch seen | ~ (spec) |
| 0x41 | patch colour 1–32 (INIT 16) | ✓ |
| 0x42 | patch type, 2 bytes: `"FM"` in every patch seen | ✓ (spec) |
| 0x44 | a patch tempo word (spec: Tempo), separate from the arp tempo at 0x9C4. 0 in every patch seen; copy as read | ~ (spec) |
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
| 0x5E | Vibrato Rate, unsynced, 0–127 = 0.10–10.00 Hz ([VALUES](VALUES.md#vibrato-rate-unsynced-)) | ✓ |
| 0x60 | Vibrato Rate, synced ([ENUMS](ENUMS.md#vibrato-sync); 1 = 1/8) | ✓ |
| 0x62 | Vibrato BPM 0/1 | ✓ |
| 0x64 | Vibrato Wave 0 Sine, 1 Triangle, 2 Square, 3 S&H, 4 Noise | ✓ |
| 0x66 | Glide: 0 Off, 1 Glide(Time), 2 Glide(Distance), 3 Gliss(Time), 4 Gliss(Distance) | ✓ |
| 0x68 | Glide Time 0–127 | ✓ |
| 0x6A | Glide Curve, 64 = Linear (84 = Log 20) | ✓ |
| 0x6C | Glide Legato 0/1 | ✓ |
| 0x6E | Bit Depth ([ENUMS](ENUMS.md#bit-depth)) | ✓ |
| 0x70 | Snap 0/1, on by default | ✓ |
| 0x72 | Analog Feel 0–127 | ✓ |
| 0x74 | Panner Mode 0 Sequential (default), 1 Reset | ✓ |
| 0x76 | Random Phase 0/1 | ✓ |
| 0x78 | Key Lock 1–12 = C … B | ✓ |
| 0x7A | Scale: 0 Custom, 1 Chromatic, 2–38 the manual's preset scales (7 = Lydian), 39–70 the 32 microtuning slots. The screen shows the slot's tuning name: "Micro #n" for an unnamed slot (39 = Micro #1, 50 = Micro #12), or the tuning's own name (on one synth 55 = Diaphonic 12 tone, 70 = W.Carlos Harmonic) | ✓ |
| 0x7C | Sustain Pedal 0 Sustain, 1 Sostenuto, 2 Mod Only | ✓ |
| 0x7E | Scale Key (spec: ScaleKey). 0 in every patch seen | ~ (spec) |
| 0x80 | 7 × scale edit notes 2–8 (spec: ScaleEditNote2–8), like the ribbon's scale notes at 0x560. 0 in every patch seen | ~ (spec) |
| 0x8E | 16 × VoiceMod offsets, one per voice (128 = 0) | ✓ |
| 0xAE | Osc 1 block starts here (§3) | ✓ |

---

## 3. Oscillators: 8 × 112 bytes at 0x0AE ✓ layout

Oscillator *k* (1–8) starts at `0x0AE + 112·(k−1)`: 56 words, beginning with its **Mode**. The last block ends at 0x42E, where the algorithm section starts (§4).

| w | Field | | w | Field | |
|---|---|---|---|---|---|
| 0 | **Mode** 0 PM, 1 FM, 2 PWM, 3 HTE Sync, 4 PD Square, 5 PD Saw, 6 PD Saw Pulse. Osc 1's is only used in Custom algorithm mode | ✓ | 29–31 | synced release, delay, hold | ✓ |
| 1 | waveform 0–322 ([ENUMS](ENUMS.md#waveforms)) | ✓ | 32 | Velocity ±64 (read off the screen; the spec calls this word EnvLevel) | ✓ |
| 2 | invert waveform 0/1 | ✓ | 33 | attack curve | ✓ |
| 3 | ratio knob position ([VALUES](VALUES.md#oscillator-ratio-)) | ✓ | 34 | decay curve | ✓ |
| 4 | semitone −36…+36 | ✓ | 35 | envelope quantize 0–8 ([ENUMS](ENUMS.md#envelope--lfo-quantize)) | ✓ |
| 5 | frequency, whole Hz 0–10000 | ✓ | 36 | release curve | ✓ |
| 6 | frequency, hundredths 0–99 | ✓ | 37 / 38 / 39 | legato / reset / freerun 0/1 | ✓ |
| 7 | feedback, 512 = 0% | ✓ | 40 | envelope loop: 0 Off, *n* = *n*+1 loops, 50 Inf | ✓ |
| 8 | ENV Level ±128 | ✓ | 41 | ENV Source 0 Self, 1–3 Env 1–3 | ✓ |
| 9 | Initial Level 0–128: a constant level that adds to the envelope's (w8) | ✓ | 42 | Pan ±64 (only used with Osc Stereo on) | ✓ |
| 10 | PolyAT ±64 | ✓ | 43 | velocity curve, 64 = Linear | ✓ |
| 11 | pitch mode 0 Semitone, 1 Ratio, 2 Frequency | ✓ | 44 | Velocity > ENV ±64, 512 = 0 | ✓ |
| 12 | Direct Out 0/1 | ✓ | 45 | stage loop 1 Dly>Atk, 2 Dly>Hold, 3 Dly>Dec (INIT 3) | ✓ |
| 13 | phase 0–360° | ✓ | 46–49 | trigger sources 1–4 ([ENUMS](ENUMS.md#envelope-trigger-sources)) | ✓ |
| 14 | ratio fine, ×100 (−5000…10000 = −50.00…+100.00), a **percentage** of the ratio: 2.00:50.00 plays at 3× | ✓ | 50 | tap trigger (spec: TapTrigger). 0 in every patch seen | ~ (spec) |
| 15 | cents −50…+50 | ✓ | 51 | keyscale breakpoint, MIDI note (60 = C4) | ✓ |
| 16 | keytrack, 200 = 0% (300 = 100%) | ✓ | 52 | keyscale Lower Scale 0–1024 = 0–100%. **100 % (INIT) = no scaling**, 0 % = the most | ✓ |
| 17 / 18 | Solo / Mute 0/1 (saved with the patch) | ✓ | 53 / 54 | keyscale lower / upper curve, 64 = Linear | ✓ |
| 19 | attack | ✓ | 55 | keyscale Upper Scale, as Lower Scale (100 % = no scaling) | ✓ |
| 20 | decay | ✓ | | | |
| 21 | sustain 0–128 | ✓ | | | |
| 22 | release | ✓ | | | |
| 23 | delay 0–127 (Fast: table t13) | ✓ | | | |
| 24 | hold (Fast: table t9) | ✓ | | | |
| 25 | Speed Mode 0 Fast, 1 Slow (Slow uses its own time lists, VALUES.md) | ✓ | | | |
| 26 | BPM Sync 0/1. When on, the synced words w27–w31 are used; the time words keep their values | ✓ | | | |
| 27–28 | synced attack, decay (Hydrasynth table t10; same order as the envelopes' w9–w13) | ✓ | | | |

How these levels sound (linear loudness, squared modulation depth) is in [VALUES.md](VALUES.md#oscillator-behaviour-measured-from-recordings).

The pitch shown depends on w11: Semitone → w4 st + w15 ct; Ratio → w3 + w14; Frequency → w5.w6 Hz.

> Earlier versions of these notes started the block at 0x0B0, which put each oscillator's Mode at the end of the *previous* block. The fix came from test patch K1 (see VERIFICATION.md).

---

## 4. Algorithm (0x42E–0x4C3)

| Offset | Field | |
|---|---|---|
| 0x42E | **Algorithm mode** 0 Single, 1 Morph, 2 Custom | ✓ |
| 0x430 | algorithm number 1–144 (preset algorithms) | ✓ |
| 0x432 | morph position: 0–1024 = 1.00–8.00 (2.50 = 220) | ✓ |
| 0x434 | 8 morph-list slots: 0 = Off, 1 = Silence, *n* = algorithm *n*−1 | ✓ |
| 0x444 | custom routing grid, 8×8 words | ✓ |

**Custom grid:** the cell at `0x444 + 2·(8·row + col)` is 1 when **oscillator (8 − row) modulates oscillator (col + 1)**. Row 0 is Osc 8 as the modulator, and column 0 is Osc 1 as the carrier. The grid can hold leftover cells when the mode isn't Custom, so check the mode word (0x42E = 2), not the grid. Direct Out is per oscillator (§3 w12), not part of the grid.

---

## 5. Filters and VCA (0x4C4–0x4FB)

| Offset | Field | |
|---|---|---|
| 0x4C4 | digital filter type 0–17 ([ENUMS](ENUMS.md#digital-filter-types)) | ✓ |
| 0x4C6 | digital morph 0–128 (SEM and Vowel types; INIT 128) | ✓ |
| 0x4C8 | digital cutoff 0–128 (INIT 0) | ✓ |
| 0x4CA | digital resonance 0–128 | ✓ |
| 0x4CC | ENV 1 Amt ±64 | ✓ |
| 0x4CE | Velocity > ENV ±64 | ✓ |
| 0x4D0 | LFO 1 Amt ±64 | ✓ |
| 0x4D2 | keytrack (512 = 0%, 768 = 100%) | ✓ |
| 0x4D4 | drive 0–128 (only on non-SEM, non-Vowel types) | ✓ |
| 0x4D6 | drive position 0 Pre, 1 Post | ✓ |
| 0x4D8 | vowel order 0–7 | ✓ |
| 0x4DA | PolyAT ±64 | ✓ |
| 0x4DC | digital filter level 0–128 (64 = unity). Also shown on the VCA page | ✓ |
| 0x4DE | analog pre-drive 0–128 (default 16.0) | ✓ |
| 0x4E0 | analog cutoff 0–128 | ✓ |
| 0x4E2 | analog resonance 0–128 | ✓ |
| 0x4E4 | ENV 2 Amt ±64 | ✓ |
| 0x4E6 | Velocity > ENV ±64 | ✓ |
| 0x4E8 | LFO 2 Amt ±64 | ✓ |
| 0x4EA | analog keytrack (512 = 0%, 768 = 100%, the default) | ✓ |
| 0x4EC | PolyAT ±64 | ✓ |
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
| +14 | Compressor Sidechain ([ENUMS](ENUMS.md#fx-sidechain)); only shown for the Compressor, reset to 0 when the type changes |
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

### Macro name presets ✓ and ribbon ✓ layout (0x53E–0x56D)

The macro name presets are checked on the synth (below). The ribbon block was first placed from the Hydrasynth's patch layout, which has the same two blocks right after Post-FX, and the values across about 4,700 patches fit it. The [SysEx spec](METHOD.md#asms-sysex-specification) lists the same sixteen ribbon words in the same order, so the layout is settled; the value meanings (the mode list, the +4 octave offset) still need a keyboard Leviasynth. The Desktop has no ribbon, so the ribbon words stay at their defaults in patches made on one; see the README's [Help wanted](README.md#help-wanted).

| Offset | Field | |
|---|---|---|
| 0x53E | 8 × macro name preset: the macro's Name page: 0 = Custom Name (typed), otherwise the preset name picked from the list, numbered from 1 (1 = 2nd … 3 = 4th, 7 = Air, 10 = Attack, 94 = Reverb, 124 = Wow; [ENUMS](ENUMS.md#macro-name-presets)). The name text at 0xC78 is stored too | ✓ |
| 0x54E | Ribbon Mode 0 Pitch Bend, 1 Theremin, 2 Mod Only ([ENUMS](ENUMS.md#ribbon-mode)). 2 in 39 patches, and 27 of those use Ribbon Abs as a mod source, against 6 of the other 4,691 | ~ |
| 0x550 | Theremin Keyspan (INIT 1) | ~ |
| 0x552 | Theremin Octave Shift (INIT 4, likely 0 with a +4 offset) | ~ |
| 0x554 | Ribbon Mod Hold 0/1 (1 in most Mod Only patches) | ~ |
| 0x556 | Theremin Quantize (INIT 0) | ~ |
| 0x558 | Theremin Glide (INIT 0; 28 in a patch named "Fake Theremin") | ~ |
| 0x55A | Theremin Wheel Volume (INIT 1) | ~ |
| 0x55C | Ribbon Scale Key Lock 1–12 = C … B (INIT 1) | ~ |
| 0x55E | Ribbon Scale, as 0x7A (INIT 1 = Chromatic) | ~ |
| 0x560 | 7 × Ribbon Scale Note 2–8 (0 = Off) | ~ |

Copy these as read unless you know what a keyboard Leviasynth stores.

---

## 7. Envelopes 1–5: 5 × 58 bytes at 0x56E ✓ layout

Envelope *k* starts at `0x56E + 58·(k−1)`: 29 words. ENV 1 is pre-wired to the digital filter, ENV 2 to the analog filter and ENV 3 to the VCA.

| w | Field | | w | Field | |
|---|---|---|---|---|---|
| 0 | attack | ✓ | 14 | attack curve | ✓ |
| 1 | decay | ✓ | 15 | decay curve | ✓ |
| 2 | sustain 0–128 | ✓ | 16 | quantize 0–8 | ✓ |
| 3 | release | ✓ | 17 | release curve | ✓ |
| 4 | BPM Sync 0/1 | ✓ | 18 / 19 / 20 | legato / reset / freerun 0/1 | ✓ |
| 5 | delay 0–127 (Fast: table t13) | ✓ | 21 | loop: 0 Off, *n* = *n*+1, 50 Inf | ✓ |
| 6 | hold (Fast: table t9) | ✓ | 22 | velocity curve, 64 = Linear | ✓ |
| 7 | Speed Mode 0 Fast, 1 Slow (Slow uses the lists in VALUES.md) | ✓ | 23 | Velocity > ENV ±64 | ✓ |
| 8 | level 0–128 | ✓ | 24 | stage loop 1 Dly>Atk, 2 Dly>Hold, 3 Dly>Dec | ✓ |
| 9–13 | synced attack, decay, release, delay, hold (table t10), used when BPM Sync is on | ✓ | 25–28 | trigger sources 1–4 | ✓ |

Unlike the Hydrasynth, which reuses the time words, the Leviasynth keeps synced divisions in separate words, so the unsynced times survive switching BPM Sync on and off.

The oscillator envelopes in §3 hold the same set of fields, in a slightly different order.

---

## 8. LFOs 1–5: 5 × 164 bytes at 0x690 ✓

LFO *k* starts at `0x690 + 164·(k−1)`: 82 words. LFO 1 is pre-wired to the digital filter, LFO 2 to the analog filter and LFO 3 to the VCA.

| w | Field | |
|---|---|---|
| 0 | wave 0–10 ([ENUMS](ENUMS.md#lfo-waves)) | ✓ |
| 1 | rate ([VALUES](VALUES.md#lfo-rate)) | ✓ |
| 2 | BPM Sync 0/1 | ✓ |
| 3 | trig sync 0 Poly, 1 Single, 2 Off | ✓ |
| 4 | Speed Mode 0 Slow, 1 Fast | ✓ |
| 5 | delay 0–127, Hydrasynth table t13 (raw 1 showed 2 ms) | ✓ |
| 6 | fade-in 0–127, 100 ms per step | ✓ |
| 7 | quantize 0–8 | ✓ |
| 8 | phase 0–360° | ✓ |
| 9 | phase stagger 0–360° | ✓ |
| 10 | level 0–128 | ✓ |
| 11 | synced rate ([VALUES](VALUES.md#lfo-rate)); INIT 20 = 1/1 | ✓ |
| 12–13 | synced delay, synced fade-in ([VALUES](VALUES.md#lfo-rate)) | ✓ |
| 14 | steps 2–64 | ✓ |
| 15 | smooth 0–127 | ✓ |
| 16 | one-shot 0 Off, 1 On, 2 Step | ✓ |
| 17 | semi lock 0/1 | ✓ |
| 18–81 | 64 step values, ±64 (512 = 0) | ✓ |

---

## 9. Arpeggiator, tempo and pads (0x9C4–0x9EF)

| Offset | Field | |
|---|---|---|
| 0x9C4 | tempo ×10 (300–2400 = 30.0–240.0 BPM) | ✓ |
| 0x9C6 | division ([ENUMS](ENUMS.md#arp-divisions)) | ✓ |
| 0x9C8 | swing 50–75 % | ✓ |
| 0x9CA | gate 5–150 % | ✓ |
| 0x9CC | octave mode ([ENUMS](ENUMS.md#arp-octave-modes)) | ✓ |
| 0x9CE | octave range 1–6 | ✓ |
| 0x9D0 | mode ([ENUMS](ENUMS.md#arp-modes)) | ✓ |
| 0x9D2 | length (0 Default, 1–32) | ✓ |
| 0x9D4 | Tap Rhythm 0/1 | ✓ |
| 0x9D6 | phrase 1–128: the factory phrases, then the user phrases, with 128 = U64 (so U1 = 65 if there are 64 factory phrases) | ✓ |
| 0x9D8 | ratchet 0–127, shown as stored | ✓ |
| 0x9DA | chance 0–100 % | ✓ |
| 0x9DC | Step Offset −64…+64 | ✓ |
| 0x9DE | Entropy Shuffle: 0 Off, then V1.01–1.20 … V4.01–4.20 (1–80), V5.01–5.05 … V8.01–8.05 (81–100); V2.03 = 23 | ✓ |
| 0x9E0 / 0x9E2 | Arp On / Latch | ✓ |
| 0x9E4 | Arp Clock Lock 0/1 (INIT 1 = On) | ✓ |
| 0x9E6 | reserved: 0 in every patch seen; a probe at 1 and 3 showed nowhere, and the pad Play / Step Seq button isn't saved here (or anywhere in the patch). Copy as read | |
| 0x9E8 | Pad Play Mode 0 Chromatic Piano, 1 Chromatic Scale, 2 Scale Only ([ENUMS](ENUMS.md#pad-play-mode)) | ✓ |
| 0x9EA | Pad Key 0 = C … 11 = B | ✓ |
| 0x9EC | Pad Scale: the Scale list (0x7A) without Custom and Chromatic, so code + 2 is the 0x7A code (INIT 15 = Dorian, 11 = Whole Tone, 13 = Half Diminished) | ✓ |
| 0x9EE | Pad Offset, shown as stored (INIT 0; −10 and −5 in two factory drum kits) | ✓ |

When the synth runs on its global tempo, the screen shows that tempo rather than the patch's, and saving stores the tempo the synth was running at (a test patch saved at a global 129.7 BPM stored 1297).

### Chord (0x9F0–0xA17) ✓

| Offset | Field | |
|---|---|---|
| 0x9F0 | Random Velocity 0–127 | ✓ |
| 0x9F2 | Flam, ms (0–200) | ✓ |
| 0x9F4 | Chord button 0/1 (lit when saved) | ✓ |
| 0x9F6 | number of notes in the chord (0 = none; up to 16) | ✓ |
| 0x9F8 | 16 × interval in semitones from the root (root first, 0); C E G B = 0, 4, 7, 11 | ✓ |

---

## 10. Mod matrix: 32 routes ✓

| Offset | Field |
|---|---|
| 0xA18 | 32 × depth, ±128 (512 = 0) |
| 0xA58 | 32 × source ([ENUMS](ENUMS.md#mod-sources)) |
| 0xA98 | 32 × destination ([ENUMS](ENUMS.md#mod-destinations)) |

Route *i* (1–32) is entry *i*−1 in each array. An empty route has source 0, destination 0 and depth 512.

---

## 11. Macros (8 × 8 assignments), octave shift, reserved space ✓

| Offset | Field | |
|---|---|---|
| 0xAD8 | 64 × depth ±128 | ✓ |
| 0xB58 | 64 × destination (same list as the mod matrix) | ✓ |
| 0xBD8 | 64 × button value ±128 (512 = 0) | ✓ |
| 0xC58 | 8 × knob position 0–1024 = 0.0–128.0 | ✓ |
| 0xC68 | 8 × button state 0/1 (the Macro button lit when saved) | ✓ |
| 0xC78 | 8 × name, 10 bytes each, NUL-terminated (`"Macro 1"` …) | ✓ |
| 0xCC8 | Octave shift, −3…+3 (saved with the patch in Single mode) | ✓ |
| 0xCCA | 4 × bias: envelope level, attack, decay, release (spec: BiasEnvLevel, BiasAttack, BiasDecay, BiasRelease). 512 in every patch seen, likely 512 = 0; not on any Desktop page | ~ (spec) |
| 0xCD2–0x13FF | always zero | |

Assignment *j* (0–7) of macro *m* (0–7) is entry `8·m + j` in each 64-entry array.

---

## 12. Extension chunk (byte 5120 to the end of the patch) ✓ structure

Holds the sequencer: two note tracks and a Macro track. Present on most patches saved by firmware 1.2.x (422 bytes by default) and on factory patches that carry sequences; some user patches are a bare 5120 bytes. Copy it unchanged when writing: files that keep it load and sound the same.

```
u32   chunk length (= patch size − 5120)
u16   12          header size
u16   version: a copy of patch word 0x00
char  "ASM\0"
...   records: u16 length, u16 type, payload
```

| Record type | Size (empty) | Contents |
|---|---|---|
| 0x00 | 20 | **SEQ Settings**, page 1 (per sequence): below |
| 0x1A | 128 | sequencer **Track 1**, then a second 0x1A for **Track 2** (§12.1) |
| 0x1E | 134 | **Macro track** (§12.2) |

**SEQ Settings record (0x00)** ✓: eight u16 words, in the order of the knobs on SEQ Settings page 1 (hold [SHIFT], press [SEQ PLAY], then hold [SHIFT] and press [TRK PARAMS]). Tempo (knob 8) is the patch word at 0x9C4.

| Word | Setting | |
|---|---|---|
| w0 | 20 in every patch seen | |
| w1 | Time Signature: 0–15 = 1/4 … 16/4, 16–31 = 1/8 … 16/8, 32–47 = 1/16 … 16/16 (INIT 3 = 4/4; 22 = 7/8) | ✓ |
| w2 | Overdub 0 Off, 1 On (INIT On) | ✓ |
| w3 | Play Reset LFO 0 Off, 1 On (INIT On) | ✓ |
| w4 | Lock Global: a machine-wide setting; 0 in INIT, odd values (0x200, 0x1200) in a few factory patches. Copy as read | ~ |
| w5 | ChordScale Pos 0 Pre-SEQ, 1 Post-SEQ | ✓ |
| w6 | Play Mode 0 Parallel, 1 Series | ✓ |
| w7 | Gate Mode 0 MultiTrig First, 1 Gate First | ✓ |

Track mute states (the Trk 1 / Trk 2 / Macro On buttons) aren't saved with the patch.

### 12.1 Sequencer track (record 0x1A) ✓ structure

Decoded from step-recorded test patches and checked against every factory sequence (374 tracks parse exactly to their ends). All values are u16 unless noted.

**Track header, 22 bytes**

| Offset | Field | |
|---|---|---|
| +0 | Rate, the arp Division list ([ENUMS](ENUMS.md#arp-divisions)): 10 = 1/16 (default), 9 = 1/8 | ✓ |
| +2 | Length in steps; this many step blocks follow (step recording sets it to the last recorded step) | ✓ |
| +4 | 1 once the track has been recorded, 0 if not. An unrecorded track can still hold a stale note in step 1; ignore it | ✓ |
| +6 | Transpose, signed semitones (default 0) | ✓ |
| +8 | Swing % (default 50) | ✓ |
| +10 | Mode 0 Forward … 7 Random2 ([ENUMS](ENUMS.md#sequencer-track-mode); default 0) | ✓ |
| +12 | Length again (same as +2) | ✓ |
| +14 | Step Offset, signed (default 0) | ✓ |
| +16–+18 | 0 in every track seen | |
| +19 | u8: 1 by default, 2 or 3 on some factory tracks. Written at 2 and 3, playback, MIDI output and the step settings didn't change; copy as read | ? |
| +20 | 16 on nearly every track (8 seen). Written at 8 and 4, nothing changed either; copy as read | ? |

Then one **step block** per step of the Length.

**Step block**: the step page's values, each stored as shown

| Offset | Field | |
|---|---|---|
| +0 | block size in bytes | ✓ |
| +2 | 18 | |
| +4 | Gate % (default 50) | ✓ |
| +6 | MultiTrig (default 0) | ✓ |
| +8 | Drift, signed (default 0) | ✓ |
| +10 | Probability % (default 100) | ✓ |
| +12 | E. Deviation % (default 0) | ✓ |
| +14 | Mute 0 Play, 1 Mute | ✓ |
| +16 | element count | ✓ |
| +18 | elements, each starting with its own u16 size | ✓ |

**Note element, 22 bytes** plus a poly aftertouch curve of *n* bytes, padded to an even size

| Offset | Field | |
|---|---|---|
| +0 | size | ✓ |
| +2 | 16 | |
| +4 | MIDI note number. A step-recorded note sent from the synth came out as this note and velocity | ✓ |
| +8 | velocity 1–127 | ✓ |
| +10 | release (note-off) velocity 0–127: the synth sends it with the note-off. 64 on step-recorded notes, 0–108 in factory sequences | ✓ |
| +12–+14 | u8 flags (step-recorded: 1, 2, 2) | ? |
| +15 | u8: 1 on most steps of a held note (not a curve flag: curves occur with 0, and 1 occurs without a curve) | ? |
| +16 | u32 bit mask: which of 32 equal slices of the step hold a pressure sample. Its bit count is *n* | ✓ |
| +20 | u8: 13 on most steps of a held note, 8–18 otherwise | ? |
| +21 | u8 count *n* of pressure samples | ✓ |
| +22 | *n* poly aftertouch values 0–127, as received | ✓ |

A note held across several steps is stored again in every step it sounds; the curve for each step sits in that step's copy. Only **poly** aftertouch is recorded. Channel aftertouch, pitch bend and mod wheel sent to the synth while recording weren't stored anywhere in the patch.

A chord stores one note element per note in the same step block, the last-played note first.

**Lane elements, 42 bytes and up.** Every step block ends with two of them; their type byte at +15 is 2 and 4 (3, 5 and others occur in factory sequences). Bytes +4…+14 hold leftover memory (copies of nearby record bytes), not data. Longer lanes end with u8 0x30, u8 count *n* and *n* u16 samples near 2012. Only three factory patches have them (A60, D15, M1-U 3); recording pitch bend, mod wheel or channel aftertouch didn't produce them, so what fills them is unknown.

### 12.2 Macro track (record 0x1E) ✓

Decoded from one real-time recording of Macro 1 turned up and then Macro 2 turned down. The empty record is 134 bytes; that recording made it 4164.

Header, 13 u16 words after the record's length and type, checked against the Macro track pages (Rate 1/1, Length 26, Mode Backward, Swing 55 %, Step Offset 7, Scale 90 %, S&H 25, Bit Redux 24, MIDI RX 2, MIDI TX 1, Local Upper):

| Word | Setting | |
|---|---|---|
| w0 | Rate, the arp Division list ([ENUMS](ENUMS.md#arp-divisions)): 10 = 1/16 (default), 6 = 1/1 | ✓ |
| w1 | 8 in every record seen. The page's Reset shows Step and can't be changed | ? |
| w2 | Length in steps; this many step blocks follow | ✓ |
| w3 | 1 once recorded, 0 empty | ✓ |
| w4 | S&H: 0 Off, then 32 … 1 as 1 … 32 (25 = 8) | ✓ |
| w5 | Bit Redux: 0 Off, 1 = 24, 2 = 16, 3 = 8, 4 = 4, 5 = 2 | ✓ |
| w6 | Mode, as the note tracks ([ENUMS](ENUMS.md#sequencer-track-mode)): 1 = Backward | ✓ |
| w7 | Length again | ✓ |
| w8 | Step Offset, signed | ✓ |
| w9 | Swing % (default 50) | ✓ |
| w10 | Scale % (default 100) | ✓ |
| w11 | MIDI: low byte RX, high byte TX; 0 Default, else the channel (RX 2, TX 1 = 0x0102) | ✓ |
| w12 | Local: 0 Off, 1 Global (default), 2 Upper, 3 Lower | ✓ |

Then one **step block** per step of the Length.

**Step block**: the step page's values, each stored as shown

| Offset | Field | |
|---|---|---|
| +0 | block size in bytes | ✓ |
| +2 | 18 | |
| +4 | Gate % (default 50) | ✓ |
| +6 | MultiTrig (default 0) | ✓ |
| +8 | Drift, signed (default 0) | ✓ |
| +10 | Probability % (default 100) | ✓ |
| +12 | E. Deviation % (default 0) | ✓ |
| +14 | Mute 0 Play, 1 Mute | ✓ |
| +16 | element count | ✓ |
| +18 | elements, each starting with its own u16 size | ✓ |

**Note element, 22 bytes** plus a poly aftertouch curve of *n* bytes, padded to an even size

| Offset | Field | |
|---|---|---|
| +0 | size | ✓ |
| +2 | 16 | |
| +4 | MIDI note number. A step-recorded note sent from the synth came out as this note and velocity | ✓ |
| +8 | velocity 1–127 | ✓ |
| +10 | release (note-off) velocity 0–127: the synth sends it with the note-off. 64 on step-recorded notes, 0–108 in factory sequences | ✓ |
| +12–+14 | u8 flags (step-recorded: 1, 2, 2) | ? |
| +15 | u8: 1 on most steps of a held note (not a curve flag: curves occur with 0, and 1 occurs without a curve) | ? |
| +16 | u32 bit mask: which of 32 equal slices of the step hold a pressure sample. Its bit count is *n* | ✓ |
| +20 | u8: 13 on most steps of a held note, 8–18 otherwise | ? |
| +21 | u8 count *n* of pressure samples | ✓ |
| +22 | *n* poly aftertouch values 0–127, as received | ✓ |

A note held across several steps is stored again in every step it sounds; the curve for each step sits in that step's copy. Only **poly** aftertouch is recorded. Channel aftertouch, pitch bend and mod wheel sent to the synth while recording weren't stored anywhere in the patch.

A chord stores one note element per note in the same step block, the last-played note first.

**Lane elements, 42 bytes and up.** Every step block ends with two of them; their type byte at +15 is 2 and 4 (3, 5 and others occur in factory sequences). Bytes +4…+14 hold leftover memory (copies of nearby record bytes), not data. Longer lanes end with u8 0x30, u8 count *n* and *n* u16 samples near 2012. Only three factory patches have them (A60, D15, M1-U 3); recording pitch bend, mod wheel or channel aftertouch didn't produce them, so what fills them is unknown.

### 12.2 Macro track (record 0x1E) ✓

Decoded from one real-time recording of Macro 1 turned up and then Macro 2 turned down. The empty record is 134 bytes; that recording made it 4164.

Header, 13 u16 words after the record's length and type:

| Word | Value | |
|---|---|---|
| w0 | 10 (Rate, as the note tracks) | ? |
| w1 | 8 | ? |
| w2 | Length in steps (1 empty, 32 after recording) | ~ |
| w3 | 1 once recorded, 0 empty | ~ |
| w4–w6 | 0 | |
| w7 | Length again (1 → 32) | ~ |
| w8 | 0 | |
| w9 | 50 (Swing?) | ? |
| w10 | 100 | ? |
| w11 | 0 | |
| w12 | 1 | ? |

Then one **step block** per step: u16 size, three u16 words (8, 8, 8 in every block seen), then **16 lane elements**. Lane 1 is Macro 1 and lane 2 is Macro 2; lanes 3–16 stayed empty.

An empty lane is 6 bytes: `06 00 06 00 E8 03`. A lane with data:

| Offset | Field | |
|---|---|---|
| +0 | u16 size, 16 + *n* padded to even | ✓ |
| +2 | 6 | |
| +4 | 0xFFFF | |
| +6 | 48-bit mask: which of 48 equal slices of the step hold a sample. Its bit count is *n* | ✓ |
| +12 | 0 | |
| +14 | u8 48, the slice count | ~ |
| +15 | u8 *n* | ✓ |
| +16 | *n* samples, u8 0–200. 100 is no change: the Macro track stores offsets, not positions | ~ |

Macro 1 rose from 100 to 198 over steps 1–8, then repeated 198 as one sample in every later step. Macro 2 fell from 100 to 0 over steps 11–18; its later lanes are empty.

---

## 13. Multi bank (`.Leviasynthmulti`) ✓ container

The same container as §1 with magic `"LEVIAMULTIBANK\0\0"` (16 bytes), the factory flag at 0x14, the count at 0x15 and the base offset at 0x19 (= 0x1D + 28·*n*). Each index entry is **28 bytes**:

| Offset in entry | Field |
|---|---|
| +0 | u32 slot |
| +4 / +8 | offset (from base) and size of the **Multi header**, 256 bytes |
| +12 / +16 | offset and size of the **Upper** patch (a full patch, §2–§12) |
| +20 / +24 | offset and size of the **Lower** patch |

The pieces follow each other in that order. ASM's factory part banks (`… M1-U.Leviasynth`, `… M1-L.Leviasynth`) hold exactly the Upper and Lower pieces, patch for patch, and the files re-encode byte for byte.

### Multi header (256 bytes)

0x00–0x43 copy the patch header's layout (§2): system version, location (Multi number across the five Multi banks, 0–639), name, author, category, colour at 0x41 and `"FM"`. Then the Multi Edit settings, all read off the synth from test Multis MT1–MT3 ([VERIFICATION](VERIFICATION.md#multi-edit-settings)). The [SysEx spec](METHOD.md#asms-sysex-specification) groups them as 10 words at 0x44, 8 at 0x58, 8 macro words at 0x68 and 2 at 0x78, with 132 reserved bytes after.

| Offset | Field | |
|---|---|---|
| 0x44 | Multi mode 0 Dual, 1 KeySplit | ✓ |
| 0x46 | Velocity Split 0/1 (Dual) | ✓ |
| 0x48 / 0x4A | Lower Max / Upper Min velocity (defaults 63 / 64) | ✓ |
| 0x4C / 0x4E | Lower / Upper Level, dB × 10 + 360 (−36.0 … +12.0 dB; 360 = 0 dB) | ✓ |
| 0x50 / 0x52 | Lower / Upper Fade, as shown (INIT 64) | ✓ |
| 0x54 | KeySplit point, MIDI note (60 = C4) | ✓ |
| 0x56 | Crossfade, stored at half the value shown (7 shows 14, 20 shows 40; INIT 0) | ✓ |
| 0x58 / 0x5A | Lower / Upper Octave, +4 offset (4 = 0) | ✓ |
| 0x5C | Balance ±64, 512 = 0 | ✓ |
| 0x5E | Arp Assign: 1 Upper (INIT), 2 Lower. 0 also shows Upper (the list has no Both) | ✓ |
| 0x60 / 0x62 / 0x64 / 0x66 | Sustain Pedal / Ribbon / Pitch Bend / Mod Wheel: 0 Both (INIT), 1 Upper, 2 Lower | ✓ |
| 0x68–0x76 | 8 × macro part, Macros 1–8: 0 Both (INIT), 1 Upper, 2 Lower (spec: MultiMacro) | ✓ |
| 0x78 / 0x7A | Lower / Upper Pan ±64, 512 = 0 | ✓ |
| 0x7C–0xFF | zero in every Multi seen | |

---

## 14. Backup (`.Leviasynthbackup`) ✓ container

A ZIP archive with every entry **stored** (no compression):

| Entry | Contents |
|---|---|
| `A` … `H` | the eight single banks (§1), 128 patches each |
| `M1` … `M5` | the five Multi banks (§13) |
| `microtuning/00` … `microtuning/1f` | 32 microtuning tables, 532 bytes each (format not decoded: all zero when no custom tunings exist) |
| `arpPhrase` | 327 680 bytes starting `"PHRASDAT"` (user arp phrases, not decoded) |
| `hydrasynth.hydrafav` | favourites, XML: `<list><patch id="0x000d"/>…</list>` (ids look like bank·128 + slot) |
| `timestamp` | ISO 8601 text, e.g. `2026-11-28T13:33:37.713-08:00` |

Reading the banks out of a backup needs only the ZIP local headers: each entry is a 30-byte header, the name, any extra field, then the data, uncompressed.
