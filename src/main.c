#include <stdio.h>
#include <stdlib.h>

#include "core/context.h"
#include "libs/parse_arg.h"
#include "ui/display.h"

#include "ui/input.c"

int main(int argc, char *argv[])
{ // Write C code here
    printf("%zu", sizeof(char));

    context ctx = get_configuration_from_user(argc, argv);
    request_player_names(&ctx);

    unsigned int round = 0;

    // Set up some snakes and ladders based on your example
    ctx.board[6].role = is_ladder_start;  // Position 7
    ctx.board[18].role = is_ladder_start; // Position 9
    ctx.board[45].role = is_ladder_start; // Position 11
    ctx.board[56].role = is_ladder_start; // Position 13
    ctx.board[78].role = is_ladder_start; // Position 16
    ctx.board[99].role = is_ladder_start; // Position 19

    board_display display = board_display_new(&ctx);
    while (true)
    {
        printf("Round %u\n", round);
        board_display_print(&display, &ctx);
        break;
    };

    context_free(ctx);

    return 0;
}