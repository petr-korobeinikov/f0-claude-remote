#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "action.h"
#include "key_sequence.h"

bool feedback_vibrates(Action action, bool vibration);

uint32_t feedback_flash_ms(Action action, const KeySequence* sequence);

uint32_t feedback_sent_ms(Action action);
