#pragma once

#ifndef CSNAKE_DISPLAY_H
#define CSNAKE_DISPLAY_H


typedef struct board_display
{
    char *const buf;
} board_display;

board_display board_display_new(const context *const ctx);
board_display board_display_free(board_display *display);

void board_display_print(const board_display *const board, const context *const ctx);

#endif // CSNAKE_DISPLAY_H