#ifndef UTILS_H
#define UTILS_H

#define MAX_LINE 82
#define MAX_SYMBOL_LENGTH 31
#define OPCODE_SIZE 16
#define MEMORY_SPACE 4096
#define SHRT_MIN  (-16384)
#define SHRT_MAX  16383
#define AS_EXTENSION ".as"
#define AM_EXTENSION ".am"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <string.h>

struct instruction {
    char *name;
    int arg_count;
    int legal_src[4];
    int legal_dst[4];
};

typedef struct symbol {
    int count;
    int type[4];/* 0: DATA, 1: OPCODE, 2: EXTERN, 3: ENTRY */
} *symbol;

typedef struct symbol_parameter {
    int index;
    int line;
} *symbol_parameter;


extern int IC;
extern int DC;
extern short data_image[MEMORY_SPACE];
extern short code_image[MEMORY_SPACE];

/**
 * Allocates memory of the specified size and handles allocation errors.
 * @param size The size of memory to allocate in bytes.
 * @return A pointer to the allocated memory, or NULL if the allocation fails.
 */
void *my_malloc(size_t size);

/**
 * Appends an extension to an original string.
 * @param original The original string.
 * @param extension The extension to be added to the original string.
 * @return A new string with the extension appended, or NULL if the allocation fails.
 */
char *add_extension(char *original, char *extension);

/**
 * Duplicates a string by allocating new memory and copying the content.
 * @param s The string to be duplicated.
 * @return A pointer to the new duplicate string, or NULL if the allocation fails.
 */
char *strdup(const char *s);

/**
 * Checks if a line is empty (i.e., contains only whitespace).
 * @param line The line to be checked.
 * @return 1 if the line is empty, 0 otherwise.
 */
int is_empty_line(char *line);

/**
 * Checks if a word is in a list of saved words (e.g., keywords or reserved words).
 * @param word The word to be checked.
 * @return 1 if the word is in the list of saved words, 0 otherwise.
 */
int is_saved_word(char *word);

/**
 * Extracts a substring from a source string.
 * @param source The source string.
 * @param start The starting index of the substring (inclusive).
 * @param end The ending index of the substring (exclusive).
 * @return A new string containing the substring, or NULL if the allocation fails.
 */
char *substring(const char *source, int start, int end);

/**
 * Checks if a string contains only alphabetic and numeric characters.
 * @param word The string to be checked.
 * @return 1 if the string contains only alphabetic and numeric characters, 0 otherwise.
 */
int alpha_and_numeric_only_string(char *word);

/**
 * Converts an integer to a binary representation and stores it in a short.
 * @param value The integer value to convert.
 * @param binary Pointer to a short where the binary representation will be stored.
 */
void int_to_binary(int value, short *binary);

/**
 * Performs a linear search on an array of `struct instruction` to find a target string.
 * @param arr The array of instructions to search.
 * @param size The size of the array.
 * @param target The string to search for.
 * @return The index of the target string if found, -1 otherwise.
 */
int linear_search(struct instruction arr[], int size, const char *target);

/**
 * Checks if all elements in an integer array are zeros.
 * @param arr The array to be checked.
 * @param size The size of the array.
 * @return 1 if all elements are zeros, 0 otherwise.
 */
int is_all_zeros(int arr[], int size);

/**
 * Checks if a name corresponds to a valid opcode.
 * @param name The name to be checked.
 * @return 1 if the name is a valid opcode, 0 otherwise.
 */
int is_opcode(char *name);

/**
 * Checks if commas in an argument are placed correctly.
 * @param arg The argument to be checked.
 * @return 1 if commas are correctly placed, 0 otherwise.
 */
int check_arg_commas(char *arg);

/**
 * Checks if a string starts and ends with double quotes and handles quotations.
 * @param str The string to be checked.
 * @param start Pointer to an integer to store the start index of the quotation.
 * @param end Pointer to an integer to store the end index of the quotation.
 * @return 1 if the string is properly quoted, 0 otherwise.
 */
int check_string_quatation(char *str, int *start, int *end);

/**
 * Sets a specific bit in a short to 1.
 * @param src Pointer to the short where the bit will be set.
 * @param index The index of the bit to be set (0-15).
 */
void turn_bit_on(short *src, int index);

/**
 * Converts a token string to an integer.
 * @param token The token to be converted.
 * @return The integer value of the token, or -1 if the conversion fails.
 */
int get_number(char *token);

/**
 * Prints the binary representation of a short value.
 * @param value The short value to be printed.
 */
void print_bits_view(short value);

/**
 * Removes leading and trailing whitespace from a string.
 * @param str The string from which whitespace will be removed.
 */
void remove_whitespace(char *str);

/**
 * Converts an integer to its octal representation, formatted for the first 5 bits.
 * @param num The short integer to be converted.
 * @return A string representing the octal value, or NULL if the allocation fails.
 */
char *int_to_octal_first_5(short num);


#endif