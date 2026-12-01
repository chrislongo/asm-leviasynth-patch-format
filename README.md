# ASM Leviasynth patch format

> **Work in progress.** These notes are incomplete and may contain mistakes. Fields marked **~** or **?** are inferred, not yet confirmed on hardware, and offsets or meanings may change as more test patches are read. Check against your own synth before relying on anything, and please report what you find.

Documentation of the **ASM Leviasynth** (Ashun Sound Machines) patch files: single banks (`.Leviasynth`), Multi banks (`.Leviasynthmulti`) and backups (`.Leviasynthbackup`), written so that people, and coding agents, can build their own ASM Leviasynth viewers, librarians, editors and converters.

This repository holds **documentation**: no tools, no patches, and nothing taken from ASM's software or firmware. The C headers in [`include/`](include) are documentation too, the same layout in a form a compiler can check. The only code is a small check in [`tests/`](tests) that runs the documented screen readings through the headers. The documentation came from saving patches on the synth, comparing the files, reading values off the synth's own screen, and the synth's own MIDI parameter messages (NRPN). [METHOD.md](METHOD.md) describes the process, so anyone can check a claim or extend it the same way.

> Not affiliated with or endorsed by Ashun Sound Machines (ASM). ASM, Leviasynth and Hydrasynth are ASM's trademarks.

## What's here

| File | Contents |
|---|---|
| [FORMAT.md](FORMAT.md) | Byte layout: bank container, patch header, oscillators, algorithm, filters, VCA, FX, envelopes, LFOs, arp, chord, mod matrix, macros, Multi banks, backups |
| [VALUES.md](VALUES.md) | How stored numbers become what the screen shows: scalings, display tables, measured curves |
| [ENUMS.md](ENUMS.md) | Lists: waveforms, oscillator modes, filter and FX types, mod sources and destinations, … |
| [VERIFICATION.md](VERIFICATION.md) | Every hardware reading the docs rely on: stored value → what the synth showed |
| [METHOD.md](METHOD.md) | The method, the sources that are in and out of bounds, test-patch recipes |
| [AGENTS.md](AGENTS.md) | A brief for coding agents building tools from these docs |
| [include/leviasynth_patch.h](include/leviasynth_patch.h) | The layout as packed C structs (`levia_patch`, `levia_osc`, `levia_env`, `levia_lfo`…), with every block offset checked by `_Static_assert` |
| [include/leviasynth_enums.h](include/leviasynth_enums.h) | The lists as C enums, plus waveform and scale name tables |
| [CHANGELOG.md](CHANGELOG.md) | What moved or changed meaning between releases |
| [tests/](tests) | `verification.csv` (stored value → screen pairs as data), `check.c` (runs them through the headers), `check_links.py` (link checker). CI runs both with gcc, clang and MSVC |
| [include/leviasynth_values.h](include/leviasynth_values.h) | Scalings as small inline functions (levels, bipolar amounts, ratio, LFO and vibrato rates, FM depth…) and the display-table numbers |

## Status

The fixed 5120-byte patch body is decoded except for a few words that stay at their defaults in nearly every patch: 0x53E–0x56D and 0x9E6–0x9EE. Nearly every other body field is confirmed on the hardware. The exceptions are marked ~ or ? where they appear: the build stamp and the `"FM"` tag (inferred), Glide codes 2 and 4 (not yet read), the Slow LFO rate between raw 550 and 699, the FX knob meanings for types other than Chorus, and a few mod destinations. The rest of the body is reserved space that's zero or constant in every patch seen. Confidence is marked on every field:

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
| FX knob meanings per type | ✓ Chorus and Phaser rate; ~ the rest (Hydrasynth layout) |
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

## Things worth knowing

Findings that are easy to get wrong:

- **Oscillator blocks start at 0x0AE**, with the Mode word first. The word after the last block (0x42E) is the **algorithm mode**. Use that word, not the routing grid, to tell a custom algorithm: the grid can hold leftover cells.
- **Stored list orders don't always match the manual.** Delay types follow the Hydrasynth's order. Reverb types follow neither: 0 Room, 1 Hall, 2 Plate, 3 Cloud.
- **BPM-synced values have their own words.** The Hydrasynth reuses the time and rate words when BPM Sync is on; the Leviasynth stores divisions separately (envelope w9–w13, oscillator w27–w31, LFO w11–w13), so read those, not the time words.
- **Fast-mode times use the Hydrasynth tables. Slow mode doesn't**: it has its own round-number lists (100 ms … 600 s). LFO rates and the unsynced vibrato rate have their own curves too.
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
