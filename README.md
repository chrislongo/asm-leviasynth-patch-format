# ASM Leviasynth patch format

> **Work in progress.** These notes are incomplete and may contain mistakes. Fields marked **~** or **?** are inferred, not yet confirmed on hardware, and offsets or meanings may change as more test patches are read. Check against your own synth before relying on anything, and please report what you find.

Documentation of the **ASM Leviasynth** (Ashun Sound Machines) single-bank patch file (`.Leviasynth`), written so that people, and coding agents, can build their own ASM Leviasynth viewers, librarians, editors and converters.

This repository holds **documentation only**: no tools, no patches, and nothing taken from ASM's software or firmware. The C headers in [`include/`](include) are documentation too, the same layout in a form a compiler can check. The documentation came from saving patches on the synth, comparing the files, and reading values off the synth's own screen. [METHOD.md](METHOD.md) describes the process, so anyone can check a claim or extend it the same way.

> Not affiliated with or endorsed by Ashun Sound Machines (ASM). ASM, Leviasynth and Hydrasynth are ASM's trademarks.

## What's here

| File | Contents |
|---|---|
| [FORMAT.md](FORMAT.md) | Byte layout: bank container, patch header, oscillators, algorithm, filters, VCA, FX, envelopes, LFOs, arp, mod matrix, macros |
| [VALUES.md](VALUES.md) | How stored numbers become what the screen shows: scalings, display tables, measured curves |
| [ENUMS.md](ENUMS.md) | Lists: waveforms, oscillator modes, filter and FX types, mod sources and destinations, … |
| [VERIFICATION.md](VERIFICATION.md) | Every hardware reading the docs rely on: stored value → what the synth showed |
| [METHOD.md](METHOD.md) | The method, the sources that are in and out of bounds, test-patch recipes |
| [AGENTS.md](AGENTS.md) | A brief for coding agents building tools from these docs |
| [include/leviasynth_patch.h](include/leviasynth_patch.h) | The layout as packed C structs (`levia_patch`, `levia_osc`, `levia_env`, `levia_lfo`…), with every block offset checked by `_Static_assert` |
| [include/leviasynth_enums.h](include/leviasynth_enums.h) | The lists as C enums, plus waveform and scale name tables |
| [include/leviasynth_values.h](include/leviasynth_values.h) | Scalings as small inline functions (levels, bipolar amounts, ratio, Slow LFO rate…) and the display-table numbers |

## Status

About 90% of the fixed 5120-byte patch body is decoded, with confidence marked on every field:

- **✓** checked on the hardware, or by several independent checks
- **~** strong inference (consistent across the whole corpus, but not read off the screen)
- **?** guess, still needs a test patch

Still open: digital filter resonance vs morph, Slow-mode envelope times, LFO BPM-sync divisions, and the sequencer extension chunk. [METHOD.md](METHOD.md#open-items) lists the test patch that would settle each.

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
| Patches saved on an ASM Leviasynth Desktop (firmware 1.2.x), and readings off its screen | Byte layout, scalings, all ✓ marks ([VERIFICATION.md](VERIFICATION.md)) | Own observations |
| *ASM Leviasynth Desktop Owner's Manual*, v1.2.1, Ashun Sound Machines | Parameter names, ranges and list orders (waveforms, filter types, mod sources and destinations) | Referenced, not copied |
| [privatepublic-de/hydrasynth-editor](https://github.com/privatepublic-de/hydrasynth-editor), `src/params/generated.ts` (`DISPLAY_TABLES`, `CHOICE_TABLES`), commit `7b8df27` | Display tables for times and FX values, the Hydrasynth field order (envelopes, LFOs, delay, reverb), and the per-type FX parameter layout | MIT |
| [eclab/edisyn](https://github.com/eclab/edisyn), `edisyn/synth/asmhydrasynth/` (`ASMHydrasynth.java`, `info/SysexPatchFormat.txt`) | Hydrasynth lists and patch layout, used for cross-checks (delay type order, quantize labels). It's also the original source of hydrasynth-editor's tables | Apache-2.0 |

No data came from ASM Manager, the firmware, or any other ASM software (see [METHOD.md](METHOD.md#ground-rules)).

## Contributing

Corrections and new findings are welcome as issues or pull requests. Please:

1. Say how you know: the test patch you made (from INIT, what you changed), the stored value, and what the synth's screen showed.
2. Don't attach factory banks or other people's patches. Describe the patch instead, or attach one you made from INIT.
3. Don't contribute anything taken from ASM Manager, the firmware, or other ASM software (see [METHOD.md](METHOD.md#ground-rules)).

## License

The documentation is under [CC BY 4.0](LICENSE). Use it for anything, including commercial tools, with attribution.
