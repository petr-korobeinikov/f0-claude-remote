#include "layout_reader.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/* LayoutMark has no …MAX, as a switch is over it, so the marks are pairs. */
#define LAYOUT_READER_MARKS 9

struct LayoutReader {
    Layout layout;
    bool named[KeymapKeyMAX][LayoutGestureMAX];

    TransportKey* keys;
    size_t key_count;

    char* texts;
    size_t text_count;
};

typedef struct {
    LayoutMark mark;
    const char* name;
} LayoutReaderMark;

static const char* const layout_reader_type = "Claude Remote Layout";
static const char* const layout_reader_version = "1";

static const size_t layout_reader_size_max = 4096;

/* A key's name is a byte at least, with a space before the next. */
static const size_t layout_reader_key_size_min = 2;

static const KeymapKey layout_reader_no_button = KeymapKeyMAX;

static const LayoutGesture layout_reader_no_gesture = LayoutGestureMAX;

static const char* const layout_reader_voice = "voice";
static const char* const layout_reader_next_layout = "next layout";

static const char* const layout_reader_buttons[KeymapKeyMAX] = {
    [KeymapKeyUp] = "Up",
    [KeymapKeyDown] = "Down",
    [KeymapKeyLeft] = "Left",
    [KeymapKeyRight] = "Right",
    [KeymapKeyOk] = "OK",
};

static const char* const layout_reader_gestures[LayoutGestureMAX] = {
    [LayoutGestureTap] = "tap",
    [LayoutGestureHold] = "hold",
};

/* Claude Code keeps Ctrl+C, D, H, I and M, and a terminal takes A, B and Z: those have no row. */
static const char* const layout_reader_keys[TransportKeyMAX] = {
    [TransportKeyArrowDown] = "down",
    [TransportKeyArrowLeft] = "left",
    [TransportKeyArrowRight] = "right",
    [TransportKeyArrowUp] = "up",
    [TransportKeyBackspace] = "backspace",
    [TransportKeyControlE] = "ctrl+e",
    [TransportKeyControlF] = "ctrl+f",
    [TransportKeyControlG] = "ctrl+g",
    [TransportKeyControlJ] = "ctrl+j",
    [TransportKeyControlK] = "ctrl+k",
    [TransportKeyControlL] = "ctrl+l",
    [TransportKeyControlN] = "ctrl+n",
    [TransportKeyControlO] = "ctrl+o",
    [TransportKeyControlP] = "ctrl+p",
    [TransportKeyControlQ] = "ctrl+q",
    [TransportKeyControlR] = "ctrl+r",
    [TransportKeyControlS] = "ctrl+s",
    [TransportKeyControlT] = "ctrl+t",
    [TransportKeyControlU] = "ctrl+u",
    [TransportKeyControlV] = "ctrl+v",
    [TransportKeyControlW] = "ctrl+w",
    [TransportKeyControlX] = "ctrl+x",
    [TransportKeyControlY] = "ctrl+y",
    [TransportKeyDelete] = "delete",
    [TransportKeyEnd] = "end",
    [TransportKeyEnter] = "enter",
    [TransportKeyEsc] = "esc",
    [TransportKeyHome] = "home",
    [TransportKeyPageDown] = "pagedown",
    [TransportKeyPageUp] = "pageup",
    [TransportKeySpace] = "space",
    [TransportKeyTab] = "tab",
};

static const LayoutReaderMark layout_reader_marks[LAYOUT_READER_MARKS] = {
    {LayoutMarkArrowUp, "Up"},
    {LayoutMarkArrowDown, "Down"},
    {LayoutMarkArrowLeft, "Left"},
    {LayoutMarkArrowRight, "Right"},
    {LayoutMarkPageUp, "PageUp"},
    {LayoutMarkPageDown, "PageDown"},
    {LayoutMarkEnter, "Enter"},
    {LayoutMarkCommand, "Command"},
    {LayoutMarkVoice, "Voice"},
};

/* <ctype.h> is undefined for a negative char, which a byte above 0x7F is where char is signed. */
static bool layout_reader_is_printable(char c) {
    return c >= ' ' && c <= '~';
}

static char layout_reader_fold(char c) {
    return c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c;
}

static bool layout_reader_is_text(const char* value) {
    if(value[0] == '\0') {
        return false;
    }

    for(const char* c = value; *c != '\0'; c++) {
        if(!layout_reader_is_printable(*c)) {
            return false;
        }
    }

    return true;
}

static bool layout_reader_names(const char* value, size_t length, const char* name) {
    if(name == NULL || strlen(name) != length) {
        return false;
    }

    for(size_t i = 0; i < length; i++) {
        if(layout_reader_fold(value[i]) != layout_reader_fold(name[i])) {
            return false;
        }
    }

    return true;
}

static KeymapKey layout_reader_button(const char* value) {
    for(KeymapKey button = KeymapKeyUp; button < KeymapKeyMAX; button++) {
        if(layout_reader_names(value, strlen(value), layout_reader_buttons[button])) {
            return button;
        }
    }

    return layout_reader_no_button;
}

static LayoutGesture layout_reader_gesture(const char* value) {
    for(LayoutGesture gesture = LayoutGestureTap; gesture < LayoutGestureMAX; gesture++) {
        if(layout_reader_names(value, strlen(value), layout_reader_gestures[gesture])) {
            return gesture;
        }
    }

    return layout_reader_no_gesture;
}

static bool layout_reader_key(const char* name, size_t length, TransportKey* key) {
    for(TransportKey candidate = TransportKeyArrowDown; candidate < TransportKeyMAX; candidate++) {
        if(layout_reader_names(name, length, layout_reader_keys[candidate])) {
            *key = candidate;

            return true;
        }
    }

    return false;
}

/* The keys go past the last cell written, and stay only if their block's cell is whole. */
static bool
    layout_reader_take_keys(LayoutReader* layout_reader, const char* value, KeySequence* keys) {
    size_t room = layout_reader_size_max / layout_reader_key_size_min - layout_reader->key_count;
    TransportKey* run = &layout_reader->keys[layout_reader->key_count];
    size_t count = 0;
    const char* name = value;

    while(true) {
        size_t length = strcspn(name, " ");

        if(count == room || !layout_reader_key(name, length, &run[count])) {
            return false;
        }

        count++;

        if(name[length] == '\0') {
            break;
        }

        name += length + 1;
    }

    keys->keys = run;
    keys->count = count;

    return true;
}

static bool layout_reader_take_mark(const char* value, LayoutLabel* label) {
    for(size_t i = 0; i < LAYOUT_READER_MARKS; i++) {
        if(layout_reader_names(value, strlen(value), layout_reader_marks[i].name)) {
            label->mark = layout_reader_marks[i].mark;

            return true;
        }
    }

    return false;
}

/* Like the keys, a text goes past the last one kept: a cell's stays only with a whole cell, the
 * name at once. */
static bool
    layout_reader_take_text(LayoutReader* layout_reader, const char* value, const char** text) {
    size_t size = strlen(value) + 1;

    if(!layout_reader_is_text(value) ||
       size > layout_reader_size_max - layout_reader->text_count) {
        return false;
    }

    *text = memcpy(&layout_reader->texts[layout_reader->text_count], value, size);

    return true;
}

static LayoutRejectionReason layout_reader_take_action(
    LayoutReader* layout_reader,
    const char* value,
    LayoutGesture gesture,
    LayoutCell* cell) {
    if(layout_reader_names(value, strlen(value), layout_reader_voice)) {
        cell->action = ActionVoiceStart;

        return gesture == LayoutGestureHold ? LayoutRejectionReasonNone :
                                              LayoutRejectionReasonVoice;
    }

    if(layout_reader_names(value, strlen(value), layout_reader_next_layout)) {
        cell->action = ActionNextLayout;

        return LayoutRejectionReasonNone;
    }

    cell->action = ActionSend;

    return layout_reader_take_keys(layout_reader, value, &cell->keys) ? LayoutRejectionReasonNone :
                                                                        LayoutRejectionReasonKey;
}

static void layout_reader_reject(
    const LayoutSource* source,
    LayoutRejectionReason reason,
    LayoutRejection* rejection) {
    rejection->reason = reason;
    rejection->line = layout_source_line(source);
}

/* Only the first block not loaded is told of: a reason held already stays. */
static void layout_reader_reject_block(
    const LayoutSource* source,
    LayoutRejectionReason reason,
    LayoutRejection* rejection) {
    if(rejection->reason == LayoutRejectionReasonNone) {
        layout_reader_reject(source, reason, rejection);
    }
}

/* False for a pair named before, whole or not, which rejects the file. It is told at its gesture,
 * where the pair is whole and the last read is the mistake's own. */
static bool layout_reader_read_block(
    LayoutReader* layout_reader,
    LayoutSource* source,
    KeymapKey button,
    LayoutRejection* rejection) {
    if(button == layout_reader_no_button) {
        layout_reader_reject_block(source, LayoutRejectionReasonButton, rejection);
    }

    const char* value = NULL;
    LayoutGesture gesture = layout_reader_no_gesture;

    if(layout_source_read(source, "gesture", &value) == LayoutSourceReadValue) {
        gesture = layout_reader_gesture(value);
    }

    if(gesture == layout_reader_no_gesture) {
        layout_reader_reject_block(source, LayoutRejectionReasonGesture, rejection);
    }

    bool paired = button != layout_reader_no_button && gesture != layout_reader_no_gesture;

    if(paired && layout_reader->named[button][gesture]) {
        layout_reader_reject(source, LayoutRejectionReasonRepeat, rejection);

        return false;
    }

    LayoutCell cell = {.action = ActionNone};
    LayoutRejectionReason action = LayoutRejectionReasonAction;

    if(layout_source_read(source, "action", &value) == LayoutSourceReadValue) {
        action = layout_reader_take_action(layout_reader, value, gesture, &cell);
    }

    bool whole = action == LayoutRejectionReasonNone;

    if(!whole) {
        layout_reader_reject_block(source, action, rejection);
    }

    if(layout_source_read(source, "mark", &value) == LayoutSourceReadValue &&
       !layout_reader_take_mark(value, &cell.label)) {
        layout_reader_reject_block(source, LayoutRejectionReasonMark, rejection);
        whole = false;
    }

    if(layout_source_read(source, "text", &value) == LayoutSourceReadValue &&
       !layout_reader_take_text(layout_reader, value, &cell.label.text)) {
        layout_reader_reject_block(source, LayoutRejectionReasonText, rejection);
        whole = false;
    }

    if(!paired) {
        return true;
    }

    layout_reader->named[button][gesture] = true;

    if(!whole) {
        return true;
    }

    layout_reader->layout.cells[button][gesture] = cell;
    layout_reader->key_count += cell.keys.count;

    if(cell.label.text != NULL) {
        layout_reader->text_count += strlen(cell.label.text) + 1;
    }

    return true;
}

static bool layout_reader_read_opening(
    LayoutReader* layout_reader,
    LayoutSource* source,
    LayoutRejection* rejection) {
    const char* value = NULL;

    if(layout_source_read(source, "Filetype", &value) != LayoutSourceReadValue ||
       strcmp(value, layout_reader_type) != 0) {
        layout_reader_reject(source, LayoutRejectionReasonType, rejection);

        return false;
    }

    if(layout_source_read(source, "Version", &value) != LayoutSourceReadValue ||
       strcmp(value, layout_reader_version) != 0) {
        layout_reader_reject(source, LayoutRejectionReasonVersion, rejection);

        return false;
    }

    if(layout_source_read(source, "Name", &value) != LayoutSourceReadValue ||
       !layout_reader_take_text(layout_reader, value, &layout_reader->layout.name)) {
        layout_reader_reject(source, LayoutRejectionReasonName, rejection);

        return false;
    }

    layout_reader->text_count += strlen(layout_reader->layout.name) + 1;

    return true;
}

LayoutReader* layout_reader_alloc(void) {
    LayoutReader* layout_reader = malloc(sizeof(LayoutReader));
    layout_reader->keys =
        malloc(layout_reader_size_max / layout_reader_key_size_min * sizeof(TransportKey));
    layout_reader->texts = malloc(layout_reader_size_max);

    return layout_reader;
}

void layout_reader_free(LayoutReader* layout_reader) {
    free(layout_reader->keys);
    free(layout_reader->texts);
    free(layout_reader);
}

const Layout* layout_reader_read(
    LayoutReader* layout_reader,
    LayoutSource* source,
    LayoutRejection* rejection) {
    layout_reader->layout = (Layout){0};
    memset(layout_reader->named, 0, sizeof(layout_reader->named));
    layout_reader->key_count = 0;
    layout_reader->text_count = 0;
    *rejection = (LayoutRejection){LayoutRejectionReasonNone, 0};

    if(layout_source_size(source) > layout_reader_size_max) {
        layout_reader_reject(source, LayoutRejectionReasonSize, rejection);

        return NULL;
    }

    if(!layout_reader_read_opening(layout_reader, source, rejection)) {
        return NULL;
    }

    const char* value = NULL;
    LayoutSourceRead read = layout_source_read(source, "button", &value);

    while(read == LayoutSourceReadValue) {
        if(!layout_reader_read_block(
               layout_reader, source, layout_reader_button(value), rejection)) {
            return NULL;
        }

        read = layout_source_read(source, "button", &value);
    }

    if(read != LayoutSourceReadEnd) {
        layout_reader_reject(source, LayoutRejectionReasonField, rejection);

        return NULL;
    }

    return &layout_reader->layout;
}
