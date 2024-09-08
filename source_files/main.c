#include "../header_files/main.h"


int main(int argc, char *argv[]) {
    while (--argc > 0) {
        table macros = {0}, symbols = {0};
        node symbol_list = NULL;

        printf("pre-processing file %s\n", argv[argc]);
        if (pre_assembler(argv[argc], macros)) {
            printf("Errors occured while pre_processing the file, moving to next file\n");
            free_table(macros);
            continue;
        }

        printf("first passing file %s\n", argv[argc]);
        if (firstPass(argv[argc], macros, symbols, &symbol_list)) {
            printf("Errors occured while first passing the file, moving to next file\n");
            free_table(macros);
            free_table(symbols);
            free_list(symbol_list);
            continue;
        }

        printf("second passing file %s\n", argv[argc]);
        if (second_pass(argv[argc], symbols, &symbol_list)) {
            printf("Errors occured while second passing the file, moving to next file\n");
            free_table(macros);
            free_table(symbols);
            free_list(symbol_list);
            continue;
        }

        free_table(macros);
        free_table(symbols);
        free_list(symbol_list);
    }
    printf("assembler program done.\n");
    return 0;
}
