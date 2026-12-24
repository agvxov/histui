%{
    #include "entry.h"
    #include "storage.h"
    #include "mode/mode.h"
    static long timestamp;

%}
%option nodefault
%option noyywrap
%option nounput noinput
%%
\#[[:digit:]]+  { timestamp = strtoll(yytext+1, NULL, 10); }
.*              { insert_entry((entry_t){ timestamp, yytext }); }
\n              { ; }
%%

void bash_parse(void) {
    bash_history_in = history_in;
    bash_history_lex();
}
