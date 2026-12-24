%{
    #include "entry.h"
    #include "storage.h"
    #include "mode/mode.h"
    static long timestamp;

    static char * deescape_backslash(char * s) {
        /* NOTE: Fish always escapes user backslashes in its history file;
         *        that is, they always come in pairs, i.e. "\\".
         *       However, new lines are stored as
         *        literal '\' literal 'n' (no doubling).
         */
        char * si = s;
        for (char * ss = s; *ss != '\0'; si++, ss++) {
            if (*ss == '\\') {
                if (*(ss+1) == 'n') {
                    *si = '\n';
                } else {
                    *si = '\\';
                }
                ++ss;
            } else {
                *si = *ss;
            }
        }
        *si = '\0';

        return s;
    }

%}
%option nodefault
%option noyywrap
%option nounput noinput
%%
-\x20cmd:\x20.* {
    yytext = yytext+sizeof("- cmd: ")-1;
    yytext = deescape_backslash(yytext);

    insert_entry((entry_t){ timestamp, yytext });
}
\x20\x20when:\x20[[:digit:]]+ {
    timestamp = strtoll(yytext+sizeof("  when: ")-1, NULL, 10);
}
\x20\x20paths:\n { ; } /* optional directive, irrelevant to us */
\x20{4}-\x20.*\n { ; } /* list elements belonging to `path:` ^^^ */
\n { ; }
.  { ; } /* This should not be feasible unless someone corrupted the history file.
            Regardless, crashing because of that is not a good idea.
          */
%%

void fish_parse(void) {
    fish_history_in = history_in;
    fish_history_lex();
}
