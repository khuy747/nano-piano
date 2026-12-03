# Piano, recording, and metronome implementation plan

## Tasks

1. Replace the one-note `tone()` path with a Mozzi audio module containing three persistent note oscillators, a metronome oscillator, and a short capacity-warning pattern. Keep `audioHook()` in the continuously running loop; service buttons, keys, and millisecond timers once per millisecond.
2. Replace the Record toggle with an idle/recording/ready/playing state machine. Store key held-mask snapshots with elapsed milliseconds in a fixed 128-event buffer. Stop on capacity exhaustion, retain captured events, signal the warning, and clear the recording after playback.
3. Connect `readkeys()` to audio and recording, use `KEY_PINS`, leave A0 metronome and D11 record independent, and remove the D12 buzzer path.
4. Install Mozzi 2.x and compile for the configured Uno. Inspect flash/SRAM usage and review the final code against the accepted design.

## Verification

- `arduino-cli compile --fqbn arduino:avr:uno --build-path <temporary-directory> .\BLINK2`
- On hardware: verify overlapping D2/D4, up to three simultaneous notes, independent A0 metronome, D11's three presses, playback timing and clearing, D10 recording indicator, and full-buffer warning.
- Hardware flashing and listening tests are not part of this implementation run.

## Progress

- [x] Read the current sketch, record module, and configured board.
- [x] Implement audio, record state machine, and input coordination.
- [x] Compile for Uno and inspect resource usage: 7,190 bytes flash; 1,533 bytes SRAM, 515 bytes remaining.
- [x] Review changed files against this plan and fix the initial metronome frequency and simultaneous key-release/stop edge.

## Review notes

- Deferred minor: the full-buffer warning briefly takes priority over piano/metronome audio; a beat that lands during the warning can be masked. The beat timer remains independent and continues on schedule.
- Hardware checks remain pending: actual sound balance, button behavior, playback, and full-buffer warning on the Uno.

