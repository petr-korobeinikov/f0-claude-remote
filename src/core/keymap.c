#include "keymap.h"

#include <stdlib.h>
#include <string.h>

struct Keymap {
    const Layout* layout;
    const LayoutNotice* notice;

    const OptionList* option_list;
    size_t options[OptionMAX];
    size_t cursor;
    size_t first_shown_row;

    Mode mode;
    KeymapKey voice_key;
    Link link;
    bool legend;

    bool pressed[KeymapKeyMAX];

    KeymapWait wait;
    const LayoutCell* action_cell;
};

typedef size_t (*KeymapStep)(size_t index, size_t count);

typedef Action (*KeymapRowTap)(Keymap* keymap, KeymapKey key, Option option);

/* The firmware's fast advertising lasts 60 s (gap.c:430-435), and stopping sooner than the 30 s
 * Bluetooth gives pairing, plus the walk to the Mac's settings, cuts the link just paired. */
static const uint32_t keymap_link_wait_ms = 60000;

static const LayoutCell keymap_no_cell = {.action = ActionNone};

static const KeymapKey keymap_no_voice_key = KeymapKeyMAX;

static const KeymapKey keymap_notice_key = KeymapKeyOk;

static const Link keymap_other_links[LinkMAX] = {
    [LinkBluetooth] = LinkUsb,
    [LinkUsb] = LinkBluetooth,
};

static const Action keymap_layout_steps[KeymapKeyMAX] = {
    [KeymapKeyLeft] = ActionPreviousLayout,
    [KeymapKeyRight] = ActionNextLayout,
};

static size_t keymap_next(size_t index, size_t count) {
    return (index + 1) % count;
}

static size_t keymap_previous(size_t index, size_t count) {
    return (index + count - 1) % count;
}

static const KeymapStep keymap_steps[KeymapKeyMAX] = {
    [KeymapKeyUp] = keymap_previous,
    [KeymapKeyDown] = keymap_next,
    [KeymapKeyLeft] = keymap_previous,
    [KeymapKeyRight] = keymap_next,
};

static uint32_t keymap_mode_wait_ms(Mode mode) {
    switch(mode) {
    case ModeNoLink:
    case ModeVoiceCut:
    case ModeOptionsNoLink:
    case ModeNoticeNoLink:
        return keymap_link_wait_ms;
    case ModeMain:
    case ModeVoice:
    case ModeOptions:
    case ModeNotice:
    case ModeStopped:
        break;
    }

    return 0;
}

static KeymapWait keymap_wait_entering(const Keymap* keymap, Mode mode, Link link) {
    bool waited = keymap_mode_wait_ms(keymap->mode) > 0;
    bool waits = keymap_mode_wait_ms(mode) > 0;

    if(waits && (!waited || link != keymap->link)) {
        return KeymapWaitStart;
    }

    if(waited && !waits) {
        return KeymapWaitStop;
    }

    return KeymapWaitKeep;
}

static void keymap_forget_presses(Keymap* keymap) {
    memset(keymap->pressed, 0, sizeof(keymap->pressed));
}

static void keymap_set_screen(Keymap* keymap, Mode mode, Link link) {
    if(mode != keymap->mode || link != keymap->link) {
        keymap->wait = keymap_wait_entering(keymap, mode, link);
        keymap->mode = mode;
        keymap->link = link;
        keymap_forget_presses(keymap);
    }
}

static void keymap_set_mode(Keymap* keymap, Mode mode) {
    keymap_set_screen(keymap, mode, keymap->link);
}

static const LayoutCell*
    keymap_layout_cell(const Keymap* keymap, KeymapKey key, KeymapEvent event) {
    if(event == KeymapEventShort) {
        return &keymap->layout->cells[key][LayoutGestureTap];
    }

    if(event == KeymapEventLong) {
        return &keymap->layout->cells[key][LayoutGestureHold];
    }

    return &keymap_no_cell;
}

static void keymap_forget_answer(Keymap* keymap) {
    keymap->wait = KeymapWaitKeep;
    keymap->action_cell = &keymap_no_cell;
}

static Action keymap_tap_option(Keymap* keymap, KeymapKey key, Option option) {
    size_t value_count = keymap->option_list->options[option].value_count;
    keymap->options[option] = keymap_steps[key](keymap->options[option], value_count);

    return ActionNone;
}

static Action keymap_tap_layout(Keymap* keymap, KeymapKey key, Option option) {
    (void)keymap;
    (void)option;

    return keymap_layout_steps[key];
}

static const KeymapRowTap keymap_row_taps[OptionListRowKindMAX] = {
    [OptionListRowKindOption] = keymap_tap_option,
    [OptionListRowKindLayout] = keymap_tap_layout,
};

static void keymap_move_cursor(Keymap* keymap, size_t row) {
    size_t shown_row_count = keymap->option_list->shown_row_count;

    keymap->cursor = row;

    if(row < keymap->first_shown_row) {
        keymap->first_shown_row = row;
    } else if(row >= keymap->first_shown_row + shown_row_count) {
        keymap->first_shown_row = row + 1 - shown_row_count;
    }
}

static Action keymap_tap_options(Keymap* keymap, KeymapKey key, Mode closed) {
    const OptionList* option_list = keymap->option_list;

    if(key == KeymapKeyBack) {
        keymap_set_mode(keymap, closed);
    } else if(key == KeymapKeyUp || key == KeymapKeyDown) {
        keymap_move_cursor(keymap, keymap_steps[key](keymap->cursor, option_list->row_count));
    } else if(key == KeymapKeyLeft || key == KeymapKeyRight) {
        const OptionListRow* row = &option_list->rows[keymap->cursor];

        return keymap_row_taps[row->kind](keymap, key, row->option);
    }

    return ActionNone;
}

static bool keymap_ends_notice(KeymapKey key, KeymapEvent event) {
    return key == keymap_notice_key && event == KeymapEventShort;
}

Keymap*
    keymap_alloc(const Layout* layout, const LayoutNotice* notice, const OptionList* option_list) {
    Keymap* keymap = malloc(sizeof(Keymap));
    keymap->layout = layout;
    keymap->notice = notice;
    keymap->option_list = option_list;

    for(Option option = OptionVibration; option < OptionMAX; option++) {
        keymap->options[option] = option_list->options[option].opening_value;
    }

    keymap->cursor = 0;
    keymap->first_shown_row = 0;
    keymap->mode = notice->file[0] != '\0' ? ModeNoticeNoLink : ModeNoLink;
    keymap->voice_key = keymap_no_voice_key;
    keymap->link = LinkBluetooth;
    keymap->legend = true;
    keymap_forget_presses(keymap);
    keymap->wait = KeymapWaitStart;
    keymap->action_cell = &keymap_no_cell;

    return keymap;
}

void keymap_free(Keymap* keymap) {
    free(keymap);
}

Action keymap_handle(Keymap* keymap, KeymapKey key, KeymapEvent event) {
    keymap_forget_answer(keymap);

    bool voice_key_released = key == keymap->voice_key && event == KeymapEventRelease;
    bool gesture = event == KeymapEventShort || event == KeymapEventLong;
    bool leaving = key == KeymapKeyBack && event == KeymapEventLong;
    const LayoutCell* cell = keymap_layout_cell(keymap, key, event);

    if(event == KeymapEventPress) {
        keymap->pressed[key] = true;
    } else if(event == KeymapEventRelease) {
        keymap->pressed[key] = false;
    }

    /* The long press fires 300 ms after the press and the tap comes with the release, so a gesture
     * begun on another screen would act here on a press meant for that one: starting over, then
     * Enter or voice on the main screen. Back's hold only leaves, which every screen but voice
     * allows. */
    if(gesture && !keymap->pressed[key] && !leaving) {
        return ActionNone;
    }

    switch(keymap->mode) {
    case ModeMain:
        if(event == KeymapEventPress) {
            keymap->legend = false;
        }

        if(key == KeymapKeyBack) {
            if(event == KeymapEventShort) {
                keymap_set_mode(keymap, ModeOptions);
            }

            break;
        }

        if(cell->action == ActionVoiceStart) {
            keymap->voice_key = key;
            keymap_set_mode(keymap, ModeVoice);
        }

        keymap->action_cell = cell;

        return cell->action;
    case ModeVoice:
        if(!voice_key_released) {
            return ActionNone;
        }

        keymap_set_mode(keymap, ModeMain);

        return ActionVoiceStop;
    case ModeOptions:
        if(event == KeymapEventShort) {
            return keymap_tap_options(keymap, key, ModeMain);
        }

        break;
    case ModeVoiceCut:
        if(voice_key_released) {
            keymap_set_mode(keymap, ModeNoLink);
        }

        break;
    case ModeNoLink:
        if(key == KeymapKeyRight && event == KeymapEventLong) {
            keymap_set_screen(keymap, ModeNoLink, keymap_other_links[keymap->link]);
        }

        break;
    case ModeOptionsNoLink:
        if(event == KeymapEventShort) {
            return keymap_tap_options(keymap, key, ModeNoLink);
        }

        break;
    case ModeNotice:
        if(keymap_ends_notice(key, event)) {
            keymap_set_mode(keymap, ModeMain);
        }

        break;
    case ModeNoticeNoLink:
        if(keymap_ends_notice(key, event)) {
            keymap_set_mode(keymap, ModeNoLink);
        }

        break;
    case ModeStopped:
        if(event != KeymapEventPress) {
            break;
        }

        if(key == KeymapKeyBack) {
            return ActionExit;
        }

        keymap_set_mode(keymap, ModeNoLink);

        return ActionStartOver;
    }

    return leaving ? ActionExit : ActionNone;
}

/* ModeStopped stays: stopping waits for the radio to go idle (furi_hal_bt.c:261-267), and stopping
 * reports a link down itself (bt.c:312), so a report read there is stale. */
Action keymap_set_connected(Keymap* keymap, bool connected) {
    keymap_forget_answer(keymap);

    switch(keymap->mode) {
    case ModeMain:
        if(!connected) {
            keymap_set_mode(keymap, ModeNoLink);
        }

        break;
    case ModeVoice:
        if(!connected) {
            keymap_set_mode(keymap, ModeVoiceCut);

            return ActionVoiceStop;
        }

        break;
    case ModeOptions:
        if(!connected) {
            keymap_set_mode(keymap, ModeOptionsNoLink);
        }

        break;
    case ModeNoLink:
    case ModeVoiceCut:
        if(connected) {
            keymap_set_mode(keymap, ModeMain);
        }

        break;
    case ModeOptionsNoLink:
        if(connected) {
            keymap_set_mode(keymap, ModeOptions);
        }

        break;
    case ModeNotice:
        if(!connected) {
            keymap_set_mode(keymap, ModeNoticeNoLink);
        }

        break;
    case ModeNoticeNoLink:
        if(connected) {
            keymap_set_mode(keymap, ModeNotice);
        }

        break;
    case ModeStopped:
        break;
    }

    return ActionNone;
}

Action keymap_time_out(Keymap* keymap) {
    keymap_forget_answer(keymap);

    if(keymap_wait_ms(keymap) == 0) {
        return ActionNone;
    }

    keymap_set_mode(keymap, ModeStopped);

    return ActionGiveUp;
}

void keymap_set_layout(Keymap* keymap, const Layout* layout) {
    keymap->layout = layout;
    keymap->action_cell = &keymap_no_cell;
    keymap_forget_presses(keymap);
}

void keymap_set_option(Keymap* keymap, Option option, size_t value) {
    keymap->options[option] = value;
}

const LayoutCell* keymap_action_cell(const Keymap* keymap) {
    return keymap->action_cell;
}

KeymapWait keymap_wait(const Keymap* keymap) {
    return keymap->wait;
}

uint32_t keymap_wait_ms(const Keymap* keymap) {
    return keymap_mode_wait_ms(keymap->mode);
}

const Layout* keymap_layout(const Keymap* keymap) {
    return keymap->layout;
}

const LayoutNotice* keymap_notice(const Keymap* keymap) {
    return keymap->notice;
}

Mode keymap_mode(const Keymap* keymap) {
    return keymap->mode;
}

KeymapKey keymap_voice_key(const Keymap* keymap) {
    return keymap->voice_key;
}

Link keymap_link(const Keymap* keymap) {
    return keymap->link;
}

bool keymap_legend(const Keymap* keymap) {
    return keymap->legend;
}

const OptionList* keymap_option_list(const Keymap* keymap) {
    return keymap->option_list;
}

size_t keymap_option(const Keymap* keymap, Option option) {
    return keymap->options[option];
}

size_t keymap_cursor(const Keymap* keymap) {
    return keymap->cursor;
}

size_t keymap_first_shown_row(const Keymap* keymap) {
    return keymap->first_shown_row;
}
