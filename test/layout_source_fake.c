#include "layout_source_fake.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

struct LayoutSource {
    LayoutSourceFakeField* fields;
    size_t count;
    size_t next;
    size_t size;
    char* value;
};

static size_t layout_source_fake_line_size(const LayoutSourceFakeField* field) {
    return strlen(field->key) + strlen(": ") + strlen(field->value) + strlen("\n");
}

LayoutSource* layout_source_fake_alloc(const LayoutSourceFakeField* fields, size_t count) {
    LayoutSource* source = malloc(sizeof(LayoutSource));
    assert(source);
    source->fields = malloc(count * sizeof(LayoutSourceFakeField));
    assert(source->fields);
    memcpy(source->fields, fields, count * sizeof(LayoutSourceFakeField));
    source->count = count;
    source->next = 0;
    source->size = 0;
    for(size_t i = 0; i < count; i++) {
        source->size += layout_source_fake_line_size(&fields[i]);
    }
    source->value = NULL;
    return source;
}

void layout_source_fake_free(LayoutSource* source) {
    free(source->value);
    free(source->fields);
    free(source);
}

void layout_source_fake_set_size(LayoutSource* source, size_t size) {
    source->size = size;
}

size_t layout_source_size(const LayoutSource* source) {
    return source->size;
}

/* Each value is a copy freed at the next read, so the sanitizers stop a reader that kept one. */
LayoutSourceRead layout_source_read(LayoutSource* source, const char* key, const char** value) {
    free(source->value);
    source->value = NULL;
    if(source->next == source->count) {
        return LayoutSourceReadEnd;
    }
    const LayoutSourceFakeField* field = &source->fields[source->next];
    if(strcmp(field->key, key) != 0) {
        return LayoutSourceReadOther;
    }
    source->value = strdup(field->value);
    assert(source->value);
    source->next++;
    *value = source->value;
    return LayoutSourceReadValue;
}
