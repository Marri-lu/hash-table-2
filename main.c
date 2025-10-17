#include <stdio.h>
#include <stdlib.h>
#include "table_ui.h"
#include "error_codes.h"
#include "input.h"
#include <readline/readline.h>

void print_menu() {
    printf("\nMenu:\n");
    printf("1. Insert element\n");
    printf("2. Remove element by key\n");
    printf("3. Remove elements in key range\n");
    printf("4. Search element by key\n");
    printf("5. Print table\n");
    printf("6. Free current table and create new\n");
    printf("7. Export to bin file\n");
    printf("8. Import from bin file\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

int main() {
    IndexType msize;
    Table *table = NULL;
    int choice = 1;

    Err err = table_init_ui(&table, &msize);
    if (err) {
        return err;
    }

    while(err != ERR_EOF && choice != 0) {
        print_menu();
        err = input_int(&choice);
        if (err) {
            table_free(table);
            return ERR_EOF;
        }

        switch (choice) {
            case 1:
                err = table_insert_ui(table);
                break;
            case 2:
                err = table_remove_ui(table);
                break;
            case 3:
                err = table_remove_range_ui(table);
                break;
            case 4:
                err = table_search_ui(table);
                break;
            case 5:
                table_print(table);
                break;
            case 6: {
                Table *old_table = table;
                err = table_init_ui(&table, &msize);
                if (err == ERR_OK) {
                    table_free(old_table);
                } else {
                    table = old_table;
                    printf("Failed to create new table (keeping old one)\n");
                }
                break;
            }
            case 7: 
                err = table_input_to_bin_ui(table);
                break;
            case 8:
                err = table_read_from_bin_ui(&table);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
        if (err == ERR_EOF) {
            table_free(table);
            return ERR_EOF;
        }
    }
}
