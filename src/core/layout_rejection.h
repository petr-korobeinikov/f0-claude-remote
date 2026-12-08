#pragma once

#include <stddef.h>

typedef enum {
    LayoutRejectionReasonSize,
    LayoutRejectionReasonType,
    LayoutRejectionReasonVersion,
    LayoutRejectionReasonName,
    LayoutRejectionReasonField,
    LayoutRejectionReasonRepeat,
} LayoutRejectionReason;

/* A line of 0 tells of none. */
typedef struct {
    LayoutRejectionReason reason;
    size_t line;
} LayoutRejection;
