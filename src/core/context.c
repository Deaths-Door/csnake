#include "context.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

context context_new(
    difficulty_level difficulty,
    bool require_exact_roll,
    bool allow_double_turn,
    uint8_t number_of_players,
    uint8_t board_size)
{
    assert(number_of_players > 0 && "Must have at least 1 player");
    assert(board_size != 0 && "Board size must be greater than 0");

    const size_t total_cells = (size_t)board_size * board_size;

    board_cell *const board = calloc(total_cells, sizeof(board_cell));

    if (board == NULL)
    {
        perror("Failed to allocate board");
        exit(1);
    }

    player *const players = calloc(number_of_players, sizeof(player));

    if (players == NULL)
    {
        perror("Failed to allocate players");
        exit(1);
    }

    const context context = {
        .difficulty = difficulty,
        .require_exact_roll = require_exact_roll,
        .allow_double_turn = allow_double_turn,
        .number_of_players = number_of_players,
        .board_size = board_size,
        .board = board,
        .players = players,
    };

    return context;
};

void context_free(context ctx)
{
    free(ctx.board);
    free(ctx.players);
};

void context_generate_board(context *ctx) {
};