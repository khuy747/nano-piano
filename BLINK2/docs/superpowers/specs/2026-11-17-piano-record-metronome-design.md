# Piano, recording, and metronome design

## Accepted behavior

- D2-D8 and D12 are eight active-low keys, debounced by `BLINK2.ino`. D12 plays C5 at 523 Hz. Each key uses an external pull-up to 5 V and a switch to GND.
- D9 uses Arduino `tone()` to emit a square wave at one frequency at a time. While idle, D9 is LOW.
- A0 independently toggles the metronome. Enabling it schedules a beat immediately and then every 600 ms for 30 ms.
- D11 cycles through idle, recording, ready, and playback. Its first press starts a new recording, its second press stops and retains the current recording in RAM, and its third press plays it. Completion clears the recording. Presses during playback are ignored.
- Recording stores `{elapsedMs, heldMask}` snapshots in a fixed 128-event RAM buffer. A full buffer stops recording, keeps the captured prefix, and schedules a two-tone warning. Playback clears all notes at its recorded end time.
- D10 blinks only while recording. Metronome state is independent of all recording states.

## Modules

- `BLINK2.ino` owns input polling, debounce, and coordination.
- `record.cpp` owns the record state machine, bounded event storage, playback schedule, and D10.
- `audio.cpp` selects and drives the D9 frequency and schedules metronome beats and capacity warnings.

## Limits

- Recordings are volatile and disappear when the board loses power.
- The lowest numbered held key supplies the piano note, both for live playing and for recorded key states.
- Playback ignores live piano keys. The metronome remains independently controlled and can sound during playback.
- The full-buffer warning has first priority during its two 1 kHz pulses, followed by the metronome and then the piano note. A held or recorded note resumes when the higher-priority sound ends.

