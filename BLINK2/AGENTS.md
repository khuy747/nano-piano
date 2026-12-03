# Arduino test harness

## When hardware is unavailable

- Drive scripted HIGH/LOW pin levels and simulated `millis()` through the real sketch input and debounce path; do not validate the workflow only by calling internal handlers directly.
- Stub Arduino I/O and the audio/Mozzi boundary, then use assertions on observable record states, note masks, LED writes, and metronome commands. Printing values alone is not a passing test.
- Cover button bounce, D11 start/stop/playback, overlapping keys, playback timing and clearing, metronome independence, and buffer exhaustion when those behaviors are in scope.
- Report host harness results separately from the Arduino compile and board tests. A host harness checks control logic; only a board and speaker can verify PWM sound, volume, and wiring.
