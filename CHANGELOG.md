# Changelog

Changes that matter to tool authors: moved or renamed fields, reversed meanings, and header API changes.
New decodings are listed briefly. Dates are when the change was published.

## Unreleased

- **NRPN.md: filters and VCA** mapped and linked to the file (digital Drive, on non-SEM types, still to capture).
- **NRPN.md: LFOs 1–5** mapped and linked to the file, and ENV 3/4's shared number (63/2, 63/3) placed.
- **NRPN.md: envelopes 1–5** mapped and linked to the file; oscillator Solo and Mute placed (100/9, 100/10). Correction: ENV *k* Delay is not 63/(*k*−1) for every envelope; ENV 5 uses 63/10.
- From ASM's SysEx spec: a full 20-character name, author or category has no NUL; an empty extension chunk is the 12-byte header and clears the sequence, and the chunk is at most 1 MiB; SysEx Multi dumps carry Lower before Upper, the reverse of `.Leviasynthmulti` files; the synth receives MIDI Tuning Standard messages.
- **New NRPN.md:** the MIDI parameter numbers, each tied to the patch word it changes. The oscillator pages are complete: every knob swept on the synth, then each number sent into a saved patch and diffed. Numbers found earlier for envelopes, LFOs, the arp and FX are collected there too.
- **Consistency pass:** the note-track lane elements use the Macro track's sample scheme (48-bit slice mask, count, samples; ~). New ENUMS sections for SEQ Settings and the Macro track; VERIFICATION's sequencer readings regrouped, with a fixed table and a new section for the recorded Macro moves. Sources now list ASM's SysEx specification.
- **Macro track (record 0x1E)**: header words mapped to Rate, Length, Mode, Swing, Step Offset, Scale, S&H, Bit Redux, MIDI RX/TX and Local (`levia_macro_track`); step blocks of 16 lanes; each lane a 48-slice mask, a count and 0–200 samples (100 = no change). New `levia_macro_lane`.
- **Recorded poly aftertouch** decoded: note element +16 is a 32-slice mask, +21 the count, +22 the values. Channel aftertouch, pitch bend and mod wheel aren't recorded. Header: `has_curve`/`curve_rate` became `unknown15`, `curve_mask`, `unknown20`.
- **Sequencer record 0x00 is SEQ Settings page 1**: Time Signature, Overdub, Play Reset LFO, Lock Global, ChordScale Pos, Play Mode, Gate Mode. Header: `LEVIA_EXT_UNKNOWN0` became `LEVIA_EXT_SETTINGS`; new `levia_seq_settings`.
- **Sequencer note +10 is the release (note-off) velocity** (sent with the note-off; 64 when step-recorded). Header: `levia_seq_note.unknown10` became `release_velocity`.
- **Slow Delay above raw 90 decoded** (every raw 89–127 read): steps of 0.512 s to 99, 1 s to 106, 2 s to 126, then 60 s. Header: `levia_slow_delay_raw[]` and `levia_slow_delay_s[]` replaced by `levia_slow_delay_high_s()`.
- **Multi Edit settings confirmed on the synth** (test Multis MT1–MT3): every field at 0x44–0x7A is ✓. New: Crossfade is stored at half the value shown; 0x5E is Arp Assign (1 Upper, 2 Lower), 0x60–0x66 are Sustain Pedal, Ribbon, Pitch Bend, Mod Wheel and 0x68–0x76 the macro parts, all 0 Both, 1 Upper, 2 Lower. Header: `routing[5]` became `arp_assign`, `sustain_pedal`, `ribbon`, `pitch_bend`, `mod_wheel`; new `LEVIA_MULTI_BOTH/UPPER/LOWER`.
- **Cross-checked against ASM's Leviasynth SysEx Specification** (revision 1.2): it agrees with every patch-body offset. Words that are constant in every saved patch now carry its names: 0x40 favourite flag, 0x44 patch tempo, 0x7E scale key, 0x80 scale edit notes 2–8, osc w50 tap trigger, 0xCCA–0xCD0 bias words. The ribbon layout is confirmed; the Multi header's 0x68–0x76 are the per-macro part words. Header: `build_stamp` → `sys_version` (extension header: `version`), `unknown40` → `favourite`, `tag[4]` → `patch_type[2]` + `patch_tempo`, `unknown7e[8]` → `scale_key` + `scale_note[7]`, `unknown50` → `tap_trigger`, `constantcca[4]` → `bias_env_level`, `bias_attack`, `bias_decay`, `bias_release`; Multi `unknown40` → `favourite`, `tag` → `patch_type`, `routing[13]` → `routing[5]` + `macro_part[8]`.
- **Sequencer track Mode** decoded at track header +10 (Forward … Random2). Header: `levia_seq_track.unknown10` became `mode`.
- **Arp ranges confirmed:** Phrase 1–128 (128 = U64), Ratchet 0–127 (a count, not %), Chance 0–100 %.
- **Macro name presets confirmed** on the synth (0 = Custom Name, 7 = Air); now ✓.
- **Sequencer track and step settings decoded** (SQ5, SQ6). Correction: the track length is header +2 (and +12), not +20. Header: `levia_seq_track` fields renamed (`rate`, `length`, `transpose`, `swing`, `length2`, `step_offset`, `unknown20`; the old `length` at +20 is now `unknown20`), `levia_seq_step` fields named (`gate`, `multitrig`, `drift`, `probability`, `deviation`, `mute`).
- **Pad page decoded:** 0x9E8 Play Mode, 0x9EA Key, 0x9EC Scale, 0x9EE Offset (a written probe read on the synth). Header: `unknown9e6[5]` became `reserved9e6` (0x9E6, always 0) plus `pad_play_mode`, `pad_key`, `pad_scale`, `pad_offset`; new `levia_pad_play_mode`.
- **0x53E–0x56D placed (inferred):** eight macro name presets, then the ribbon settings, following the Hydrasynth layout. Header: `unknown53e[24]` became `macro_name_preset[8]` and the ribbon fields; new `levia_ribbon_mode`.
- **Slow envelope lists and the Slow LFO rate are exact formulas now** (stepped over NRPN). Attack/Hold and Decay/Release are straight stretches with round step sizes; Slow Delay is 2 × t13 up to raw 90; the Slow LFO rate runs at 0.02 Hz per step up to raw 648, then 0.04. Header: new `levia_slow_attack_s()` and `levia_slow_decay_s()` replace the point arrays `levia_slow_attack_*` and `levia_slow_decay_*`; `levia_slow_delay_raw/_s` now hold only the five points above raw 90; `levia_lfo_rate_slow_hz()` changed for raw 550–699 (it used to interpolate 8 → 12 Hz straight).
- **Bit Depth stops at 9 (4 bits).** The list previously ran to 11 (2 bits); codes 10 and 11 show 4 bits.
- Read off the screen (read-off bank RO): Glide 2 = Glide(Distance), 4 = Gliss(Distance); all 16 synced vibrato rates; scales 38–70; mod destinations 143–145 (144 = VCA Initial Level) and 227–449; every FX type's knobs. These move from ~ or ? to ✓.

## v0.1.0 (2026-11-30)

First tagged release. Everything below was published before tagging.

### Breaking: if you used an earlier copy

- **Oscillator blocks start at 0x0AE, not 0x0B0** (2026-11-28). Each block begins with its Mode word, and 0x42E is the algorithm mode. Older copies put each Mode at the end of the previous block.
- **Keyscale Scale: 1024 (100 %) means no scaling, 0 % is the strongest** (2026-11-28). Earlier copies gave only the range, which reads naturally the wrong way round.
- **Sequencer chunk (§12):** the "record types 0x10, 0x12, 0x16, 0x1A, 0x2A, 0x30" in early notes were sizes and tags of elements inside a track, not record types. The records are 0x00, 0x1A (×2 tracks) and 0x1E (2026-11-29).
- **0x9F4 is the Chord button, and Clock Lock is 0x9E4** (2026-11-29). 0x9F4 was earlier "Chord button or Clock Lock".
- **Unsynced vibrato rate (0x5E) is not Hydrasynth table t44.** It has its own curve, 0.10–10.00 Hz (2026-11-29).
- **LFO fade-in is 100 ms per step, not table t16.** `LEVIA_TABLE_LFO_FADE` was removed (2026-11-30).
- **FX +14 is the Compressor Sidechain**, no longer "unknown"; the header field `unknown` became `sidechain` (2026-11-30).

### Header API (2026-11-30)

- Renamed: `levia_lfo_rate_fast()` → `levia_lfo_rate_fast_hz()`, `levia_vibrato_rate()` → `levia_vibrato_rate_hz()`; both take `int16_t`.
- Renamed: `levia_osc.unknown49` → `unknown50` (it is word 50); `levia_patch.chord_flag` → `chord_button`; `unknown9e4[6]` → `arp_clock_lock` + `unknown9e6[5]`.
- Added: sequencer structs (`levia_seq_track`, `levia_seq_step`, `levia_seq_note`), `levia_fx_sidechain`, `levia_read_u32le()` / `levia_read_i16le()`, `levia_morph_position()`, `levia_delay_sync_index()`, `levia_entropy()`, `levia_multi_level_db()`, `levia_pm_index_vintage()`, the Slow envelope time lists, and more compile-time offset checks.
- The headers are MIT-licensed (include/LICENSE); the Markdown docs stay CC BY 4.0.

### Decoded

- Voice pages, effects, envelopes, LFOs, BPM-synced words, arp and chord, macros and mod matrix (K1–K6, T-series).
- Multi banks (§13) and backups (§14).
- Sequencer tracks: steps, notes, velocities, chords (§12.1).
- Oscillator envelope switches, velocity curve, Vel>ENV, stage loop, trigger sources; ENV Delay/Hold tables; shared Slow lists; exact Fast LFO and vibrato rate curves (K7, over NRPN).
- Measured oscillator behaviour: loudness, FM depth (normal and Vintage Digital), feedback, velocity, keyscale, decay curves.

### Added

- `tests/verification.csv`: stored value → screen pairs for the value helpers, run by `tests/check.c`.
- CI: the headers compile with gcc, clang and MSVC in C and C++, the vectors pass, and every Markdown link and anchor resolves.
