#include "cli.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "argument_yy.tab.h"
#include "mode/mode.h"

bool is_expecting_argument = false;

static int yy_argc;
static const char * const * yy_argv;
static int yy_i;

void version(void) {
    puts(
    # include "version.inc"
    );
    print_supported_modes(stdout);
}

void usage(void) {
    puts(
        "histui [-m | --mode MODE] <verb> ...\n"
        "\tOptions:\n"
        "\t\t-m --mode NAME : select the history parser (default: bash)\n"
        "\t\t-v --version   : print version and supported modes\n"
        "\t\t-h --help\n"
        "\tVerbs:\n"
        "\t\tenable            : print a script to enable histui in the current shell\n"
        "\t\ttui [tui-options] : run histui normally\n"
        "\t\t\t--caseless : ignore case while searching\n"
        "\t\t\t--fuzzy    : employ fuzzy searching\n"
    );
}

void enable(void) {
    puts(enable_text);
}

/* Lexical analysis of a poor man.
 * Using Flex would be problematic because our input
 *  is not stored in an actual buffer (not in a defined
 *  behaviour way anyways).
 */
#define YIELD(v) ++yy_i; return v
int argument_yy_lex(void) {
    for (; yy_i < yy_argc;) {
        if (is_expecting_argument) {
            is_expecting_argument = false;
            argument_yy_lval.strval = yy_argv[yy_i];
            YIELD(ARGUMENT);
        }

        if (!strcmp(yy_argv[yy_i], "--help")
        ||  !strcmp(yy_argv[yy_i], "-h")) {
            YIELD(HELP);
        } else
        if (!strcmp(yy_argv[yy_i], "--version")
        ||  !strcmp(yy_argv[yy_i], "-v")) {
            YIELD(VERSION);
        } else
        if (!strcmp(yy_argv[yy_i], "--mode")
        ||  !strcmp(yy_argv[yy_i], "-m")) {
            YIELD(MODE);
        } else
        if (!strcmp(yy_argv[yy_i], "tui")) {
            YIELD(TUI);
        } else
        if (!strcmp(yy_argv[yy_i], "enable")) {
            YIELD(ENABLE);
        } else
        if (!strcmp(yy_argv[yy_i], "--execute")) {
            YIELD(EXECUTE);
        } else
        if (!strcmp(yy_argv[yy_i], "--fuzzy")) {
            YIELD(FUZZY);
        } else
        if (!strcmp(yy_argv[yy_i], "--caseless")) {
            YIELD(CASELESS);
        } else
        if (!strcmp(yy_argv[yy_i], "--group")) {
            YIELD(GROUP);
        } else
        if (!strcmp(yy_argv[yy_i], "--input")) {
            YIELD(INPUT);
        } else {
            YIELD(YYUNDEF);
        }
    }

    YIELD(YYEOF);
}

void argument_yy_error([[ maybe_unused ]] const char * const s) {
    fputs("Argument parsing failed.\n", stderr);
    usage();
    exit(2);
}

void parse_arguments(const int argc, const char * const * const argv) {
  #if 0
    argument_yy_debug = 1;
  #endif

    if (argc < 2) {
        usage();
        exit(1);
    }

    yy_argc = argc - 1;
    yy_argv = argv + 1;

    argument_yy_parse();
}
