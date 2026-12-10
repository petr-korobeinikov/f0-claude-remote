#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "action.h"
#include "keymap_key.h"
#include "layout.h"
#include "layout_notice.h"
#include "link.h"
#include "mode.h"
#include "option.h"
#include "option_list.h"
#include "overlay.h"

typedef enum {
    KeymapEventPress,
    KeymapEventShort,
    KeymapEventLong,
    KeymapEventRepeat,
    KeymapEventRelease,
    KeymapEventMAX,
} KeymapEvent;

typedef enum {
    KeymapWaitKeep,
    KeymapWaitStart,
    KeymapWaitStop,
} KeymapWait;

typedef struct Keymap Keymap;

Keymap*
    keymap_alloc(const Layout* layout, const LayoutNotice* notice, const OptionList* option_list);

void keymap_free(Keymap* keymap);

Action keymap_handle(Keymap* keymap, KeymapKey key, KeymapEvent event);

Action keymap_set_connected(Keymap* keymap, bool connected);

Action keymap_time_out(Keymap* keymap);

void keymap_set_layout(Keymap* keymap, const Layout* layout);

void keymap_set_option(Keymap* keymap, Option option, size_t value);

const LayoutCell* keymap_action_cell(const Keymap* keymap);

KeymapWait keymap_wait(const Keymap* keymap);

uint32_t keymap_wait_ms(const Keymap* keymap);

const Layout* keymap_layout(const Keymap* keymap);

const LayoutNotice* keymap_notice(const Keymap* keymap);

Mode keymap_mode(const Keymap* keymap);

Overlay keymap_overlay(const Keymap* keymap);

KeymapKey keymap_voice_key(const Keymap* keymap);

Link keymap_link(const Keymap* keymap);

bool keymap_legend(const Keymap* keymap);

const OptionList* keymap_option_list(const Keymap* keymap);

size_t keymap_option(const Keymap* keymap, Option option);

size_t keymap_cursor(const Keymap* keymap);

size_t keymap_first_shown_row(const Keymap* keymap);
