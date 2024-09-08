#ifndef ERRORS_H
#define ERRORS_H

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "utils.h"

#define ERROR_AS_FILE_OPENING "Could not open .as file"
#define ERROR_AM_FILE_OPENING "Could not open .am file"
#define ERROR_LINE_LENGTH "Line length is over 80 characters - not as expected"
#define ERROR_ENDMACR_WITHOUT_MACR "There is 'endmacr' word without having macro declaration before"
#define ERROR_MACRO_NAME "Macro name does not meet requirements"
#define ERROR_SYMBOL_LENGTH "Symbol length is too long, keep it in the range 0-31"
#define ERROR_EMPTY_LINE_AFTER_SYMBOL_DECLERATION "Empty line detected after a symbol decleration"
#define ERROR_NOT_ALLOWED_SYMBOL "Symbol detected in a .entry / .extern line"
#define ERROR_COMMAS "Commas in line are incorrectly design"
#define ERROR_ARG_OUT_OF_BOUNDS ".data argument is out of 15-bits bounds"
#define ERROR_ARGUMENT_TYPE "Argumnet does not meet requirments"
#define ERROR_STRING_QUATES "String does not start / end with \""
#define ERROR_MEMORY_LEAK "Memory space reached 4096 - max space"
#define ERROR_STRING_CHAR_NOT_PRINTABLE "One of the string characters is not printable"
#define ERROR_EXISTING_SYMBOL "Existing node in table"
#define ERROR_OPCODE_NOT_FOUND "opcode is not in opcode list"
#define ERROR_SYMBOL_FIRST_CHARACTER "First character of symbol is not alphabetic"
#define ERROR_ENTRY_IS_EXTERN "This entry label defined in .as file also as extern"
#define ERROR_ENTRY_MISS_DECLERATION "Entry symbol argument does not declared anywhere in .as file"
#define ERROR_SYMBOL_ARGUMENT_NOT_FOUND "Symbol detected as parameter, but does not have decleration"


/**
 * Checks if the given line is empty (i.e., contains only whitespace).
 * @param line Pointer to the string to be checked.
 * @return 1 if the line is empty, 0 otherwise.
 */
int empty_line(char *line);

/**
 * Prints an error message to the standard error stream.
 * @param error The error message to be printed.
 * @param file The name of the file where the error occurred.
 * @param line The line number where the error occurred.
 */
void print_err(char *error, const char *file, int line);

/**
 * Checks if a given data number token is within the valid range for `.data` arguments.
 * @param token The token representing the data number.
 * @param am_name The name of the addressing mode.
 * @param line_count The line number where the token was found.
 * @return 1 if the token is within bounds, 0 otherwise.
 */
int check_data_num(char *token, char *am_name, int line_count);

/**
 * Validates a symbol according to specific requirements.
 * @param word The symbol to be validated.
 * @param line_after_word Additional information from the line following the symbol.
 * @param am_name The name of the addressing mode.
 * @param line_count The line number where the symbol was found.
 * @return 1 if the symbol meets the requirements, 0 otherwise.
 */
int check_symbol(char *word, char *line_after_word, char *am_name, int line_count);

/**
 * Determines the type of operand specified by the token.
 * @param token The token representing the operand.
 * @param am_name The name of the addressing mode.
 * @param line_count The line number where the token was found.
 * @return The type of operand as an integer.
 */
int get_operand_type(char *token, char *am_name, int line_count);

#endif