#include "context.h"

typedef struct ladder_limits
{

    const uint8_t ladder_count, length, max_horizontal;
} ladder_limits;

const uint16_t random(const uint16_t min, const uint16_t max)
{
    return min + rand() / (RAND_MAX / (max - min + 1) + 1);
}

#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))

ladder_limits get_ladder_limits(const uint8_t board_size, const difficulty_level difficulty)
{
    const uint8_t base_ladders = board_size / 2;
    uint8_t min_ladders, max_ladders, length, max_horizontal;

    switch (difficulty)
    {
    case DIFFICULTY_EASY:
        min_ladders = base_ladders;
        max_ladders = base_ladders + 2;
        length = 4 + board_size / 10;
        max_horizontal = 2;
        break;
    case DIFFICULTY_MEDIUM:
        min_ladders = max(1, base_ladders - 1);
        max_ladders = base_ladders;
        length = 3 + board_size / 12;
        max_horizontal = 3;
        break;
    case DIFFICULTY_HARD:
        min_ladders = max(1, base_ladders / 2);
        max_ladders = max(2, base_ladders - 1);
        length = 2 + board_size / 15;
        max_horizontal = 4;
        break;
    default:
        break;
    };

    const uint8_t ladder_count = random(min_ladders, max_ladders);
    return (ladder_limits){
        .ladder_count = ladder_count,
        .length = length,
        .max_horizontal = max_horizontal,
    };
}

const uint8_t u8sqrt(uint8_t n)
{
    if (n < 4)
        return 1; // 1,2,3 → 1
    if (n < 9)
        return 2; // 4–8 → 2
    if (n < 16)
        return 3; // 9–15 → 3
    if (n < 25)
        return 4; // 16–24 → 4
    if (n < 36)
        return 5; // 25–35 → 5
    if (n < 49)
        return 6; // 36–48 → 6
    if (n < 64)
        return 7; // 49–63 → 7
    if (n < 81)
        return 8; // 64–80 → 8
    if (n < 100)
        return 9; // 81–99 → 9
    if (n < 121)
        return 10; // 100–120 → 10
    if (n < 144)
        return 11; // 121–143 → 11
    if (n < 169)
        return 12; // 144–168 → 12
    if (n < 196)
        return 13; // 169–195 → 13
    if (n < 225)
        return 14; // 196–224 → 14
    return 15;     // 225–255 → 15
}

bool context_is_occupied(const context *const ctx, const uint16_t index)
{
    return ctx->board[index] == is_ladder_start || ctx->board[index] == is_ladder_end;
}

void context_generate_ladders(const context *const ctx)
{
    ladder_limits limits = get_ladder_limits(ctx->board_size, ctx->difficulty);

    const uint16_t ladder_start = 2;
    const uint16_t ladder_end = ctx->board_size * (ctx->board_size / 3);

    const uint8_t l_sq = limits.length * limits.length;

    for (uint8_t i = 0; i < limits.ladder_count; i++)
    {
        uint8_t h = random(1, limits.max_horizontal);
        if (random(0, 1))
            h = -h; // 50% chance left, 50% right
        const uint8_t v = u8sqrt(l_sq + h * h);

        uint16_t start;

        // Prevents overlap
        // do
        // {
        start = random(ladder_start, ladder_end);
        //  } while (!context_is_occupied(ctx, start));

        uint16_t end = start + h + v * ctx->board_size;

        // do
        //{
        // break;
        // TODO:impl this
        //  } while (!context_is_occupied(ctx, end))

        ctx->board[start] = is_ladder_start;
        ctx->board[end] = is_ladder_end;
    }
}

context context_new(
    difficulty_level difficulty,
    bool require_exact_roll,
    bool allow_double_turn,
    uint8_t number_of_players,
    uint8_t board_size)
{
    assert(number_of_players > 0 && "Must have at least 1 player");
    assert(board_size != 0 && "Board size must be greater than 0");

    player *const players = calloc(number_of_players, sizeof(player));

    if (players == NULL)
    {
        perror("Failed to allocate players");
        exit(1);
    }

    role *const board = calloc(board_size * board_size, sizeof(role));

    if (board == NULL)
    {
        perror("Failed to allocate for ladders");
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

    srand(time(NULL));

    context_generate_ladders(&context);
    return context;
};

void context_free(context ctx)
{
    free(ctx.board);
    free(ctx.players);
};
