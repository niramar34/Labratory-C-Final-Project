#include "../header_files/second.h"

int second_pass(char *am_name, table symbols, node *symbol_list) {
    char am_name_copy[MAX_LINE];
    FILE *am_file;
    FILE *ob_file, *ent_file, *ext_file;
    int error_count = 0;
    char line[MAX_LINE];
    char word[MAX_LINE];
    char *temp_allocation_holder;
    int offset;
    int total_offset;
    int line_count = 0;
    int i;
    symbol symbol_temp;
    node list_temp = *symbol_list;
    symbol_parameter parameter;

    strcpy(am_name_copy, am_name);
    am_file = fopen((am_name = add_extension(am_name, AM_EXTENSION)), "r");
    ob_file = fopen((temp_allocation_holder = add_extension(am_name_copy, ".ob")), "w");
    free(temp_allocation_holder);


    while (fgets(line, MAX_LINE, am_file)) {
        offset = 0;
        total_offset = 0;
        word[0] = '\0';
        line_count++;

        sscanf(line, "%s%n", word, &offset);
        total_offset += offset;

        if (word[strlen(word) - 1] == ':') {
            sscanf(line + total_offset, "%s%n", word, &offset);
            total_offset += offset;
        }

        if (!strcmp(word, ".entry")) {
            sscanf(line + total_offset, "%s", word);
            if (search(symbols, word) != NULL) {
                symbol_temp = get_value(search(symbols, word));
                if (symbol_temp->type[2] == 1) {
                    print_err(ERROR_ENTRY_IS_EXTERN, am_name, line_count);
                    continue;
                }
                symbol_temp->type[3] = 1;

                ent_file = fopen((temp_allocation_holder = add_extension(am_name_copy, ".ent")), "a");
                free(temp_allocation_holder);


                fprintf(ent_file, "%s %d\n", word, symbol_temp->count);
                fclose(ent_file);
            } else {
                print_err(ERROR_ENTRY_MISS_DECLERATION, am_name, line_count);
            }
        }
    }

    while (list_temp != NULL) {
        parameter = (struct symbol_parameter *)get_value(list_temp);
        if (search(symbols, get_key(list_temp)) == NULL) {
            print_err(ERROR_SYMBOL_ARGUMENT_NOT_FOUND, am_name, parameter->line);
            printf("searched %s\n", get_key(list_temp));
            error_count++;
            return error_count;
        }

        symbol_temp = get_value(search(symbols, get_key(list_temp)));
        code_image[parameter->index] = symbol_temp->count << 3;

        if (symbol_temp->type[2] == 1) {
            turn_bit_on(&code_image[parameter->index - 100], 0);

            ext_file = fopen((temp_allocation_holder = add_extension(am_name_copy, ".ext")), "a");
            free(temp_allocation_holder);

            fprintf(ext_file, "%s %d\n", get_key(list_temp), parameter->index);
            fclose(ext_file);
        } else {
            code_image[parameter->index - 100] = symbol_temp->count << 3;
            turn_bit_on(&code_image[parameter->index - 100], 1);
        }

        list_temp = get_next(list_temp);
    }


    fprintf(ob_file, "  %d %d  \n", IC, DC);
    for (i = 0; i < IC; i++) {
        temp_allocation_holder = int_to_octal_first_5(code_image[i]);
        fprintf(ob_file, "%04d %s\n",i + 100, temp_allocation_holder);
        free(temp_allocation_holder);
    }
    for(i = IC; i < DC + IC; i++) {
        temp_allocation_holder = int_to_octal_first_5(data_image[i - IC]);
        fprintf(ob_file, "%04d %s\n",i + 100, temp_allocation_holder);
        free(temp_allocation_holder);
    }


    free(am_name);
    fclose(am_file);
    fclose(ob_file);
    return error_count;
}
