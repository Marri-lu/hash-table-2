#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error_codes.h"
#include "table.h"
#include <readline/readline.h>
#include "input.h"

Err table_remove_range_ui(Table *table) {
    printf("Введите диапазон ключей (ключ 1 должен быть меньше или равен ключю 2): \n");
    KeyType key1 = readline("Key1: ");
    if (!key1) {
        return ERR_EOF;
    }
    KeyType key2 = readline("Key2: ");
    if (!key2) {
        free(key1);
        return ERR_EOF;
    }
    Err err = table_remove_range(table, key1, key2);
    if (err == ERR_RANGE) {
        printf("Вы неверно задали диапазон\n");
        free(key1);
        free(key2);
        return err;
    }
    else if (err == ERR_MEMORY) {
        printf("Memory error\n");        
        free(key1);
        free(key2);
        return err;
    }
    else {
        printf("Удалили элементы из диапазона \n");
        table_print(table);
        free(key1);
        free(key2);
        return ERR_OK;
    }
}

Err table_remove_ui(Table *table) {
    printf("Введите ключ который нужно удалить: \n");
    KeyType key = readline("Key: ");
    if (!key) {
        return ERR_EOF;
    }
    Err err = table_remove(table, key);
    if (err == ERR_KEY_NOT_FOUND) {
        printf("Key not existd\n");
        free(key);
        return err;
    }
    else if (err == ERR_MEMORY) {
        printf("Memory error\n");        
        free(key);
        return err;
    }
    else {
        printf("Удалили элемент \n");
        table_print(table);
        free(key);
        return ERR_OK;
    }
}

Err table_search_ui(Table *table) {
    KeyType key = readline("Введите ключ по которому будем искать: ");
    if (!key) {
        free(key);
        return ERR_EOF;
    }
    
    int ind = 0;
    KeySpace *element = table_search(table, key, &ind);

    if (!element) {
        printf("Ошибка поиска\n");
        free(key);
        return ERR_SEARCH;
    }
    printf("Key: %s\n", element->key);
    printf("Info: %u\n", *(element->info));
    printf("\n");

    free(element->key);
    free(element->info);
    free(element);
    free(key);
    return ERR_OK;
}

Err table_insert_ui(Table *table) {
    KeyType key = readline("Введите ключ который надо вставить: ");
    if (!key) {
        free(key);
        return ERR_EOF;
    }
    int info = 0;
    printf("Input info: ");
    Err err = input_int(&info);

    if (err) {
        free(key);
        return err;
    }
    err = table_insert(table, key, info);

    if (err == ERR_TABLE_FULL) {
        printf("Table is full\n");
        free(key);
        return err;
    }
    else if (err == ERR_KEY_EXISTS) {
        printf("Key already exists\n");
        free(key);
        return err;
    }
    else if (err == ERR_MEMORY) {
        printf("Memory error\n");
        free(key);
        return err;
    }
    else  {
        printf("Вставили элемент \n");
        table_print(table);
        free(key);
        return ERR_OK;
    }
}

Err table_init_ui(Table **table, IndexType *msize) {
    printf("Enter table size: ");
    Err err = input_size(msize);

    if (err) {
        return ERR_EOF;
    }
    *table = table_init(*msize);
    if (!*table) {
        printf("Error: Cannot initialize table\n");
        return ERR_TABLE_INIT;
    }
    printf("Table is initialised\n");
    return ERR_OK;
}

Err table_input_to_bin_ui(Table *table) {
    char *filename1 = readline("Input file name: ");
    if (!filename1) {
        printf("Ошибка чтения имя фалйа\n");
        return ERR_MEMORY;
    }
    Err err = table_input_to_bin(table, filename1);

    if (err) {
        printf("Ошибка записи в бин файл\n");
    }
    else {
        printf("Данные загружены в бин файл\n");
    }

    free(filename1);
    return err;
}

Err table_read_from_bin_ui(Table **table) {  
    char *filename = readline("Input file name: ");
    if (!filename) {
        printf("Ошибка чтения имени файла\n");
        return ERR_READ;
    }

    Table *table_new = table_read_from_bin(filename);
    free(filename);  

    if (!table_new) {
        printf("Ошибка считывания из бин файла\n");
        return ERR_FILE;
    }

    table_free(*table);  
    *table = table_new;  
    printf("Table is loaded\n");
    return ERR_OK;
}
