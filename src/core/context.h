/**
 * @file CSnakeLadderConfig.h
 * @brief Header file containing functions for game configuration in Snake and Ladder.
 *
 * This header file defines functions for obtaining game configuration from the user. It also includes a declaration for a helper function used in the process.
 *
 */
#pragma once

#ifndef CSNAKE_CONTEXT_H
#define CSNAKE_CONTEXT_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <time.h>
/**
 * @brief Game difficulty levels
 */
typedef enum
{
    DIFFICULTY_EASY = 0,
    DIFFICULTY_MEDIUM = 1,
    DIFFICULTY_HARD = 3,
    __DIFFICULTY_LAST = 4,
} difficulty_level;

/**
 * @enum role
 * @brief Representing the role of a point on the board
 */
typedef enum role
{
    /// @brief No Role
    none = 0,

    /// @brief Point represents the start of the ladder.
    is_ladder_start = 1,
    is_ladder_end = 2,
    /// @brief Represents the head of the snake
    is_snake_head = 3,

    /** /// @brief Point represents a ladder.
    // is_ladder = 1,
 /// @brief Point represents a snake.
    is_snake = 2,*/

} role;

/**
 * @typedef board_cell
 * @brief Structure representing a single cell on the game board.
 */
typedef struct board_cell
{
    /**
     * @brief The role associated with the point (ladder or snake), or unspecified (NULL) if not applicable.
     */
    role role;
} board_cell;

/**
 * @typedef player
 * @brief Structure representing a player in the Snake and Ladder game.
 */
typedef struct player
{
    uint16_t position;
    char *name;
} player;

/**
 * @brief Structure representing the context for a game of Snake and Ladder.
 */
typedef struct context
{
    /* Basic Game Settings */
    const difficulty_level difficulty;

    /* Game Rules */
    const bool require_exact_roll; // 1 = must roll exact number to win, 0 = can exceed
    const bool allow_double_turn;  // 1 = extra turn on six, 0 = no extra turn

    /**
     * @brief The number of players participating in the game.
     */
    const uint8_t number_of_players;
    /**
     * @brief The size of the game board (number of squares on each side, assuming a square board).
     */
    const uint8_t board_size;

    role *const board;
    player *const players;
} context;

/**
 * @brief Creates a new game context with the specified settings
 * @param difficulty The game difficulty level
 * @param require_exact_roll Whether exact roll is required to win
 * @param allow_double_turn Whether double turns are allowed on six
 * @param number_of_players Number of players (1-255)
 * @param board_size Size of the game board
 */
context context_new(
    difficulty_level difficulty,
    bool require_exact_roll,
    bool allow_double_turn,
    uint8_t number_of_players,
    uint8_t board_size);

void context_free(context ctx);

#endif // CSNAKE_CONTEXT_H