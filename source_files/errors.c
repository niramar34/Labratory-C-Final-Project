#include "../header_files/errors.h"

int empty_line(char *line){
    char copy[MAX_LINE];
    int i = 0;
    strcpy(copy, line);
    while (copy[i] != '\0') {
        if (!isspace(copy[i])) return 0;
        i++;
    }
    return 1;
}

void print_err(char *error, const char *file, int line) {
    printf("Error in line %d (%s): %s\n", line, file, error);
}

int check_data_num(char *token, char *am_name, int line_count) {
    char *endptr;
    long temp_val;

    /* Convert the token to a long integer */
    temp_val = strtol(token, &endptr, 10);

    /* Check if the token was successfully converted to a number */
    if (*endptr == '\0' || *endptr == '\n' || *endptr == '\r') {
        /* Check if the number is within the valid range for a short integer */
        if (temp_val > SHRT_MAX || temp_val < SHRT_MIN) {
            print_err(ERROR_ARG_OUT_OF_BOUNDS, am_name, line_count);
            return 0;  /* Return 0 to indicate failure */
        }
    } else {
        /* The token is not a valid number */
        print_err(ERROR_ARGUMENT_TYPE, am_name, line_count);
        return 0;  /* Return 0 to indicate failure */
    }

    return 1;  /* Return 1 to indicate success */
}

int check_symbol(char *word, char *line_after_word, char *am_name, int line_count) {
    while (isspace(*word)) word++;
    if (strlen(word) > MAX_SYMBOL_LENGTH) {
        print_err(ERROR_SYMBOL_LENGTH, am_name, line_count);
        return 0;
    }
    if (empty_line(line_after_word)) {
        print_err(ERROR_EMPTY_LINE_AFTER_SYMBOL_DECLERATION, am_name, line_count);
        return 0;
    }

    if (!isalpha(word[0])) {
        print_err(ERROR_SYMBOL_FIRST_CHARACTER, am_name, line_count);
        return 0;
    }

    return 1;
}

int check_register_name(char *name) {
    int i;
    /* Check if the first character is 'r' */
    if (name[0] != 'r') {
        return 0;
    }

    /* Check if the second character is a digit between '0' and '7' */
    if (name[1] < '0' || name[1] > '7') {
        return 0;
    }

    /* Check if the remaining characters are whitespace */
    for (i = 2; name[i] != '\0'; i++) {
        if (!isspace((unsigned char)name[i])) {
            return 0;
        }
    }

    /* If all checks passed, the name is valid */
    return 1;
}

int get_operand_type(char *token, char *am_name, int line_count) {
    char copy[MAX_LINE];
    sscanf(token, "%s", copy);

    if (copy[0] == '#') {
        return check_data_num(copy + 1, am_name, line_count) ? 0 : -1;
    }
    if (copy[0] == '*') {
        return check_register_name(copy + 1) ? 2 : -1;
    }
    if (copy[0] == 'r') {
        return check_register_name(copy) ? 3 : -1;
    }
    return check_symbol(copy, "not_empty", am_name, line_count) ? 1 : -1;
}
