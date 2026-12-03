#include "audio.h"

#define METRONOME_INTERVAL_MS 600U
#define METRONOME_DURATION_MS 30U
#define METRONOME_FREQUENCY_HZ 500U
#define WARNING_FREQUENCY_HZ 1000U

static const uint8_t BUZZER_PIN = 9;
static const uint16_t NOTE_FREQUENCIES[8] = {262, 294, 330, 349, 392, 440, 494, 523};

static uint16_t noteFrequency = 0;
static uint16_t outputFrequency = 0;
static bool metronomeEnabled = false;
static bool warningActive = false;
static uint32_t nextBeatMs = 0;
static uint32_t beatEndsAtMs = 0;
static uint32_t warningStartedAtMs = 0;

void audio_begin() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

void audio_set_notes(uint8_t heldMask) {
    noteFrequency = 0;
    for (uint8_t key = 0; key < 8; ++key) {
        if (heldMask & (1U << key)) {
            noteFrequency = NOTE_FREQUENCIES[key];
            break;
        }
    }
}

void audio_set_metronome(bool enabled, uint32_t nowMs) {
    if (enabled == metronomeEnabled) return;
    metronomeEnabled = enabled;
    if (enabled) nextBeatMs = nowMs;
}

void audio_update(uint32_t nowMs) {
    uint16_t nextFrequency = noteFrequency;

    if (metronomeEnabled) {
        const uint32_t overdueMs = nowMs - nextBeatMs;
        if ((int32_t)overdueMs >= 0) {
            nextBeatMs = nowMs + (METRONOME_INTERVAL_MS - overdueMs % METRONOME_INTERVAL_MS);
            beatEndsAtMs = nowMs + METRONOME_DURATION_MS;
        }

        if ((int32_t)(nowMs - beatEndsAtMs) < 0) {
            nextFrequency = METRONOME_FREQUENCY_HZ;
        }
    }

    if (warningActive) {
        const uint32_t elapsedMs = nowMs - warningStartedAtMs;
        if (elapsedMs >= 120U) {
            warningActive = false;
        } else if (elapsedMs < 35U || (elapsedMs >= 75U && elapsedMs < 110U)) {
            nextFrequency = WARNING_FREQUENCY_HZ;
        }
    }

    if (nextFrequency == outputFrequency) return;

    outputFrequency = nextFrequency;
    if (outputFrequency > 0) tone(BUZZER_PIN, outputFrequency);
    else noTone(BUZZER_PIN);
}

void audio_capacity_warning(uint32_t nowMs) {
    warningStartedAtMs = nowMs;
    warningActive = true;
}
