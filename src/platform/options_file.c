#include "options_file.h"

#include <flipper_format/flipper_format.h>
#include <furi.h>
#include <storage/storage.h>

static const char* const options_file_path = APP_DATA_PATH("options.txt");
static const char* const options_file_type = "Claude Remote Options";
static const uint32_t options_file_version = 1;
static const char* const options_file_layout_key = "Layout";

static const char* const options_file_keys[OptionMAX] = {
    [OptionVibration] = "Vibration",
    [OptionBacklight] = "Backlight",
};

struct OptionsFile {
    Storage* storage;
    bool options[OptionMAX];
    FuriString* layout;
};

OptionsFile* options_file_alloc(void) {
    OptionsFile* options_file = malloc(sizeof(OptionsFile));
    options_file->storage = furi_record_open(RECORD_STORAGE);
    options_file->layout = furi_string_alloc();
    return options_file;
}

void options_file_free(OptionsFile* options_file) {
    furi_string_free(options_file->layout);
    furi_record_close(RECORD_STORAGE);
    free(options_file);
}

/* Each read opens the file anew, since a key is sought forward from where the last read stopped
 * (flipper_format_stream.c:101). */
static bool options_file_open_existing(FlipperFormat* format) {
    FuriString* type = furi_string_alloc();
    uint32_t version = 0;
    bool opened = flipper_format_file_open_existing(format, options_file_path) &&
                  flipper_format_read_header(format, type, &version) &&
                  furi_string_equal_str(type, options_file_type) &&
                  version == options_file_version;
    furi_string_free(type);
    return opened;
}

/* A failed read leaves its argument by the sources alone (flipper_format_stream.c:353), so the
 * value is taken only where the read answers true. The file is closed whatever the open answered
 * (storage.h:80). */
bool options_file_read_option(OptionsFile* options_file, Option option, bool fallback) {
    options_file->options[option] = fallback;

    FlipperFormat* format = flipper_format_file_alloc(options_file->storage);
    bool saved = false;
    if(options_file_open_existing(format) &&
       flipper_format_read_bool(format, options_file_keys[option], &saved, 1)) {
        options_file->options[option] = saved;
    }
    flipper_format_file_close(format);
    flipper_format_free(format);
    return options_file->options[option];
}

const char* options_file_read_layout(OptionsFile* options_file) {
    FlipperFormat* format = flipper_format_file_alloc(options_file->storage);
    if(!options_file_open_existing(format) ||
       !flipper_format_read_string(format, options_file_layout_key, options_file->layout)) {
        furi_string_reset(options_file->layout);
    }
    flipper_format_file_close(format);
    flipper_format_free(format);
    return furi_string_get_cstr(options_file->layout);
}

static void options_file_write(const OptionsFile* options_file) {
    FlipperFormat* format = flipper_format_file_alloc(options_file->storage);
    if(flipper_format_file_open_always(format, options_file_path) &&
       flipper_format_write_header_cstr(format, options_file_type, options_file_version)) {
        /* An empty value would read back as none (flipper_format_stream.c:231). */
        if(!furi_string_empty(options_file->layout)) {
            flipper_format_write_string(format, options_file_layout_key, options_file->layout);
        }
        for(Option option = OptionVibration; option < OptionMAX; option++) {
            flipper_format_write_bool(
                format, options_file_keys[option], &options_file->options[option], 1);
        }
    }
    flipper_format_file_close(format);
    flipper_format_free(format);
}

/* Held before the write, which gets one attempt: held after it, a write cut short would leave the
 * card with no value, and a change back would meet the held one and write nothing. */
void options_file_set_option(OptionsFile* options_file, Option option, bool on) {
    if(on == options_file->options[option]) {
        return;
    }
    options_file->options[option] = on;
    options_file_write(options_file);
}

/* Written at every call: after a move the name always differs from the one held. */
void options_file_set_layout(OptionsFile* options_file, const char* name) {
    furi_string_set_str(options_file->layout, name);
    options_file_write(options_file);
}
