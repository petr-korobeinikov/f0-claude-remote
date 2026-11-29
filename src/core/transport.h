#pragma once

#include "transport_key.h"

typedef struct Transport Transport;

void transport_press(Transport* transport, TransportKey key);

void transport_release(Transport* transport, TransportKey key);

void transport_offer(Transport* transport);

void transport_withdraw(Transport* transport);
