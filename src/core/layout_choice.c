#include "layout_choice.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/* A pass per name keeps two names in memory however many files there are, and the folder is
 * closed before a read, since an open one holds its next opener (storage_external_api.c:351).
 * A name opening with a dot is the Mac's: it keeps a file's metadata in a `._` file beside it
 * (ditto(1), --rsrc). */
static bool layout_choice_least_past(LayoutFolder* layout_folder, const char* tried, char* least) {
    bool found = false;
    layout_folder_open(layout_folder);
    const char* name = NULL;
    while((name = layout_folder_next(layout_folder)) != NULL) {
        if(name[0] != '.' && strlen(name) < LAYOUT_FOLDER_NAME_SIZE && strcmp(name, tried) > 0 &&
           (!found || strcmp(name, least) < 0)) {
            strcpy(least, name);
            found = true;
        }
    }
    layout_folder_close(layout_folder);
    return found;
}

const Layout*
    layout_choice_first(LayoutFolder* layout_folder, const Layout* fallback, LayoutNotice* notice) {
    char* tried = malloc(LAYOUT_FOLDER_NAME_SIZE);
    char* least = malloc(LAYOUT_FOLDER_NAME_SIZE);
    tried[0] = '\0';
    notice->file[0] = '\0';
    const Layout* layout = NULL;
    LayoutRejection rejection;
    while(layout == NULL && layout_choice_least_past(layout_folder, tried, least)) {
        layout = layout_folder_read(layout_folder, least, &rejection);
        if(rejection.reason != LayoutRejectionReasonNone && notice->file[0] == '\0') {
            strcpy(notice->file, least);
            notice->loaded = layout != NULL;
            notice->rejection = rejection;
        }
        strcpy(tried, least);
    }
    free(least);
    free(tried);
    return layout != NULL ? layout : fallback;
}
