#include "layout_choice.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

struct LayoutChoice {
    LayoutFolder* layout_folder;
    char in_use[LAYOUT_FOLDER_NAME_SIZE];
    char tried[LAYOUT_FOLDER_NAME_SIZE];
    char nearest[LAYOUT_FOLDER_NAME_SIZE];
};

/* Above zero where name stands past other. */
typedef int (*LayoutChoiceOrder)(const char* name, const char* other);

static int layout_choice_ascending(const char* name, const char* other) {
    return strcmp(name, other);
}

static int layout_choice_descending(const char* name, const char* other) {
    return strcmp(other, name);
}

/* A pass per name keeps three names in memory however many files there are, and the folder is
 * closed before a read, since an open one holds its next opener (storage_external_api.c:351).
 * An empty tried stands before every name in either order.
 * A name opening with a dot is the Mac's: it keeps a file's metadata in a `._` file beside it
 * (ditto(1), --rsrc). */
static bool layout_choice_nearest_past(LayoutChoice* layout_choice, LayoutChoiceOrder order) {
    bool found = false;
    layout_folder_open(layout_choice->layout_folder);
    const char* name = NULL;
    while((name = layout_folder_next(layout_choice->layout_folder)) != NULL) {
        bool candidate = name[0] != '.' && strlen(name) < LAYOUT_FOLDER_NAME_SIZE;
        bool past = layout_choice->tried[0] == '\0' || order(name, layout_choice->tried) > 0;
        bool nearer = past && (!found || order(name, layout_choice->nearest) < 0);
        if(candidate && nearer) {
            strcpy(layout_choice->nearest, name);
            found = true;
        }
    }
    layout_folder_close(layout_choice->layout_folder);
    return found;
}

LayoutChoice* layout_choice_alloc(LayoutFolder* layout_folder) {
    LayoutChoice* layout_choice = malloc(sizeof(LayoutChoice));
    layout_choice->layout_folder = layout_folder;
    layout_choice->in_use[0] = '\0';
    return layout_choice;
}

void layout_choice_free(LayoutChoice* layout_choice) {
    free(layout_choice);
}

/* Downward, since a layout lives until the read after the next layout's: the first by name that
 * gives one, read last, stands, and the last reason written is the first file's by name. */
const Layout*
    layout_choice_first(LayoutChoice* layout_choice, const Layout* fallback, LayoutNotice* notice) {
    layout_choice->tried[0] = '\0';
    layout_choice->in_use[0] = '\0';
    notice->file[0] = '\0';
    const Layout* answer = fallback;
    LayoutRejection rejection;
    while(layout_choice_nearest_past(layout_choice, layout_choice_descending)) {
        const Layout* layout =
            layout_folder_read(layout_choice->layout_folder, layout_choice->nearest, &rejection);
        if(layout != NULL) {
            answer = layout;
            strcpy(layout_choice->in_use, layout_choice->nearest);
        }
        if(rejection.reason != LayoutRejectionReasonNone) {
            strcpy(notice->file, layout_choice->nearest);
            notice->loaded = layout != NULL;
            notice->rejection = rejection;
        }
        strcpy(layout_choice->tried, layout_choice->nearest);
    }
    return answer;
}

/* A NULL end reads to the last name; the end is never read itself. */
static const Layout* layout_choice_read_before(LayoutChoice* layout_choice, const char* end) {
    LayoutRejection rejection;
    while(layout_choice_nearest_past(layout_choice, layout_choice_ascending) &&
          (end == NULL || strcmp(layout_choice->nearest, end) < 0)) {
        const Layout* layout =
            layout_folder_read(layout_choice->layout_folder, layout_choice->nearest, &rejection);
        if(layout != NULL) {
            strcpy(layout_choice->in_use, layout_choice->nearest);
            return layout;
        }
        strcpy(layout_choice->tried, layout_choice->nearest);
    }
    return NULL;
}

/* The names wrap from the last to the first, up to the one in use; from the fallback, whose name
 * is empty, the first pass has read them all. */
static const Layout* layout_choice_after_in_use(LayoutChoice* layout_choice) {
    strcpy(layout_choice->tried, layout_choice->in_use);
    const Layout* layout = layout_choice_read_before(layout_choice, NULL);
    if(layout != NULL) {
        return layout;
    }
    layout_choice->tried[0] = '\0';
    return layout_choice_read_before(layout_choice, layout_choice->in_use);
}

const Layout* layout_choice_next(LayoutChoice* layout_choice, Action action) {
    switch(action) {
    case ActionNextLayout:
        return layout_choice_after_in_use(layout_choice);
    case ActionNone:
    case ActionSend:
    case ActionVoiceStart:
    case ActionVoiceStop:
    case ActionExit:
    case ActionGiveUp:
    case ActionStartOver:
        break;
    }
    return NULL;
}
