#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

#include <stdio.h>
#include <ctype.h>
#include "table.h"
#include "utils.h"
#include "errors.h"


#define MAX_LINE_LENGTH 82

/**
 * Performs the preprocessing step for the assembler, handling macro expansion and initial setup.
 * @param as_name The name of the .as file to be processed.
 * @param macros The table containing macro definitions.
 * @return 0 on success, or an error code on failure.
 */
int pre_assembler(char *as_name, table macros);

/**
 * Builds the body of a macro by appending lines to the current macro body.
 * @param curr_body A pointer to an array of strings representing the current macro body.
 * @param line The line to be added to the macro body.
 */
void build_macro_body(char **curr_body, char *line);

/**
 * Checks if a line corresponds to a valid macro definition.
 * @param rest The portion of the line after the macro keyword.
 * @param macros The table containing macro definitions.
 * @return 1 if the line is a valid macro definition, 0 otherwise.
 */
int check_macro_line(char *rest, table macros);

/**
 * Checks if the length of a line exceeds the maximum allowed length.
 * @param line The line to be checked.
 * @return 1 if the line length exceeds the limit, 0 otherwise.
 */
int check_line_length(char *line);



#endif