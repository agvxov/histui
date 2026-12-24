%token HELP VERSION EXECUTE
%token TUI ENABLE
%token FUZZY CASELESS GROUP INPUT MODE
%{
    #include <stdio.h>
    #include <stdlib.h>
    #include "cli.h"
    #include "tui.h"
    #include "storage.h"
    #include "mode/mode.h"
    extern bool do_execute;
    extern bool is_expecting_argument;
%}
%union { const char * strval; }
%token<strval> ARGUMENT
%%
histui_args: global_args verb_and_args
    ;

global_args: %empty
    | global_args global_arg
    ;

global_arg: HELP            { usage();   exit(0); }
    | VERSION               { version(); exit(0); }
    | mode_flag ARGUMENT    {
        if (select_mode_by_name($2)) {
            fprintf(stderr, "Unknown mode '%s'.\n", $2);
            print_supported_modes(stderr);
            exit(2);
        }
    }
    ;

mode_flag: MODE { is_expecting_argument = true; }
    ;

verb_and_args: ENABLE   { enable(); exit(0); }
    | TUI tui_args      { ; }
    ;

tui_args: %empty
    | EXECUTE  tui_args { do_execute  = true; }
    | FUZZY    tui_args { is_fuzzy    = true; }
    | CASELESS tui_args { is_caseless = true; }
    | GROUP    tui_args { is_grouped  = true; }
    | input ARGUMENT tui_args { initial_text = $2; }
    ;

input: INPUT { is_expecting_argument = true; }
%%
