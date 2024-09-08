#ifndef FIRST_H
#define FIRST_H

#include <stdio.h>
#include "table.h"
#include "errors.h"

#define COMMA_DELIM ","
#define OPCODE_PLACE_SHIFT 11
#define SOURCE_PLACE_SHIFT 7
#define DEST_PLACE_SHIFT 3

#define SOURCE_REGISTER_PLACE 6;
#define DEST_REGISTER_PLACE 3

#define A_INDEX 2
#define R_INDEX 1
#define E_INDEX 0

/**
 * Performs the first pass of the assembler, processing macro definitions and symbol declarations.
 * @param am_name The name of the addressing mode.
 * @param macros The table containing macro definitions.
 * @param symbols The table containing symbol definitions.
 * @param symbol_list A pointer to the list of symbols.
 * @return 0 on success, or an error code on failure.
 */
int firstPass(char *am_name, table macros, table symbols, node *symbol_list);

/**
 * Encodes and processes data arguments.
 * @param arg The argument to be processed.
 * @param am_name The name of the addressing mode.
 * @param error_count Pointer to an integer to track error occurrences.
 * @param line_count The line number where the argument was found.
 */
void code_data(char *arg, char *am_name, int *error_count, int line_count);

/**
 * Encodes and processes string arguments.
 * @param arg The string argument to be processed.
 * @param am_name The name of the addressing mode.
 * @param error_count Pointer to an integer to track error occurrences.
 * @param line_count The line number where the argument was found.
 */
void code_string(char *arg, char *am_name, int *error_count, int line_count);

/**
 * Marks external symbols in the symbol table.
 * @param arg The external symbol argument.
 * @param am_name The name of the addressing mode.
 * @param line_count The line number where the symbol was found.
 * @param symbols The table containing symbol definitions.
 * @param macros The table containing macro definitions.
 */
void mark_extern(char *arg, char *am_name, int line_count, table symbols, table macros);

/**
 * Encodes and processes opcode instructions.
 * @param opcode The opcode instruction to be processed.
 * @param arg The argument for the opcode.
 * @param am_name The name of the addressing mode.
 * @param error_count Pointer to an integer to track error occurrences.
 * @param line_count The line number where the opcode was found.
 * @param symbol_list A pointer to the list of symbols.
 */
void code_opcode(char *opcode, char *arg, char *am_name, int *error_count, int line_count, node *symbol_list);


#endif