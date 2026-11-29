#pragma once

#include "transport_key.h"

#define KEY_SEQUENCE_KEYS 2

typedef struct {
    TransportKey keys[KEY_SEQUENCE_KEYS];
} KeySequence;
