#include <stdio.h>
#include <stdlib.h>

#include "core/context.h"
#include "libs/parse_arg.h"
#include "ui/display.h"

#include "ui/input.c"

int main(int argc, char *argv[])
{
    context ctx = get_configuration_from_user(argc, argv);
    request_player_names(&ctx);

    for (size_t i = 0; i < ctx.board_size; i++)
    {
        for (size_t j = 0; j < ctx.board_size; j++)
        {
            printf("%d ", ctx.board[i * ctx.board_size + j]); // space for readability
        }
        printf("\n"); // newline after each row
    }

    unsigned int round = 0;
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