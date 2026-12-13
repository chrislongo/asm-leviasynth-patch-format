# ASM Leviasynth reference

> **Work in progress.** These notes are incomplete and may contain mistakes. Fields marked **~** or **?** are inferred, not yet confirmed on hardware, and offsets or meanings may change as more test patches are read. Check against your own synth before relying on anything, and please report what you find.

Documentation of the **ASM Leviasynth** (Ashun Sound Machines) patch files (single banks `.Leviasynth`, Multi banks `.Leviasynthmulti` and backups `.Leviasynthbackup`) and its MIDI parameter (NRPN) map, written so that people, and coding agents, can build their own ASM Leviasynth viewers, librarians, editors and converters.

It's a clean-room effort: everything comes from patches saved on the synth, readings off its screen, its MIDI output and recordings of its audio, with the owner's manual and the open Hydrasynth projects for names and tables. ASM's [Leviasynth SysEx Specification](https://www.mecldata.com/download/asm/Leviasynth_SysEx_Specification_1.2.0.pdf) (revision 1.2), published later, confirms the patch layout and names a few dormant fields ([METHOD.md](METHOD.md#asms-sysex-specification)). [METHOD.md](METHOD.md) describes how, so anyone can check a claim or extend it the same way. The C headers in [`include/`](include) are the same layout in a form a compiler can check, and [`tests/`](tests) runs the documented screen readings through them.

> ASM, Leviasynth and Hydrasynth are trademarks of Ashun Sound Machines. This is an independent project.

## What's here

| File | Contents |
|---|---|
| [FORMAT.md](FORMAT.md) | Byte layout: bank container, patch header, oscillators, algorithm, filters, VCA, FX, envelopes, LFOs, arp, chord, mod matrix, macros, sequencer, Multi banks, backups |
| [VALUES.md](VALUES.md) | How stored numbers become what the screen shows: scalings, display tables, measured curves |
| [ENUMS.md](ENUMS.md) | Lists: waveforms, oscillator modes, filter and FX types, mod sources and destinations, … |
| [NRPN.md](NRPN.md) | MIDI parameter numbers (NRPN) and the patch words they change: the oscillators in full, plus what's known for other sections |
| [VERIFICATION.md](VERIFICATION.md) | Every hardware reading the docs rely on: stored value → what the synth showed |
| [METHOD.md](METHOD.md) | How the format was worked out, the test patches used, and what's still open |
| [AGENTS.md](AGENTS.md) | A brief for coding agents building tools from these docs |
| [include/leviasynth_patch.h](include/leviasynth_patch.h) | The layout as packed C structs (`levia_patch`, `levia_osc`, `levia_env`, `levia_lfo`…), with every block offset checked by `_Static_assert` |
| [include/leviasynth_enums.h](include/leviasynth_enums.h) | The lists as C enums, plus waveform and scale name tables |
| [include/leviasynth_values.h](include/leviasynth_values.h) | Scalings as small inline functions (levels, bipolar amounts, ratio, LFO and vibrato rates, Slow envelope times, FM depth…) and the display-table numbers |
| [CHANGELOG.md](CHANGELOG.md) | What moved or changed meaning between releases |
| [tests/](tests) | `verification.csv` (stored value → screen pairs as data), `check.c` (runs them through the headers), `check_links.py` (link checker). CI runs both with gcc, clang and MSVC |

## Status

The fixed 5120-byte patch body is fully mapped; one word, 0x9E6, is reserved (0 in every patch seen). Every other body field is confirmed on the hardware or by ASM's SysEx specification. The ribbon settings at 0x54E–0x56C have a confirmed layout, but their values haven't been read on a keyboard model, and a few words named by the spec (favourite flag, patch tempo, scale edit notes, bias) never change in a saved patch. The rest of the body is reserved space that's zero in every patch seen. Confidence is marked on every field:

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
| Arpeggiator (pages 1–2), Clock Lock, tempo, chord mode and Chord button, octave shift, Pad page | ✓ |
| Writing banks (no checksum; written files load on the synth) | ✓ |
| Oscillator behaviour: loudness, FM depth (normal and Vintage Digital), feedback, velocity, keyscale, decay-curve shapes (measured from recordings) | ✓ |
| Mod matrix (32 routes) and macros (8 × 8), including macro name presets | ✓ |
| Ribbon controller (keyboard model) | layout ✓ (SysEx spec), values ~ |
| Sequencer: SEQ Settings, note tracks, steps, notes, chords, recorded poly aftertouch, Macro track settings and recorded moves (extension chunk after byte 5120) | ✓ (a few bytes and the factory lane elements ?) |
| `.Leviasynthmulti` Multi banks: container, Upper/Lower patches, Multi Edit settings | ✓ |
| `.Leviasynthbackup`: archive layout, banks, Multis | ✓ (microtunings, arp phrases not decoded) |
| NRPN numbers ([NRPN.md](NRPN.md)) | oscillators, envelopes, LFOs, filters, VCA ✓ (oscillator Mode, LFO steps 9–64, digital Drive ?); other sections partial |

[METHOD.md](METHOD.md#open-items) lists the test patch that would settle each open item.

## Help wanted

Everything here was worked out on one **Leviasynth Desktop**, so some parts of the format can't be checked on it, and a few need more test patches than one person has made. If you can help with any of these, open an issue with the findings template: the test patch recipe, the stored values (or the exported bank) and what the screen showed. [METHOD.md](METHOD.md) describes how.

| Area | What's missing | Who can help | What would settle it |
|---|---|---|---|
| **Ribbon** (keyboard Leviasynth) | The Desktop has no ribbon, so nothing about its settings has been seen in a file. The layout of the ribbon settings at 0x54E–0x56C is confirmed by ASM's SysEx specification (FORMAT.md §6), but no value has been read off a screen. | Owners of the keyboard Leviasynth | A patch from INIT with each ribbon setting (mode, keyspan, octave, hold, quantize, glide, wheel volume, scale) at a distinct value, plus the screen values |
| **Sequencer** (§12) | SEQ Settings, both note tracks with every track and step setting, notes, recorded poly aftertouch, and the Macro track's settings and recorded moves are decoded. Still open: a few bytes in the note element and the Macro track, and what fills the note-track lanes, which only three factory patches use (they may come from a keyboard model's own wheels or ribbon). | Anyone | Whatever fills the lane elements in factory A60, D15 and M1-U 3 |
| **Backups** (§14) | The microtuning tables and the user arp phrase file. | Anyone | A backup made after creating one custom tuning (distinct cent offsets; a MIDI Tuning Standard bulk dump sent to the synth is the easiest way to make one exact) and one user phrase (a recognisable note pattern) |
| **Reserved word** | 0x9E6 is 0 in every patch seen and nothing found writes it. A keyboard Leviasynth may use it. | Keyboard owners especially | A patch where 0x9E6 isn't 0, with what was changed |
| **Other firmware and models** | Everything was checked on firmware 1.2.x. The system version word (0x00) varies on older factory patches. | Owners of other firmware versions or the keyboard model | INIT saved on your firmware; any field that reads differently from these docs |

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

The ASM Leviasynth shares a lot with its sibling, the ASM Hydrasynth: the same 16-bit little-endian fields, much of the same field order, and the **same value-to-display tables**. Every time and FX value read off an ASM Leviasynth screen so far matched the Hydrasynth tables exactly. Those tables are already public:

- **Edisyn** ([eclab/edisyn](https://github.com/eclab/edisyn), Apache-2.0) has a Hydrasynth driver and a field-by-field write-up of its patch format (`edisyn/synth/asmhydrasynth/info/SysexPatchFormat.txt`).
- **hydrasynth-editor** ([privatepublic-de/hydrasynth-editor](https://github.com/privatepublic-de/hydrasynth-editor), MIT) ships the same display tables as data (`src/params/generated.ts`, `DISPLAY_TABLES`).

[VALUES.md](VALUES.md) lists which table to use for which Leviasynth field, by its index in hydrasynth-editor.

**If you work on Hydrasynth tooling:** what's learned on one synth often transfers to the other. Corrections and cross-references are welcome here, and contributions to those projects help this one too.

## Sources

Data in these docs comes from:

| Source | Used for | License |
|---|---|---|
| Patches saved on an ASM Leviasynth Desktop (firmware 1.2.x), readings off its screen, its MIDI output (NRPN and sequencer notes) and audio recordings | Byte layout, scalings, all ✓ marks ([VERIFICATION.md](VERIFICATION.md)) | Own observations |
| *ASM Leviasynth Desktop Owner's Manual*, v1.2.1, Ashun Sound Machines | Parameter names, ranges and list orders (waveforms, filter types, mod sources and destinations) | Referenced, not copied |
| [privatepublic-de/hydrasynth-editor](https://github.com/privatepublic-de/hydrasynth-editor), `src/params/generated.ts` (`DISPLAY_TABLES`, `CHOICE_TABLES`), commit `7b8df27` | Display tables for times and FX values, the Hydrasynth field order (envelopes, LFOs, delay, reverb), and the per-type FX parameter layout | MIT |
| [*ASM Leviasynth SysEx Specification*](https://www.mecldata.com/download/asm/Leviasynth_SysEx_Specification_1.2.0.pdf), revision 1.2 (2 December 2026), Ashun Sound Machines | Cross-check of the patch and Multi layouts, names of the words that never change in a saved patch, and the USB protocol used to write test patches ([METHOD.md](METHOD.md#asms-sysex-specification)) | Referenced, not copied |
| [eclab/edisyn](https://github.com/eclab/edisyn), `edisyn/synth/asmhydrasynth/` (`ASMHydrasynth.java`, `info/SysexPatchFormat.txt`) | Hydrasynth lists and patch layout, used for cross-checks (delay type order, quantize labels). It's also the original source of hydrasynth-editor's tables | Apache-2.0 |

## Contributing

Corrections and new findings are welcome as issues (there's a template for findings) or pull requests. Please:

1. Say how you know: the test patch you made (from INIT, what you changed), the stored value, and what the synth's screen showed. Findings should come from the synth itself, as in [METHOD.md](METHOD.md).
2. Attach patches you made yourself rather than factory banks or other people's packs.

## License

The documentation is under [CC BY 4.0](LICENSE). Use it for anything, including commercial tools, with attribution.

The C headers in `include/` and the checks in `tests/` are under the [MIT licence](include/LICENSE), so they can be pasted into tools as code.
