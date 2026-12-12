# For coding agents: building ASM Leviasynth tools

A brief for an AI agent (or a person) building a tool from these docs: a viewer, librarian, converter or editor for ASM Leviasynth banks (`.Leviasynth`), Multi banks (`.Leviasynthmulti`) and backups (`.Leviasynthbackup`).

## Read in this order

1. [FORMAT.md](FORMAT.md) §1–§2: the container and header. Enough to list a bank.
2. FORMAT.md §3–§12: the patch body and its extension chunk. Every field has an offset, a range and a confidence mark.
3. FORMAT.md §13–§14: Multi banks (two patches plus a header per slot) and backups (a ZIP of all banks), if your tool needs them.
4. [VALUES.md](VALUES.md): converting raw words into what the synth's screen shows.
5. [ENUMS.md](ENUMS.md): code → name for every list.
6. [VERIFICATION.md](VERIFICATION.md): known stored → screen pairs. Use them as unit tests; [`tests/verification.csv`](tests/verification.csv) has the ones the value helpers cover, as data.
7. [`include/`](include): the same information as C headers. Usable directly from C or C++ (structs are packed, little-endian), or as a precise reference when writing a parser in another language. Fields commented "inferred" or "unknown" carry the same caveats as the ~ and ? marks in the docs.

## Rules for the build

- **Parse defensively.** Don't trust the count blindly: check that every index entry's `offset + size` lies inside the file. Patches are at least 5120 bytes; anything past that is the extension chunk.
- **Every field is a signed 16-bit little-endian word**, at the offsets given, except the strings and the container's u32s.
- **Respect the confidence marks.** Show ✓ and ~ fields in real units. Show ? fields as raw numbers, visibly marked as undecoded, rather than guessing a unit.
- **Use the published display tables** for times and FX values (hydrasynth-editor `DISPLAY_TABLES`, MIT, or Edisyn, Apache-2.0). Keep their licence notice with any copy, and don't retype them by hand.
- **Lists that differ from the manual:** delay types and reverb types are stored in a different order from the manual's (see ENUMS.md).
- **Oscillator blocks start at 0x0AE with Mode first**, and the algorithm mode sits at 0x42E. Older copies of these notes had the blocks at 0x0B0.
- **Check Speed Mode before converting times:** Fast uses the Hydrasynth tables, Slow uses the lists in VALUES.md. The polarity differs: envelopes store 0 = Fast, LFOs store 0 = Slow.
- **Ranges in FORMAT.md are displayed values.** A field shown 0–128 is stored 0–1024 (÷ 8); ±64 and ±128 are stored 0–1024 with 512 = 0 (÷ 8 and ÷ 4). See FORMAT.md, Conventions.
- **BPM-synced values have their own words** (envelope w9–w13, oscillator w27–w31, LFO w11–w13). When BPM Sync is on, read those; the time and rate words keep their unsynced values.
- **Sequencer** (FORMAT.md §12): walk records, step blocks and elements by their own size words. In the note tracks (§12.1), skip a track whose +4 flag is 0 even if its step 1 holds a note, and treat elements of 42 bytes and up as lanes, not notes. A held note appears again in every step it sounds. In the Macro track (§12.2), an empty lane is a 6-byte stub.
- **Multi banks use 28-byte index entries**, not 12, and backups are ZIPs with every entry stored: read the local headers and you have the banks (FORMAT.md §13–§14).
- **Unknown values happen.** Factory patches contain values outside documented ranges. Show `?n`, never crash.
- **Round-tripping:** to write files, copy the original bytes and change only the fields you understand. Keep unknown words, the extension chunk and the bytes after string terminators exactly as read. There's no checksum; keep the bank's byte 0x14 and rebuild the index (FORMAT.md §1).

## Modelling the sound

For tools that draw envelopes, meter depth or convert voices, match what the synth does, not the numbers on the knobs:

- Use the measured behaviour in [VALUES.md](VALUES.md#oscillator-behaviour-measured-from-recordings): loudness linear in level, phase-mod depth ∝ level² with a roll-off above about 625 Hz, the feedback tables, velocity and keyscale response, and the decay-curve shapes (Exp 48 is the closest to a straight-line fall in dB).
- **Check Vintage Digital (0x54):** it changes the depth law (≈ 23.7·(level/128)² with no roll-off, against 7.33 with roll-off when off).
- Stored levels are the velocity-127 levels. Keyscale Lower/Upper Scale 1024 means no scaling.
- Initial Level and ENV Level add, so Initial Level works as a floor under an envelope.
- Start from an INIT patch, then turn off what INIT adds: Vibrato Amount (0x5C) to 0, analog pre-drive (0x4DE) to 0, Carrier Detune (0x5A) to 64.
- Check results against a recording, not by ear alone (see [METHOD.md](METHOD.md#calibrating-from-recordings)).

## Test data

- **Keep factory banks and other people's patch packs out of your repository**: they're other people's sound content.
- Ask the user for their own banks, or have them save a few patches from INIT. Each pair in VERIFICATION.md gives the stored value and the expected screen value, so tests can build a patch body in memory: start from zeros, set the word, check the decoded output.
- **To create patches, start from an INIT patch** the user saved on their synth, not from zeros. Several words have non-zero defaults that are easy to miss (the ribbon block at 0x550–0x55E, Pad Scale at 0x9EC = 15, the bias words at 0xCCA = 512), and INIT isn't neutral (curves 96, Carrier Detune +10 cents, Vibrato 2.0, pre-drive 16.0, the digital filter an open high-pass).

## Working method

Work from these documents and from patch files, screen readings and MIDI the user provides, keeping to the same [clean-room approach](METHOD.md#clean-room). If a field can't be decoded that way, leave it raw and add it to the open items in [METHOD.md](METHOD.md#open-items).

## Contributing back

If a tool, or its user, settles an open field, write it up as METHOD.md describes: the test setup, the stored value, and what the screen showed. Then send it upstream to this repository.
