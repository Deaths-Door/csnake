#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "../core/context.h"
#include "display.h"
// https://stackoverflow.com/a/809465
/** A compile time assertion check.
 *
 *  Validate at compile time that the predicate is true without
 *  generating code. This can be used at any point in a source file
 *  where typedef is legal.
 *
 *  On success, compilation proceeds normally.
 *
 *  On failure, attempts to typedef an array type of negative size. The
 *  offending line will look like
 *      typedef assertion_failed_file_h_42[-1]
 *  where file is the content of the second parameter which should
 *  typically be related in some obvious way to the containing file
 *  name, 42 is the line number in the file on which the assertion
 *  appears, and -1 is the result of a calculation based on the
 *  predicate failing.
 *
 *  \param predicate The predicate to test. It must evaluate to
 *  something that can be coerced to a normal C boolean.
 *
 *  \param file A sequence of legal identifier characters that should
 *  uniquely identify the source file in which this condition appears.
 */
#define CASSERT(predicate, file) _impl_CASSERT_LINE(predicate, __LINE__, file)

#define _impl_PASTE(a, b) a##b
#define _impl_CASSERT_LINE(predicate, line, file) \
    typedef char _impl_PASTE(assertion_failed_##file##_, line)[2 * !!(predicate) - 1];

// Define the horizontal border segment for one cell (e.g., "+----------" for a single cell boundary).
const char HORIZONTAL_BORDER[] = "+----------";
const char CELL_PATTERN[] = "|          ";

CASSERT((sizeof(HORIZONTAL_BORDER) / sizeof(HORIZONTAL_BORDER[0])) == sizeof(CELL_PATTERN) / sizeof(CELL_PATTERN[0]), display_h);

// Calculate the length of the horizontal border segment, excluding the null terminator.
// sizeof(HORIZONTAL_BORDER) = 12 (11 characters + 1 null terminator).
// HORIZONTAL_BORDER_LEN = 12 - 1 = 11 characters.
const size_t PATTERN_DISPLAY_LEN = sizeof(HORIZONTAL_BORDER) / sizeof(HORIZONTAL_BORDER[0]) - 1;

const size_t CELL_HEIGHT = 3;

size_t board_display_width(const context *const ctx)
{
    return PATTERN_DISPLAY_LEN * (size_t)ctx->board_size + 1;
}

size_t board_display_height(const context *const ctx)
{
    return CELL_HEIGHT * (size_t)ctx->board_size + (size_t)ctx->board_size + 1;
}

board_display board_display_alloc(const context *const ctx)
{

    // Calculate the buffer size for the board's string representation, excluding newlines.
    // +----------+----------+----------+----------+----------+----------+----------+----------+----------+----------+
    // |          |          |          |          |          |          |          |          |          |          |'
    // |    21    |    22    |    23    |    24    |    25    |    26    |    27    |    28    |    29    |    30    |',
    // |          |       \-\|    ¥     |     ¥    |          |          |    ¥     |          |    ¥     |  finish  |',
    // +----------+----------+----------+----------+----------+----------+----------+----------+----------+----------+

    // Calculate the buffer size for the board's string representation, including newlines.
    // Assumptions:
    // - The board is n x n, where n = ctx->board_size.
    // - Each row (cell, spacer, or border) has a width of sn + 1 characters, where s is the width of a single cell's separator tile (e.g., "+----------" for s=11), and the newline.
    // - Each of the n cell rows contributes 3 content rows, for a total of 3n rows.
    // - There are n + 1 horizontal border rows (e.g., "+----------+...+").
    // - Total rows: 3n (cell content) + (n + 1) (borders) = 4n + 1.
    // - Total size = (4n + 1)(sn+1) (row content)
    // we dont nee to add a +1 for null terminator, since the newline is basically the null terminator
    const size_t BUF_SIZE = board_display_height(ctx) * board_display_width(ctx);
    char *const buf = malloc(BUF_SIZE * sizeof(char));

    if (buf == NULL)
    {
        perror("Failed to allocate buffer");
        exit(1);
    }
    board_display display = {.buf = buf};

    return display;
}

char *repeat_pattern_line(char **ptr, const size_t times, const char *const pattern, const size_t len, const char replacement)
{
    // Append the border token
    for (size_t j = 0; j < times; j++)
    {
        memcpy(*ptr, pattern, len);
        *ptr += len;
    }
    *(*ptr - 1) = replacement;
    *((*ptr)++) = '\n';
};

void repeat_cell_pattern(char **ptr, const context *const ctx)
{
    repeat_pattern_line(ptr, ctx->board_size, CELL_PATTERN, PATTERN_DISPLAY_LEN, '|');
};

uint16_t find_ladder_start(const context *const ctx, uint16_t end)
{

    for (uint16_t i = end; i > 0; i--)
    {
        if (ctx->board[i] == is_ladder_start)
        {
            return i;
        }
    }

    printf("error reached here");
}

void draw_ladder_piece(const int x, const int y, const char *const pattern, char **ptr, const context *const ctx)
{

    const size_t offset = x * PATTERN_DISPLAY_LEN + y * board_display_width(ctx);
    printf("drawing piece with %d and copying %d ", offset, strlen(pattern));

    memcpy(*ptr + offset, pattern, strlen(pattern));
}

// ptr must be
void bresenham_line(const int x0, const int y0, const int x1, const int y1, const char *const pattern, char **ptr, const context *const ctx)
{
    int dx = x1 - x0;
    int dy = y1 - y0;
    int xi = 1;
    if (dx < 0)
    {
        xi = -1;
        dx = -dx;
    }

    int D = 2 * dx - dy;
    int x = x0;

    for (int y = y0; y < y1; y++)
    {
        draw_ladder_piece(x, y, pattern, ptr, ctx);

        if (D > 0)
        {
            x += xi;
            D += 2 * dx - dy;
        }
        else
        {
            D += 2 * dx;
        }
    }
}

void draw_ladder(char **ptr, size_t start, const context *const ctx)
{
    printf("drawing ladder at %d", start);
    const uint16_t ladder_end = (uint16_t)start;
    const uint16_t ladder_start = find_ladder_start(ctx, ladder_end);

    const int x0 = ladder_start % (uint16_t)(ctx->board_size);
    const int x1 = ladder_end % (uint16_t)(ctx->board_size);
    const int y0 = ladder_start / (uint16_t)(ctx->board_size);
    const int y1 = ladder_end / (uint16_t)(ctx->board_size);
    printf("with (%d,%d) to (%d,%d)", x0, y0, x1, y1);

    // then end is ahead thus use bottom left position
    // else end is behind start thus use bottom right
    const char *pattern = (x1 > x0) ? "/-/" : "\\-\\";

    // ptr is currently at the '|' char in the middle row
    // and the 1 is for the whitespace so it doesnt go on the border
    const size_t pattern_offset = strlen(pattern) + 1;
    const size_t width = board_display_width(ctx);
    const size_t ptr_offset = width + ((x1 > x0) ? pattern_offset : PATTERN_DISPLAY_LEN - pattern_offset);

    printf("offset of %d", ptr_offset);
    *ptr += ptr_offset;
    bresenham_line(x0, y0, x1, y1, pattern, ptr, ctx);
    // position it back
    printf("finishing calc..");
    *ptr -= ptr_offset;
};

void repeat_cell_pattern_with_number(char **ptr, const context *const ctx, size_t *start, size_t offset)
{
    // same as repeat_pattern_line but adds a new line

    // Append the border token
    for (size_t j = 0; j < ctx->board_size; j++)
    {
        memcpy(*ptr, CELL_PATTERN, PATTERN_DISPLAY_LEN);

        // change
        char number_buf[10];
        int len = sprintf(number_buf, "%d", *start);
        memcpy((*ptr + PATTERN_DISPLAY_LEN / 2), number_buf, len);

        // since we print from the end to start we need to look at the end
        if (ctx->board[*start] == is_ladder_end)
        {

            draw_ladder(ptr, *start, ctx);
        }

        *start += offset;

        // --

        *ptr += PATTERN_DISPLAY_LEN;
    }
    *(*ptr - 1) = '|';
    *((*ptr)++) = '\n';
}

void repeat_horizontal_border_pattern(char **ptr, const context *const ctx)
{
    repeat_pattern_line(ptr, ctx->board_size, HORIZONTAL_BORDER, PATTERN_DISPLAY_LEN, '+');
}

board_display board_display_new(const context *const ctx)
{
    board_display display = board_display_alloc(ctx);

    char *ptr = display.buf;
    size_t cell_number = (size_t)ctx->board_size * (size_t)ctx->board_size;
    int offset = -1;
    for (size_t i = 0; i < ctx->board_size; i++)
    {
        repeat_horizontal_border_pattern(&ptr, ctx);
        repeat_cell_pattern(&ptr, ctx);

        repeat_cell_pattern_with_number(&ptr, ctx, &cell_number, offset);
        cell_number -= (size_t)ctx->board_size + offset;
        offset = -offset;

        repeat_cell_pattern(&ptr, ctx);
    }

    repeat_horizontal_border_pattern(&ptr, ctx);

    *ptr = '\0';
    return display;
}

void board_display_print(const board_display *const board, const context *const ctx)
{
    printf("%s", board->buf);
}

board_display board_display_free(board_display *display)
{
    free(display->buf);
}