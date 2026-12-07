#include "layout_source_file.h"

#include <flipper_format/flipper_format.h>
#include <flipper_format/flipper_format_i.h>
#include <furi.h>
#include <stdint.h>
#include <toolbox/stream/stream.h>

struct LayoutSource {
    FlipperFormat* format;
    bool opened;
    size_t size;
    FuriString* value;
};

/* The stat's size, not the stream's size_t (file_stream.c:134): past 4 GB the reader's cap would
 * see its low bits. */
static size_t layout_source_file_size(Storage* storage, const char* path) {
    FileInfo info;
    if(storage_common_stat(storage, path, &info) != FSE_OK) {
        return 0;
    }
    return info.size > SIZE_MAX ? SIZE_MAX : (size_t)info.size;
}

/* A file that does not open is a source of no byte, so the reader rejects it by its own rule. */
LayoutSource* layout_source_file_alloc(Storage* storage, const char* path) {
    LayoutSource* source = malloc(sizeof(LayoutSource));
    source->format = flipper_format_file_alloc(storage);
    flipper_format_set_strict_mode(source->format, true);
    source->opened = flipper_format_file_open_existing(source->format, path);
    source->size = source->opened ? layout_source_file_size(storage, path) : 0;
    source->value = furi_string_alloc();
    return source;
}

/* The file is closed whatever the open answered (storage.h:80). */
void layout_source_file_free(LayoutSource* source) {
    furi_string_free(source->value);
    flipper_format_file_close(source->format);
    flipper_format_free(source->format);
    free(source);
}

size_t layout_source_size(const LayoutSource* source) {
    return source->size;
}

/* A strict string read fails alike at another key, at the end and on an empty value
 * (flipper_format_stream.c:76, :107-117, :197-231), so a read of no bytes asks first whether the
 * key is next (:353-366), and the position goes back for the read that follows. */
LayoutSourceRead layout_source_read(LayoutSource* source, const char* key, const char** value) {
    if(!source->opened) {
        return LayoutSourceReadEnd;
    }
    Stream* stream = flipper_format_get_raw_stream(source->format);
    size_t position = stream_tell(stream);
    bool next = flipper_format_read_hex(source->format, key, NULL, 0);
    bool end = stream_eof(stream);
    if(!stream_seek(stream, (int32_t)position, StreamOffsetFromStart)) {
        return LayoutSourceReadEnd;
    }
    if(!next) {
        return end ? LayoutSourceReadEnd : LayoutSourceReadOther;
    }
    if(!flipper_format_read_string(source->format, key, source->value)) {
        furi_string_reset(source->value);
    }
    *value = furi_string_get_cstr(source->value);
    return LayoutSourceReadValue;
}
