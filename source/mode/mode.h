#ifndef MODE_H
#define MODE_H

#include <stdbool.h>
#include <stdio.h>

/* Mode denotes the underlying software we are reading the history of.
 * It is changed at startup and never after.
 * The moving parts are:
 *  * parser
 *  * enable (cli verb) script
 *
 * It is implicit that parsers consult history_in as their FILE * input.
 *
 * Modes being drag-and-drop-able into source/mode is currently out of scope,
 *  but should be implemented if the number of modes grow meaningfully.
 */

typedef enum {
    MODE_BASH,
    MODE_FISH,
} mode_e;

extern mode_e mode;
extern const char * mode_label;
extern int select_mode_by_name(const char * name);

extern void (*parse_history)(void);
extern const char * enable_text;
extern FILE * history_in;

/* Prints e.g.: "Supported modes: bash(default) fish"
 * The output is machine parsing friendly by design;
 *  space delimited, new line terminated, the default is obvious.
 * I do not guarantee that this interface is stable,
 *  but it should not be changed without a good reason.
 */
extern void print_supported_modes(FILE * out);

#endif
