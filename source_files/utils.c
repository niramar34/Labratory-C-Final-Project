#include "../header_files/utils.h"

extern struct instruction opcode_array[];

void *my_malloc(size_t size) {
    void *memory = malloc(size);
    if (memory == NULL) {
        printf("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    return memory;
}

char *add_extension(char *original, char *extension) {
    char *result = my_malloc(strlen(original) + strlen(extension) + 1);

    strcpy(result, original);
    strcat(result, extension);

    return result;
}

/* Function to duplicate a string */
char *strdup(const char *s) {
    char *copy;

    /* Allocate memory for the duplicate string, including the null terminator */
    copy = (char *)my_malloc(strlen(s) + 1);

    /* Copy the original string to the new memory location */
    strcpy(copy, s);

    return copy;
}

int is_empty_line(char *line) {
    if (line == NULL) {
        return 1;
    }

    while (*line != '\0' && isspace((unsigned char)*line)) {
        line++;
    }

    return (*line == '\0');
}

int is_saved_word(char *word) {
    return !strcmp(word, ".entry") || !strcmp(word, ".extern") || !strcmp(word, ".data") || !strcmp(word, ".string");
}

char *substring(const char* source, int start, int end) {
    int length;
    char *substr;

    /* Check for valid indices */
    if (start < 0 || end > strlen(source) || start > end) {
        printf("Invalid start or end indices of substring.\n");
        return NULL;
    }

    /* Calculate the length of the substring */
    length = end - start;

    /* Allocate memory for the substring */
    substr = (char*)my_malloc((length + 1) * sizeof(char));


    /* Copy the substring */
    strncpy(substr, source + start, length);

    /* Add the null terminator */
    substr[length] = '\0';

    return substr;
}


int alpha_and_numeric_only_string(char *word) {
    while (*word) {
        if (!isalpha(*word) && !isdigit(*word) && !isspace(*word)) {
            return 0;
        }
        word++;
    }
    return 1;
}

void int_to_binary(int value, short *binary) {
    int i;
    *binary = 0;
    for (i = 0; i < sizeof(short) * 8; i++) {
        if (value & (1 << i)) {
            *binary |= (1 << i);
        }
    }
}

int linear_search(struct instruction arr[], int size, const char *target) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].name, target) == 0) {
            return i;
        }
    }
    return -1;
}

int is_all_zeros(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i] != 0) {
            return 0;
        }
    }
    return 1;
}

int check_arg_commas(char *arg) {
    int expect_comma = 0;
    while (*arg != '\0') {
        if (isspace(*arg)) {
            arg++;
        } else if (*arg == ',') {
            if (is_empty_line((char *)arg+1) | !expect_comma) return 0;
            expect_comma = 0;
            arg++;
        } else {
            if (expect_comma) return 0;
            while (*arg != ',' && !isspace(*arg) && *arg != '\0') {
                arg++;
            }
            expect_comma = 1;
        }
    }
    return 1;
}


int check_string_quatation(char *str, int *start, int *end) {
    int i;
    int length = 0;

    /* Check for NULL string */
    if (str == NULL) {
        return 0;
    }

    /* Get string length */
    while (str[length] != '\0') {
        length++;
    }

    /* Find the first non-whitespace character */
    for (i = 0; i < length && isspace((unsigned char)str[i]); i++) {
        /* skip leading whitespace */
    }
    *start = i + 1; /* Set start index */

    /* Check if the first non-whitespace character is a double quote */
    if (str[i] != '"') {
        return 0;
    }

    /* Find the last non-whitespace character */
    for (i = length - 1; i >= 0 && isspace((unsigned char)str[i]); i--) {
        /* skip trailing whitespace */
    }
    *end = i - 1; /* Set end index */

    /* Check if the last non-whitespace character is a double quote */
    if (str[i] != '"') {
        return 0;
    }

    /* The string is valid */
    return 1;
}


int is_opcode(char *word) {
    return linear_search(opcode_array, OPCODE_SIZE, word) != -1 ? 1 : 0;
}

void turn_bit_on(short *src, int index) {
    /* Validate the index to ensure it's within the range of a 16-bit short */
    if (index < 0 || index >= 16) {
        /* Index is out of range ------- NOTE: should not get here, linear_saerch should handle this */
        printf("Error: Index %d is out of range for a short (0-15).\n", index);
        return;
    }

    /* Use bitwise OR to turn on the bit at the specified index */
    *src |= (1 << index);
}

int get_number(char *token) {
    char *copy = token;

    while (*copy != '#' && *copy != 'r') copy++;
    return atoi(copy+1);
}

void print_bits_view(short value) {
    char binary_str[15 + 1];
    int i;

    binary_str[15] = '\0';

    for (i = 15 - 1; i >= 0; i--) {
        binary_str[i] = (value & 1) ? '1' : '0';
        value >>= 1;
    }

    printf("%s\n", binary_str);
}

void remove_whitespace(char *str) {
    char *non_space_char = str;

    while (*non_space_char != '\0' && isspace((unsigned char)*non_space_char)) {
        non_space_char++;
    }

    if (non_space_char != str) {
        memmove(str, non_space_char, strlen(non_space_char) + 1);
    }
}

char *int_to_octal_first_5(short num) {
    /* Define the buffer size to accommodate 5 octal digits and a null terminator */
    int buffer_size = 6;
    int i;
    char *buffer = (char*)my_malloc(buffer_size * sizeof(char));
    unsigned short unum = (unsigned short)num;

    /* Null-terminate the string */
    buffer[buffer_size - 1] = '\0';

    /* Convert the number to octal and store it in the buffer */
    i = buffer_size - 2;

    /* Fill the buffer with octal digits and ensure leading zeros */
    for (; i >= 0; i--) {
        buffer[i] = "01234567"[unum % 8];
        unum /= 8;
    }

    return buffer;
}
