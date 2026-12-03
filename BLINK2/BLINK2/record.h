#ifndef RECORD_H
#define RECORD_H

#include <Arduino.h>

#define RECORD_LED_PIN 10
#define RECORD_MAX_EVENTS 128

enum RecordState : uint8_t {
    RECORD_IDLE,
    RECORDING,
    RECORD_READY,
    RECORD_PLAYING
};

void record_begin();
void record_button_pressed(uint32_t nowMs, uint8_t heldMask);
void record_capture(uint32_t nowMs, uint8_t heldMask);
uint8_t record_update(uint32_t nowMs);
RecordState record_get_state();
bool record_take_capacity_warning();

#endif
