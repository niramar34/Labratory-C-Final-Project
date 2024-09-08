#include "../header_files/first.h"


int IC = 0;
int DC = 0;
short data_image[MEMORY_SPACE] = {0};
short code_image[MEMORY_SPACE] = {0};
struct instruction opcode_array[] = {
    {"mov", 2, {1, 1, 1, 1}, {0, 1, 1, 1}},
    {"cmp", 2, {1, 1, 1, 1}, {1, 1, 1, 1}},
    {"add", 2, {1, 1, 1, 1}, {0, 1, 1, 1}},
    {"sub", 2, {1, 1, 1, 1}, {0, 1, 1, 1}},
    {"lea", 2, {0, 1, 0, 0}, {0, 1, 1, 1}},
    {"clr", 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"not", 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"inc", 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"dec", 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"jmp", 1, {0, 0, 0, 0}, {0, 1, 1, 0}},
    {"bne", 1, {0, 0, 0, 0}, {0, 1, 1, 0}},
    {"red", 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"prn", 1, {0, 0, 0, 0}, {1, 1, 1, 1}},
    {"jsr", 1, {0, 0, 0, 0}, {0, 1, 1, 0}},
    {"rts", 0, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {"stop", 0, {0, 0, 0, 0}, {0, 0, 0, 0}}
};

int firstPass(char *am_name, table macros, table symbols, node *symbol_list) {
    FILE *am_file = fopen((am_name = add_extension(am_name, AM_EXTENSION)), "r");
    char line[MAX_LINE];
    char word[MAX_LINE];
    char temp_symbol_name[MAX_LINE];
    char *temp_allocation;
    int offset = 0, total_offset;
    int symbol_flag;
    int line_count = 1;
    int error_count = 0;
    symbol temp_symbol = NULL;
    IC = 0;
    DC = 0;


    while(fgets(line, MAX_LINE, am_file)) {
        total_offset = 0;
        offset = 0;
        temp_symbol = NULL;
        temp_symbol_name[0] = '\0';
        word[0] = '\0';


        sscanf(line, "%s%n", word, &offset);
        total_offset += offset;

        symbol_flag = word[strlen(word) - 1] == ':' ? 1 : 0;
        if (symbol_flag) {
            if (!check_symbol(word, line + offset, am_name, line_count)) continue;

            strcpy(temp_symbol_name, (temp_allocation = substring(word, 0, strlen(word)-1)));
            free(temp_allocation);
            temp_symbol = (struct symbol *)my_malloc(sizeof(struct symbol));
            memset(temp_symbol->type, 0, sizeof(temp_symbol->type));

            sscanf(line + offset, "%s%n", word, &offset);
            total_offset += offset;
        }


        if (!strcmp(word, ".data") || !strcmp(word, ".string")) {
            if (symbol_flag) {
                temp_symbol->type[0] = 1; /* Turning on DATA flag */
                temp_symbol->count = DC;

                if (!insert_with_validation(symbols, macros, temp_symbol_name, temp_symbol, am_name, line_count))
                    free(temp_symbol);
            }

            if (!strcmp(word, ".data")) {
                code_data(line + total_offset, am_name, &error_count, line_count);
            } else { /* its a .stirng */
                code_string(line + total_offset, am_name, &error_count, line_count);
            }
        }

        if (!strcmp(word, ".entry")) {
            if (symbol_flag) {
                print_err(ERROR_NOT_ALLOWED_SYMBOL, am_name, line_count);
                error_count++;
                continue;
            }
        }

        if (!strcmp(word, ".extern")) {
            if (symbol_flag) {
                print_err(ERROR_NOT_ALLOWED_SYMBOL, am_name, line_count);
                error_count++;
                continue;
            }
            mark_extern(line + total_offset, am_name, line_count, symbols, macros);
        }

        if (is_opcode(word)) {
            if (symbol_flag) {
                temp_symbol->type[1] = 1; /* Turning on OPCODE flag */
                temp_symbol->count = IC + 100;
                if (!insert_with_validation(symbols, macros, temp_symbol_name, temp_symbol, am_name, line_count))
                    free(temp_symbol);
            }

            code_opcode(word, line + total_offset, am_name, &error_count, line_count, symbol_list);
        }

        line_count++;
    }


    update_data_values(symbols, IC);

    free(am_name);
    fclose(am_file);
    return error_count;
}

void code_data(char *arg, char *am_name, int *error_count, int line_count) {
    char copy[MAX_LINE];
    char *token = NULL;

    strcpy(copy, arg);
    token = strtok(copy, COMMA_DELIM);

    if (!check_arg_commas(arg)) {
        print_err(ERROR_COMMAS, am_name, line_count);
        *error_count += 1;
        return;
    }

    while (token != NULL) {
        /* Call the check_data_num function to process the token */
        if (!check_data_num(token, am_name, line_count)) {
            print_err(ERROR_ARGUMENT_TYPE, am_name, line_count);
            *error_count += 1;
            return;
        }
        data_image[DC] = atoi(token);
        /* Get the next token */
        token = strtok(NULL, COMMA_DELIM);

        /* Increment DC */
        DC++;
    }
}

void code_string(char *arg, char *am_name, int *error_count, int line_count) {
    char copy[MAX_LINE];
    int start, end;
    strcpy(copy, arg);

    if (!check_string_quatation(copy, &start, &end)) {
        print_err(ERROR_STRING_QUATES, am_name, line_count);
        *error_count += 1;
        return;
    }

    for (;start <= end; start++) {
        if (!isprint(copy[start])) {
            print_err(ERROR_STRING_CHAR_NOT_PRINTABLE, am_name, line_count);
            *error_count += 1;
            return;
        }

        if (DC + IC > MEMORY_SPACE) {
            print_err(ERROR_MEMORY_LEAK, am_name, line_count);
            *error_count += 1;
            return;
        }

        data_image[DC] = (short)copy[start];
        DC++;
    }

    data_image[DC] = (short)'\0';
    DC++;
}

void mark_extern(char *arg, char *am_name, int line_count, table symbols, table macros) {
    symbol extern_symbol = (struct symbol *)my_malloc(sizeof(struct symbol));
    char name[MAX_LINE];
    sscanf(arg, "%s", name);

    memset(extern_symbol->type, 0, sizeof(extern_symbol->type));
    extern_symbol->type[2] = 1;
    extern_symbol->count = 0;

    if (!insert_with_validation(symbols, macros, name, extern_symbol, am_name, line_count)) {
        free(extern_symbol);
    }

}

void code_opcode(char *opcode, char *arg, char *am_name, int *error_count, int line_count, node *symbol_list) {
    int opcode_number = linear_search(opcode_array, OPCODE_SIZE, opcode);
    short opcode_word = (short)opcode_number << OPCODE_PLACE_SHIFT;
    char copy[MAX_LINE];
    char *token;
    int arg_num = opcode_array[opcode_number].arg_count;
    int arg_counter = 0;
    int operand_type;
    int register_flag = 0;
    symbol_parameter parameter;


    strcpy(copy, arg);
    if (!check_arg_commas(copy)) {
        print_err(ERROR_COMMAS, am_name, line_count);
        *error_count += 1;
        return;
    }

    token = strtok(copy, COMMA_DELIM);

    while (token != NULL && !empty_line(token)) {
        sscanf(token, "%s", token);
        arg_counter++;
        if (arg_counter > arg_num) {
            print_err(ERROR_ARG_OUT_OF_BOUNDS, am_name, line_count);
            *error_count += 1;
            return;
        }

        operand_type = get_operand_type(token, am_name, line_count);
        if (operand_type == -1) {
            print_err(ERROR_ARGUMENT_TYPE, am_name, line_count);
            *error_count += 1;
            return;
        }

        if (arg_num == 2) { /* 2 argument opcode */
            if (arg_counter == 1) { /* current token refered as the source argument */
                if (opcode_array[opcode_number].legal_src[operand_type] == 0) {
                    print_err(ERROR_ARGUMENT_TYPE, am_name, line_count);
                    *error_count += 1;
                    return;
                }

                turn_bit_on(&opcode_word, operand_type + SOURCE_PLACE_SHIFT);

                if (operand_type == 0) { /* code NUMBER into code_image */
                    code_image[IC + arg_counter] = get_number(token) << DEST_PLACE_SHIFT;
                    turn_bit_on(&code_image[IC + arg_counter], A_INDEX);
                } else if (operand_type == 2 || operand_type == 3) { /* code REGISTER into code_image */
                    code_image[IC + arg_counter] = get_number(token) << SOURCE_REGISTER_PLACE;
                    turn_bit_on(&code_image[IC + arg_counter], A_INDEX);
                    register_flag++;
                } else {
                    code_image[IC + arg_counter] = 0;
                    parameter = my_malloc(sizeof(struct symbol_parameter));
                    parameter->index = IC + arg_counter + 100;
                    parameter->line = line_count;
                    insert_node(token, parameter, symbol_list);
                }

            } else { /* current token refered as the dest argument */
                if (opcode_array[opcode_number].legal_dst[operand_type] == 0) {
                    print_err(ERROR_ARGUMENT_TYPE, am_name, line_count);
                    *error_count += 1;
                    return;
                }

                turn_bit_on(&opcode_word, operand_type + DEST_PLACE_SHIFT);

                if (operand_type == 0) { /* code NUMBER into code_image */
                    code_image[IC + arg_counter] = get_number(token);
                } else if (operand_type == 2 || operand_type == 3) { /* code REGISTER into code_image */
                    if (register_flag) {
                        code_image[IC + arg_counter - 1] |= get_number(token) << DEST_REGISTER_PLACE;
                        register_flag++;
                    }
                    else {
                        code_image[IC + arg_counter] = get_number(token) << DEST_PLACE_SHIFT;
                        turn_bit_on(&code_image[IC + arg_counter], A_INDEX);
                    }
                } else {
                    code_image[IC + arg_counter] = 0;
                    parameter = my_malloc(sizeof(struct symbol_parameter));
                    parameter->index = IC + arg_counter + 100;
                    parameter->line = line_count;
                    insert_node(token, parameter, symbol_list);
                }
            }

        }

        else { /* opcodes with arg_count = 1 */
            if (opcode_array[opcode_number].legal_dst[operand_type] == 0) {
                print_err(ERROR_ARGUMENT_TYPE, am_name, line_count);
                *error_count += 1;
                return;
            }

            turn_bit_on(&opcode_word, operand_type + DEST_PLACE_SHIFT);

            if (operand_type == 0) { /* code NUMBER into code_image */
                code_image[IC + arg_counter] = get_number(token) << DEST_PLACE_SHIFT;
                turn_bit_on(&code_image[IC + arg_counter], A_INDEX);
            } else if (operand_type == 2 || operand_type == 3) { /* code REGISTER into code_image */
                code_image[IC + arg_counter] = get_number(token) << DEST_REGISTER_PLACE;
                turn_bit_on(&code_image[IC + arg_counter], A_INDEX);
            } else {
                code_image[IC + arg_counter] = 0;
                parameter = my_malloc(sizeof(struct symbol_parameter));
                parameter->index = IC + arg_counter + 100;
                parameter->line = line_count;
                insert_node(token, parameter, symbol_list);
            }
        }

        token = strtok(NULL, COMMA_DELIM);
    }

    turn_bit_on(&opcode_word, 2);
    code_image[IC] = opcode_word;
    IC = register_flag == 2 ? IC + arg_num - 1 : IC + arg_num;
    IC++;
}


