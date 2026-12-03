#include "record.h"

static const uint32_t LED_INTERVAL_MS = 500;

typedef struct {
    uint32_t elapsedMs;
    uint8_t heldMask;
} RecordEvent;

static RecordEvent events[RECORD_MAX_EVENTS];
static uint8_t eventCount = 0;
static uint8_t playbackIndex = 0;
static uint8_t lastRecordedMask = 0;
static uint8_t playbackMask = 0;
static uint32_t recordingStartedAt = 0;
static uint32_t playbackStartedAt = 0;
static uint32_t recordingDurationMs = 0;
static uint32_t lastLedMs = 0;
static RecordState state = RECORD_IDLE;
static bool ledOn = false;
static bool capacityWarning = false;

static void setLed(bool enabled) {
    ledOn = enabled;
    digitalWrite(RECORD_LED_PIN, ledOn ? HIGH : LOW);
}

static void stopRecording(uint32_t nowMs) {
    recordingDurationMs = nowMs - recordingStartedAt;
    state = RECORD_READY;
    setLed(false);
}

void record_begin() {
    pinMode(RECORD_LED_PIN, OUTPUT);
    setLed(false);
}

void record_button_pressed(uint32_t nowMs, uint8_t heldMask) {
    if (state == RECORD_IDLE) {
        recordingStartedAt = nowMs;
        lastRecordedMask = heldMask;
        state = RECORDING;
        lastLedMs = nowMs;
        setLed(true);

        if (heldMask != 0) {
            events[eventCount++] = {0, heldMask};
        }
    } else if (state == RECORDING) {
        stopRecording(nowMs);
    } else if (state == RECORD_READY) {
        playbackIndex = 0;
        playbackStartedAt = nowMs;
        state = RECORD_PLAYING;
    }
}

void record_capture(uint32_t nowMs, uint8_t heldMask) {
    if (state != RECORDING || heldMask == lastRecordedMask) return;

    events[eventCount++] = {nowMs - recordingStartedAt, heldMask};
    lastRecordedMask = heldMask;

    if (eventCount >= RECORD_MAX_EVENTS) {
    stopRecording(nowMs);
    capacityWarning = true;
    }
    
}

uint8_t record_update(uint32_t nowMs) {
    if (state == RECORDING) {
        const uint32_t ledSteps = (nowMs - lastLedMs) / LED_INTERVAL_MS;
        lastLedMs += ledSteps * LED_INTERVAL_MS;

        if (ledSteps % 2 != 0) setLed(!ledOn);
    }

    if (state != RECORD_PLAYING) return 0;

    const uint32_t elapsedMs = nowMs - playbackStartedAt;
    while (playbackIndex < eventCount && elapsedMs >= events[playbackIndex].elapsedMs) {
        playbackMask = events[playbackIndex].heldMask;
        ++playbackIndex;
    }

    if (playbackIndex >= eventCount && elapsedMs >= recordingDurationMs) {
        playbackMask = 0;
        eventCount = 0;
        state = RECORD_IDLE;
    }

    return playbackMask;
}

RecordState record_get_state() {
    return state;
}

bool record_take_capacity_warning() {
    bool warning = capacityWarning;
    capacityWarning = false;
    return warning;
}
