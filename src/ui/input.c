
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../libs/parse_arg.h"
#include "../core/context.h"

unsigned int input_uint(const char *const message)
{
    // https://sekrit.de/webdocs/c/beginners-guide-away-from-scanf.html
    long a;
    char buf[1024]; // use 1KiB just to be sure

    do
    {
        printf(message);
        if (!fgets(buf, 1024, stdin))
        {

            // reading input failed, so retry
            continue;
        }

        // have some input, convert it to integer:
        char *endptr;

        errno = 0; // reset error number
        a = strtol(buf, &endptr, 10);

        // Out of range
        //  no character was read
        // *endptr is neither end of string nor newline, so we didn't convert the *whole* input

        if ((errno == ERANGE) || (endptr == buf) || (*endptr && *endptr != '\n'))
        {
            printf("Invalid number, try again.\n");
        }

        else
        {
            break;
        }
    } while (true);
    return a;
};

void input_str_only(char *buf, unsigned int size)
{

    // ok so buf cant be null (else fgets fails)
    if (fgets(buf, size, stdin))
    {
        // Removing the newline that is read from the ffgets
        buf[strcspn(buf, "\n")] = 0;
    }
    else
    {
        printf("cant read idk why");
    }
};
void input_str(const char *const message, char *buf, unsigned int size)
{
    printf(message);
    input_str_only(buf, size);
};
const bool is_players_valid(const int players)
{
    // UINT8_MAX is the value when argument is not passed via command line
    if (players == 0 || players > UINT8_MAX)
    {
        fprintf(stderr, "Invalid player count: %d\n", players);
        fprintf(stderr, "   Must be between 1 and %d\n", UINT8_MAX - 1);

        return false;
    };

    return true;
};

const bool is_board_size_valid(const int board_size)
{
    const uint8_t BOARD_MIN = 5;
    // UINT8_MAX is the value when argument is not passed via command line

    if (board_size < BOARD_MIN || board_size > UINT8_MAX)
    {
        fprintf(stderr, "Invalid board size: %d\n", board_size, board_size);
        fprintf(stderr, "   Must be between %dx%d and %ux%u\n", BOARD_MIN, BOARD_MIN, UINT8_MAX - 1, UINT8_MAX - 1);
        return false;
    };

    return true;
};

const char *const difficulty_to_string(unsigned int diff)
{
    switch (diff)
    {
    case DIFFICULTY_EASY:
        return "easy";
    case DIFFICULTY_MEDIUM:
        return "medium";
    case DIFFICULTY_HARD:
        return "hard";
    default:
        return "unknown";
    }
};

const difficulty_level difficulty_valid(const char *const difficulty)
{

    if (difficulty != NULL)
    {
        if (strcmp(difficulty, difficulty_to_string(DIFFICULTY_EASY)) == 0)
        {
            return DIFFICULTY_EASY;
        }
        else if (strcmp(difficulty, difficulty_to_string(DIFFICULTY_MEDIUM)) == 0)
        {
            return DIFFICULTY_MEDIUM;
        }
        else if (strcmp(difficulty, difficulty_to_string(DIFFICULTY_HARD)) == 0)

        {
            return DIFFICULTY_HARD;
        }
    }

    fprintf(stderr, "Invalid difficulty: %s\n", difficulty);
    fprintf(stderr, "   Must be %s, %s, or %s \n",
            difficulty_to_string(DIFFICULTY_EASY), difficulty_to_string(DIFFICULTY_MEDIUM), difficulty_to_string(DIFFICULTY_HARD));
    return __DIFFICULTY_LAST;
};

// https://www.geeksforgeeks.org/dsa/c-program-to-trim-leading-white-spaces-from-string
void trim_str(char *s)
{

    // Pointer to the beginning of the trimmed string
    char *ptr = s;

    // Skip leading spaces
    while (*s == ' ')
        s++;

    // Shift remaining characters to the beginning
    while (*ptr++ = *s++)
        ;
}

;
context get_configuration_from_user(int argc, char *argv[])
{
    // this has to be a pointer
    const unsigned int DIFFICULTY_BUF_SIZE = 10;
    char *difficulty_str = malloc(DIFFICULTY_BUF_SIZE * sizeof(char));

    if (difficulty_str == NULL)
    {
        perror("failed to alloc memory for difficulty");
        exit(1);
    };

    unsigned int require_exact_roll = false;
    unsigned int allow_double_turn = true;
    int number_of_players = UINT8_MAX;
    int board_size = UINT8_MAX;

    args_option_t options[] = {
        ARGS_OPTION("-d", "--difficulty", ARGTYPE_STRING, &difficulty_str),
        ARGS_OPTION("-p", "--players", ARGTYPE_INT, &number_of_players),
        ARGS_OPTION("-s", "--size", ARGTYPE_INT, &board_size),
        ARGS_FLAG("-e", false, &require_exact_roll),
        ARGS_FLAG("-dbl", false, &allow_double_turn),
        ARGS_END_OF_OPTIONS,
    };

    // Parse all arguments and convert to target types
    if (parse_arguments(argc, argv, options) < 0)
    {
        printf("Error parsing arguments:\n%s\n", parse_arguments_error_string());
        exit(1);
    };

    // is default basically
    while ((number_of_players == UINT8_MAX) || !is_players_valid(number_of_players))
    {
        number_of_players = input_uint("Enter number of players: ");
    };
    // is default basically

    while ((board_size == UINT8_MAX) || !is_board_size_valid(board_size))
    {
        board_size = input_uint("Enter board size: ");
    };

    difficulty_level difficulty = difficulty_valid(difficulty_str);
    while (difficulty == __DIFFICULTY_LAST)
    {
        input_str("Enter the difficulty (easy,medium,hard):", difficulty_str, DIFFICULTY_BUF_SIZE);
        trim_str(difficulty_str);
        difficulty = difficulty_valid(difficulty_str);
    };

    free(difficulty_str);
    return context_new(difficulty, (bool)require_exact_roll, (bool)allow_double_turn, (uint8_t)number_of_players, (uint8_t)board_size);
};

void request_player_names(context *ctx)
{
    for (size_t i = 0; i < ctx->number_of_players; i++)
    {
        const unsigned int BUF_SIZE = 10;
        char *buf = malloc(BUF_SIZE * sizeof(char));

        if (!buf)
        {
            perror("failed to alloc memory for player name");
            exit(1);
        }

        printf("Enter name of player %u: ", (unsigned)i + 1);
        input_str_only(buf, BUF_SIZE);
        ctx->players[i].name = buf;
    }
}