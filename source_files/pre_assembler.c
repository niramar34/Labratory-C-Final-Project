#include "../header_files/pre_assembler.h"

int pre_assembler(char *as_name, table macros) {
    int error_count = 0, line_counter = 0, macro_flag = 0, offset = 0;
    char *macro_body = NULL;
    char *as_with_ending = add_extension(as_name, AS_EXTENSION);
    char *am_with_ending = add_extension(as_name, AM_EXTENSION);
    char line[MAX_LINE_LENGTH], word[MAX_LINE_LENGTH], temp_macro_name[MAX_LINE_LENGTH];
    FILE *as_file = fopen(as_with_ending, "r");
    FILE *am_file = fopen(am_with_ending, "w");

    if (as_file == NULL) {
        print_err(ERROR_AS_FILE_OPENING, as_with_ending, 0);
        free(as_with_ending);
        free(am_with_ending);
        return 1;
    }

    if (am_file == NULL) {
        print_err(ERROR_AM_FILE_OPENING, am_with_ending, 0);
        fclose(as_file);
        free(as_with_ending);
        free(am_with_ending);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, as_file)) {
        line_counter++;

        if (check_line_length(line)) {
            error_count++;
            print_err(ERROR_LINE_LENGTH, as_name, line_counter);
            continue;
        }

        remove_whitespace(line);
        sscanf(line, "%s%n", word, &offset);

        if (!strcmp(word, "endmacr")) {
            if (!macro_flag || error_count) {
                print_err(ERROR_ENDMACR_WITHOUT_MACR, as_with_ending, line_counter);
                continue;
            }

            insert(macros, create_node(temp_macro_name, strdup(macro_body)));
            macro_flag = 0;
            free(macro_body);
            macro_body = NULL;
            temp_macro_name[0] = '\0';

        }

        else if (macro_flag) {
            build_macro_body(&macro_body, line);
        }

        else if (!strcmp(word, "macr")) {
            macro_flag = 1;
            if (!check_macro_line(line + offset, macros)) {
                print_err(ERROR_MACRO_NAME, as_name, line_counter);
                error_count++;
                continue;
            }
            sscanf(line + offset, "%s", temp_macro_name);
        }

        else if (search(macros, word) != NULL) {
            fprintf(am_file, "%s", (char*)get_value(search(macros, word)));
        }

        else if (word[0] != ';') fprintf(am_file, "%s", line);
    }

    fclose(as_file);
    fclose(am_file);
    free(as_with_ending);
    if (error_count > 0) remove(am_with_ending);
    free(am_with_ending);
    return error_count;
}

void build_macro_body(char **curr_body, char *line) {
    size_t curr_len = (*curr_body == NULL) ? 0 : strlen(*curr_body);
    size_t additional_len = strlen(line);

    char *new_body = realloc(*curr_body, curr_len + additional_len + 1);
    if (new_body == NULL) {
        perror("Failed to reallocate memory");
        free(*curr_body);
        exit(EXIT_FAILURE);
    }

    *curr_body = new_body;
    if (curr_len == 0) strcpy(*curr_body, line);
    else strcat(*curr_body, line);
}

int check_macro_line(char *rest, table macros) {
    char macro_name[MAX_LINE_LENGTH];
    int offset = 0;
    sscanf(rest, "%s%n", macro_name, &offset);

    if (!is_empty_line(rest + offset)) {
        return 0;
    }

    if (search(macros, macro_name) != NULL || is_saved_word(macro_name)) {
        return 0;  /*already macro with the same name || macro name is one of the 16 opcodes*/
    }

    return 1;
}

int check_line_length(char *line) {
    size_t len = strlen(line);
    return (len > 80 && line[80] != '\n') ? 1 : 0;
}


