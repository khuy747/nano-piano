#include <Arduino.h>
#include "audio.h"
#include "record.h"

#define DEBOUNCE_MS 25U
#define RECORD_BUTTON_PIN 11
#define METRONOME_BUTTON_PIN A0

const uint8_t CONTROL_PINS[2] = {RECORD_BUTTON_PIN, METRONOME_BUTTON_PIN};
const uint8_t KEY_PINS[] = {2, 3, 4, 5, 6, 7, 8, 12};
constexpr uint8_t KEY_COUNT = sizeof(KEY_PINS) / sizeof(KEY_PINS[0]);

typedef struct {
    uint8_t heldMask;
    uint8_t pressedMask;
    uint8_t releasedMask;
} KeyState;

static uint8_t previousRaw = 0;
static uint8_t stableMask = 0;
static uint32_t keyChangedAt[KEY_COUNT] = {0};
static bool previousButtonReading[2] = {HIGH, HIGH};
static bool stableButtonReading[2] = {HIGH, HIGH};
static uint32_t buttonChangedAt[2] = {0};
static bool metronomeEnabled = false;
static uint32_t lastServiceMs = 0;

static KeyState readkeys(uint32_t nowMs) {
    uint8_t oldStableMask = stableMask;
    uint8_t rawMask = 0;

    for (uint8_t i = 0; i < KEY_COUNT; ++i) {
        if (digitalRead(KEY_PINS[i]) == LOW) rawMask |= (1U << i);
    }

    for (uint8_t i = 0; i < KEY_COUNT; ++i) {
        uint8_t bit = (uint8_t)(1U << i);
        if ((rawMask ^ previousRaw) & bit) keyChangedAt[i] = nowMs;

        if (((rawMask ^ stableMask) & bit) &&
            (uint32_t)(nowMs - keyChangedAt[i]) >= DEBOUNCE_MS) {
            if (rawMask & bit) stableMask |= bit;
            else stableMask &= (uint8_t)~bit;
        }
    }
    previousRaw = rawMask;

    KeyState result = {
        stableMask,
        (uint8_t)(stableMask & (uint8_t)~oldStableMask),
        (uint8_t)(oldStableMask & (uint8_t)~stableMask)
    };
    return result;
}



static void serviceInputs(uint32_t nowMs) {
    KeyState keys = readkeys(nowMs);
    record_capture(nowMs, keys.heldMask);

    for (uint8_t i = 0; i < 2; ++i) {
        bool reading = digitalRead(CONTROL_PINS[i]);
        if (reading != previousButtonReading[i]) buttonChangedAt[i] = nowMs; //
        if (reading != stableButtonReading[i] &&
            (uint32_t)(nowMs - buttonChangedAt[i]) >= DEBOUNCE_MS) {
            stableButtonReading[i] = reading;
            if (stableButtonReading[i] == LOW) {
                if (i == 0) {
                    record_button_pressed(nowMs, keys.heldMask);
                } else {
                    metronomeEnabled = !metronomeEnabled;
                    audio_set_metronome(metronomeEnabled, nowMs);
                }
            }
        }
        previousButtonReading[i] = reading;
    }

    uint8_t playbackMask = record_update(nowMs);
    if (record_take_capacity_warning()) audio_capacity_warning(nowMs);

    if (record_get_state() == RECORD_PLAYING) audio_set_notes(playbackMask);
    else audio_set_notes(keys.heldMask);

    audio_update(nowMs);
}

void setup() {
    pinMode(RECORD_BUTTON_PIN, INPUT_PULLUP);
    pinMode(METRONOME_BUTTON_PIN, INPUT_PULLUP);
    for (uint8_t pin : KEY_PINS) pinMode(pin, INPUT);

    record_begin();
    audio_begin();
    lastServiceMs = millis();
}

void loop() {
    uint32_t nowMs = millis();
    if (nowMs != lastServiceMs) {
        lastServiceMs = nowMs;
        serviceInputs(nowMs);
    }
}
