#include "mode.h"

#include <stddef.h>
#include <string.h>

void bash_parse(void);
void fish_parse(void);

static const char bash_enable[] = {
    #embed "bash/enable.sh.inc"
    , '\0'
};

static const char fish_enable[] = {
    #embed "fish/enable.fish.inc"
    , '\0'
};

static const struct {
    const char * name;
    const char * label;
    void (*parse)(void);
    const char * enable;
} modes[] = {
    [MODE_BASH] = { "bash", "Bash", bash_parse, bash_enable },
    [MODE_FISH] = { "fish", "Fish", fish_parse, fish_enable },
};

#define MODE_COUNT (sizeof modes / sizeof modes[0])

mode_e mode                 = MODE_BASH;
const char * mode_label     = "Bash";
void (*parse_history)(void) = bash_parse;
const char * enable_text    = bash_enable;
FILE * history_in           = NULL;

static void select_mode(const mode_e m) {
    mode          = m;
    mode_label    = modes[m].label;
    parse_history = modes[m].parse;
    enable_text   = modes[m].enable;
}

int select_mode_by_name(const char * const name) {
    for (size_t i = 0; i < MODE_COUNT; i++) {
        if (strcmp(name, modes[i].name) == 0) {
            select_mode((mode_e)i);
            return 0;
        }
    }
    return 1;
}

void print_supported_modes(FILE * const out) {
    fputs("Supported modes:", out);
    for (size_t i = 0; i < MODE_COUNT; i++) {
        fprintf(out, " %s%s", modes[i].name, i == MODE_BASH ? "(default)" : "");
    }
    fputc('\n', out);
}
