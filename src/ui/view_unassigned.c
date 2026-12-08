#include "view_unassigned.h"

/* The canvas's D_layout_fill_dots: a dot and the next row's, shifted, span 3 px. */
static const size_t view_unassigned_inset = 1;
static const size_t view_unassigned_column_step = 4;
static const size_t view_unassigned_row_step = 2;
static const size_t view_unassigned_row_shift = 2;
static const size_t view_unassigned_motif_width = 3;
static const size_t view_unassigned_motif_height = 1;

static size_t view_unassigned_count(size_t length, size_t motif, size_t step) {
    return (length - motif) / step + 1;
}

static size_t view_unassigned_spare(size_t length, size_t count, size_t motif, size_t step) {
    return (length - ((count - 1) * step + motif)) / 2;
}

void view_unassigned_draw(Canvas* canvas, const ViewUnassignedHalf* half) {
    if(half->width < view_unassigned_motif_width + 2 * view_unassigned_inset ||
       half->height < view_unassigned_motif_height + 2 * view_unassigned_inset) {
        return;
    }
    size_t width = half->width - 2 * view_unassigned_inset;
    size_t height = half->height - 2 * view_unassigned_inset;
    size_t columns =
        view_unassigned_count(width, view_unassigned_motif_width, view_unassigned_column_step);
    size_t rows =
        view_unassigned_count(height, view_unassigned_motif_height, view_unassigned_row_step);
    size_t left = view_unassigned_inset +
                  view_unassigned_spare(
                      width, columns, view_unassigned_motif_width, view_unassigned_column_step);
    size_t top = view_unassigned_inset +
                 view_unassigned_spare(
                     height, rows, view_unassigned_motif_height, view_unassigned_row_step);
    for(size_t row = 0; row < rows; row++) {
        int32_t y = half->y + (int32_t)(top + row * view_unassigned_row_step);
        size_t shift = row % 2 == 1 ? view_unassigned_row_shift : 0;
        for(size_t column = 0; column < columns; column++) {
            int32_t x = half->x + (int32_t)(left + shift + column * view_unassigned_column_step);
            if(x + y >= half->sum_min && x + y <= half->sum_max) {
                canvas_draw_dot(canvas, x, y);
            }
        }
    }
}
