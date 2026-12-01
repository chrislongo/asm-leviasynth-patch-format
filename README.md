# ASM Leviasynth patch format

> **Work in progress.** These notes are incomplete and may contain mistakes. Fields marked **~** or **?** are inferred, not yet confirmed on hardware, and offsets or meanings may change as more test patches are read. Check against your own synth before relying on anything, and please report what you find.

Documentation of the **ASM Leviasynth** (Ashun Sound Machines) patch files: single banks (`.Leviasynth`), Multi banks (`.Leviasynthmulti`) and backups (`.Leviasynthbackup`), written so that people, and coding agents, can build their own ASM Leviasynth viewers, librarians, editors and converters.

This repository holds **documentation**: no tools, no patches, and nothing taken from ASM's software or firmware. The C headers in [`include/`](include) are documentation too, the same layout in a form a compiler can check. The only code is a small check in [`tests/`](tests) that runs the documented screen readings through the headers. The documentation came from saving patches on the synth, comparing the files, reading values off the synth's own screen, and the synth's own MIDI parameter messages (NRPN). [METHOD.md](METHOD.md) describes the process, so anyone can check a claim or extend it the same way.

> Not affiliated with or endorsed by Ashun Sound Machines (ASM). ASM, Leviasynth and Hydrasynth are ASM's trademarks.

## What's here

| File | Contents |
|---|---|
| [FORMAT.md](FORMAT.md) | Byte layout: bank container, patch header, oscillators, algorithm, filters, VCA, FX, envelopes, LFOs, arp, chord, mod matrix, macros, sequencer, Multi banks, backups |
| [VALUES.md](VALUES.md) | How stored numbers become what the screen shows: scalings, display tables, measured curves |
| [ENUMS.md](ENUMS.md) | Lists: waveforms, oscillator modes, filter and FX types, mod sources and destinations, … |
| [VERIFICATION.md](VERIFICATION.md) | Every hardware reading the docs rely on: stored value → what the synth showed |
| [METHOD.md](METHOD.md) | The method, the sources that are in and out of bounds, test-patch recipes |
| [AGENTS.md](AGENTS.md) | A brief for coding agents building tools from these docs |
| [include/leviasynth_patch.h](include/leviasynth_patch.h) | The layout as packed C structs (`levia_patch`, `levia_osc`, `levia_env`, `levia_lfo`…), with every block offset checked by `_Static_assert` |
| [include/leviasynth_enums.h](include/leviasynth_enums.h) | The lists as C enums, plus waveform and scale name tables |
| [include/leviasynth_values.h](include/leviasynth_values.h) | Scalings as small inline functions (levels, bipolar amounts, ratio, LFO and vibrato rates, Slow envelope times, FM depth…) and the display-table numbers |
| [CHANGELOG.md](CHANGELOG.md) | What moved or changed meaning between releases |
| [tests/](tests) | `verification.csv` (stored value → screen pairs as data), `check.c` (runs them through the headers), `check_links.py` (link checker). CI runs both with gcc, clang and MSVC |

## Status

The fixed 5120-byte patch body is decoded except for a few words that stay at their defaults in nearly every patch: 0x53E–0x56D and 0x9E6–0x9EE. Every other body field is confirmed on the hardware, apart from the build stamp and the `"FM"` tag (inferred). The rest of the body is reserved space that's zero or constant in every patch seen. Confidence is marked on every field:

- **✓** checked on the hardware, or by several independent checks
- **~** strong inference (consistent across the whole corpus, but not read off the screen)
- **?** guess, still needs a test patch

| Area | State |
|---|---|
| Bank container, patch header, names, colour | ✓ |
| Oscillators (mode, wave, pitch, levels, envelope, keyscale, solo/mute) | ✓ |
| Algorithm: mode (Single/Morph/Custom), number, morph list and position, custom routing grid | ✓ |
| Digital and analog filters, VCA | ✓ |
| Effects: Pre-FX, Delay, Reverb, Post-FX layout, types, Compressor sidechain | ✓ |
| FX knob meanings per type | ✓ (every type, two values per knob) |
| Envelopes 1–5 and the oscillator envelopes, Fast and Slow time lists, BPM-synced segments | ✓ |
| LFOs 1–5, step values, Slow and Fast rates, delay, BPM-synced rates | ✓ |
| Voice pages: polyphony, unison, panner, vibrato, glide, bit depth, scale, key lock… | ✓ |
| Arpeggiator (pages 1–2), Clock Lock, tempo, chord mode and Chord button, octave shift | ✓ |
| Writing banks (no checksum; written files load on the synth) | ✓ |
| Oscillator behaviour: loudness, FM depth (normal and Vintage Digital), feedback, velocity, keyscale, decay-curve shapes (measured from recordings) | ✓ |
| Mod matrix (32 routes) and macros (8 × 8) | ✓ |
| Sequencer tracks: steps, notes, velocities, chords (extension chunk after byte 5120) | ✓ structure (step settings, lanes, Macro track ?) |
| `.Leviasynthmulti` Multi banks: container, Upper/Lower patches | ✓ (Multi Edit settings ~) |
| `.Leviasynthbackup`: archive layout, banks, Multis | ✓ (microtunings, arp phrases not decoded) |

[METHOD.md](METHOD.md#open-items) lists the test patch that would settle each open item.

## Help wanted

Everything here was worked out on one **Leviasynth Desktop**, so some parts of the format can't be checked on it, and a few need more test patches than one person has made. If you can help with any of these, open an issue with the findings template: the test patch recipe, the stored values (or the exported bank) and what the screen showed. [METHOD.md](METHOD.md) describes how.

| Area | What's missing | Who can help | What would settle it |
|---|---|---|---|
| **Ribbon** (keyboard Leviasynth) | The Desktop has no ribbon, so nothing about its settings has been seen in a file. The ribbon appears as mod sources (Ribbon Abs, Abs+, Rel), envelope triggers (Ribbon On, Release) and a Multi routing option, but its own page (mode, range, hold, glide …) has no known home. The unknown words 0x53E–0x56D and 0x9E6–0x9EE are candidates. | Owners of the keyboard Leviasynth | A patch from INIT with each ribbon setting at a distinct value, plus the screen values. Over MIDI, the NRPN numbers the ribbon settings send |
| **Sequencer** (§12.1) | The track settings (Gate, MultiTrig, Drift, Probability, Deviation, Rate, Length, Mode, Swing, Step Offset, Transpose), the per-step settings, the lanes that hold recorded aftertouch or pitch bend, the Macro track record (0x1E) and the 0x00 record. None of these send NRPN, so they need saved patches. | Anyone | Small patches from INIT, each with one recorded note and one setting changed to a distinct value; one with recorded aftertouch or pitch bend; one with macro motion |
| **Multi Edit** (§13) | The Multi settings are placed from the manual and need checking on the synth; the 13 routing words at 0x5E–0x76 aren't decoded. | Anyone | Two Multis from INIT with every Multi Edit setting at a distinct value: one in KeySplit mode, one in Dual mode with Velocity Split |
| **Backups** (§14) | The microtuning tables and the user arp phrase file. | Anyone | A backup made after creating one custom tuning (distinct cent offsets) and one user phrase (a recognisable note pattern) |
| **Unknown words** | 0x53E–0x56D and 0x9E6–0x9EE stay at their defaults in nearly every patch. 0x9E8 is 2 in every patch of one sound designer's bank, so some setting writes it. | Anyone, keyboard owners especially | A patch where any of these words differs from INIT, with what was changed |
| **Other firmware and models** | Everything was checked on firmware 1.2.x. The build stamp (0x00) varies on older factory patches. | Owners of other firmware versions or the keyboard model | INIT saved on your firmware; any field that reads differently from these docs |
| **Slow envelope Delay above raw 90** | Five points are known (VALUES.md); the steps between them aren't. MIDI can only set Delay up to 63. | Anyone | Delay set by hand at raw values between 91 and 126 in Slow mode, with the screen values |

## Things worth knowing

Findings that are easy to get wrong:

- **Oscillator blocks start at 0x0AE**, with the Mode word first. The word after the last block (0x42E) is the **algorithm mode**. Use that word, not the routing grid, to tell a custom algorithm: the grid can hold leftover cells.
- **Stored list orders don't always match the manual.** Delay types follow the Hydrasynth's order. Reverb types follow neither: 0 Room, 1 Hall, 2 Plate, 3 Cloud.
- **BPM-synced values have their own words.** The Hydrasynth reuses the time and rate words when BPM Sync is on; the Leviasynth stores divisions separately (envelope w9–w13, oscillator w27–w31, LFO w11–w13), so read those, not the time words.
- **Fast-mode times use the Hydrasynth tables. Slow mode doesn't**: Attack/Hold and Decay/Release climb in round steps (0.1 s per step at first, up to 600 s and 900 s), and Slow Delay is twice the Fast table. LFO rates and the unsynced vibrato rate have their own curves too.
- **INIT isn't neutral.** The default curves are Log 32 / Exp 32 rather than linear, Carrier Detune is +10 cents, Vibrato Amount is 2.0, the analog filter's pre-drive is 16.0 (it adds audible intermodulation to rich FM tones), and the digital filter starts as an open high-pass (Morph 128, Cutoff 0).
- **Speed Mode polarity is reversed for LFOs.** Envelopes store 0 = Fast, 1 = Slow; LFOs store 0 = Slow, 1 = Fast.
- **Ranges in FORMAT.md are what the screen shows.** Levels shown 0–128 and amounts shown ±64 or ±128 are stored 0–1024 (512 = 0 for the bipolar ones).
- **Keyscale 100 % means no scaling.** It's the INIT value; 0 % is the strongest scaling, not none.
- **Levels sound linear, but FM depth is squared.** Loudness follows the level knob linearly, while phase-modulation depth goes with level² and falls off above about 625 Hz of modulator frequency. Measured curves are in [VALUES.md](VALUES.md#oscillator-behaviour-measured-from-recordings).
- **There's no checksum.** Copy a patch's bytes, change the words you understand, and the synth loads it.
- **One combined test patch beats twenty small ones.** Set many settings at once, each to a value no other setting uses, and a single diff maps them all. [METHOD.md](METHOD.md#the-loop) explains.

## The Hydrasynth connection

The ASM Leviasynth shares a lot with its sibling, the ASM Hydrasynth: the same 16-bit little-endian fields, much of the same field order, and the **same value-to-display tables**. Twelve envelope times read off an ASM Leviasynth screen matched the Hydrasynth tables exactly. Those tables are already public:

- **Edisyn** ([eclab/edisyn](https://github.com/eclab/edisyn), Apache-2.0) has a Hydrasynth driver and a field-by-field write-up of its patch format (`edisyn/synth/asmhydrasynth/info/SysexPatchFormat.txt`).
- **hydrasynth-editor** ([privatepublic-de/hydrasynth-editor](https://github.com/privatepublic-de/hydrasynth-editor), MIT) ships the same display tables as data (`src/params/generated.ts`, `DISPLAY_TABLES`).

[VALUES.md](VALUES.md) lists which table to use for which Leviasynth field, by its index in hydrasynth-editor.

**If you work on Hydrasynth tooling:** what's learned on one synth often transfers to the other. Corrections and cross-references are welcome here, and contributions to those projects help this one too.

## Sources

Data in these docs comes from:

| Source | Used for | License |
|---|---|---|
| Patches saved on an ASM Leviasynth Desktop (firmware 1.2.x), readings off its screen, and its MIDI (NRPN) output | Byte layout, scalings, all ✓ marks ([VERIFICATION.md](VERIFICATION.md)) | Own observations |
| *ASM Leviasynth Desktop Owner's Manual*, v1.2.1, Ashun Sound Machines | Parameter names, ranges and list orders (waveforms, filter types, mod sources and destinations) | Referenced, not copied |
| [privatepublic-de/hydrasynth-editor](https://github.com/privatepublic-de/hydrasynth-editor), `src/params/generated.ts` (`DISPLAY_TABLES`, `CHOICE_TABLES`), commit `7b8df27` | Display tables for times and FX values, the Hydrasynth field order (envelopes, LFOs, delay, reverb), and the per-type FX parameter layout | MIT |
| [eclab/edisyn](https://github.com/eclab/edisyn), `edisyn/synth/asmhydrasynth/` (`ASMHydrasynth.java`, `info/SysexPatchFormat.txt`) | Hydrasynth lists and patch layout, used for cross-checks (delay type order, quantize labels). It's also the original source of hydrasynth-editor's tables | Apache-2.0 |

No data came from ASM Manager, the firmware, or any other ASM software (see [METHOD.md](METHOD.md#ground-rules)). The firmware update file is encrypted, and it stays that way.

## Contributing

Corrections and new findings are welcome as issues (there's a template for findings) or pull requests. Please:

1. Say how you know: the test patch you made (from INIT, what you changed), the stored value, and what the synth's screen showed.
2. Don't attach factory banks or other people's patches. Describe the patch instead, or attach one you made from INIT.
3. Don't contribute anything taken from ASM Manager, the firmware, or other ASM software (see [METHOD.md](METHOD.md#ground-rules)).

## License

The documentation is under [CC BY 4.0](LICENSE). Use it for anything, including commercial tools, with attribution.

The C headers in `include/` and the checks in `tests/` are under the [MIT licence](include/LICENSE), so they can be pasted into tools as code.
