#include <stdio.h>
#include <stdlib.h>

#include "core/context.h"
#include "libs/parse_arg.h"
#include "io.c"

int main(int argc, char *argv[])
{
    context ctx = get_configuration_from_user(argc, argv);
    request_player_names(&ctx);

    context_free(ctx);

    return 0;
}