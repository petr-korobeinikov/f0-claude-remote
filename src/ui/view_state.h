#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "../core/keymap_key.h"
#include "../core/layout.h"
#include "../core/layout_notice.h"
#include "../core/link.h"
#include "../core/mode.h"
#include "../core/option.h"

typedef struct {
    Mode mode;
    KeymapKey voice_key;
    Link link;
    bool legend;
    uint8_t charge;
    bool charging;
    const Layout* layout;
    const LayoutNotice* notice;
    const LayoutCell* flash;
    const LayoutCell* sent;
    bool options[OptionMAX];
    Option cursor;
} ViewState;
