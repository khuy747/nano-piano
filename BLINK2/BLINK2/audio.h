#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>

void audio_begin();
void audio_set_notes(uint8_t heldMask);
void audio_set_metronome(bool enabled, uint32_t nowMs);
void audio_update(uint32_t nowMs);
void audio_capacity_warning(uint32_t nowMs);

#endif
