#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"
#include "error_codes.h"
#include "table.h"
#include <readline/readline.h>

uint32_t crc32(const void *data, int length) {
    uint32_t crc = 0xFFFFFFFF;
    const uint8_t *byte = (const uint8_t *)data;

    static uint32_t table[256] = {0};
    if (table[0] == 0) {
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t crc = i;
            for (int j = 0; j < 8; j++) {
                if (crc & 1) {
                    crc = (crc >> 1) ^ 0xEDB88320;
                } else {
                    crc >>= 1;
                }
            }
            table[i] = crc;
        }
    }
    for (size_t i = 0; i < length; i++) {
        uint8_t byteValue = byte[i];
        crc = (crc >> 8) ^ table[(crc ^ byteValue) & 0xFF];
    }
    return ~crc;
}

int hash(char* data, int msize) {
    return crc32(data, strlen(data)) % msize;
}

void table_print(const Table *table) {
    printf("Хэш-таблица (размер %d):\n",  table->msize);

    for (int i = 0; i < table->msize; i++) {
        KeySpace *current = table->ks[i];
        
        if (!current) {
            printf("[%d]: <пусто>\n", i);
            continue;
        }

        printf("[%d]: ", i);
        while (current != NULL) {
            printf("%s:%u", current->key, *(current->info));
            current = current->next;
            printf(" -> ");
        }
        printf("NULL\n");
    }
}

Table* table_init(IndexType msize) {
    Table *table = (Table *)malloc(sizeof(Table));
    if (!table) {
        return NULL;
    }
    table->ks = (KeySpace **)malloc(sizeof(KeySpace *) * msize);
    if (!table->ks) {
        return NULL;
    }
    for (int i = 0; i < msize; i++) {
        table->ks[i] = NULL;
    }
    table->msize = msize;
    return table;
}

Err table_insert(Table *table, KeyType key, InfoType info) {
    if (!table || !key || !info) {
        return ERR_INPUT_VALUES; 
    }

    int index = hash(key, table->msize);
    KeySpace *new_entry = malloc(sizeof(KeySpace));
    if (!new_entry) {
        return ERR_MEMORY;
    }

    new_entry->key = strdup(key);
    if (!new_entry->key) {
        free(new_entry);
        return ERR_MEMORY;
    }
    InfoType *info_copy = malloc(sizeof(IndexType));
    if (!info_copy) {
        free(new_entry->key);
        free(new_entry);
        return ERR_MEMORY;
    }
    *info_copy = info;
    new_entry->info = info_copy;
    new_entry->next = NULL;

    if (table->ks[index] == NULL) {
        table->ks[index] = new_entry;
    } else {
        KeySpace *current = table->ks[index];
        while (current) {
            if (strcmp(current->key, key) == 0) {
                free(new_entry->key);
                free(new_entry);
                free(info_copy);
                return ERR_KEY_EXISTS;
            }
            if (current->next == NULL) break;
            current = current->next;
        }
        current->next = new_entry;
    }
    return ERR_OK;
}

void table_free(Table *table) {
    for (int i = 0; i < table->msize; i++) {
        KeySpace *current = table->ks[i];
        KeySpace *next;
        while (current) {
            next = current->next;
            free(current->key);
            free(current->info);
            free(current);
            current = next;
        }
    }
    free(table->ks);
    free(table);
}

KeySpace *table_search(const Table *table, KeyType key, int *ind) {
    if (!table || !key) return NULL;
    *ind = hash(key, table->msize);
    if (table->ks[*ind]) {
        KeySpace *current = table->ks[*ind];
        while (current) {
            if (strcmp(current->key, key) == 0) {
                KeySpace *res = malloc(sizeof(KeySpace));
                if (!res) {
                    return NULL;
                }
                res->key = strdup(key);
                if (!res->key) {
                    free(res);
                    return NULL;
                }
                res->info = malloc(sizeof(int));
                if (!res->info) {
                    free(res);
                    free(res->key);
                    return NULL;
                }
                *res->info = *current->info;

                return res;
            }
            current = current->next;
        }
    } 
    return NULL;
}

Err table_remove(Table *table, KeyType key) {
    if (!table) return ERR_MEMORY;

    int ind = hash(key, table->msize);

    KeySpace *current = table->ks[ind];
    KeySpace *prev = NULL;
    while (current) {
        if (strcmp(current->key, key) == 0) {
            if (prev) {
                prev->next = current->next;
            }
            else {
                table->ks[ind] = current->next;
            }
            free(current->key);
            free(current->info);
            free(current);
            return ERR_OK;
        }
        prev = current;
        current = current->next;
    }
    return ERR_KEY_NOT_FOUND;
}

Err table_remove_range(Table* table, KeyType start_key, KeyType end_key) {
    if (!table || !start_key || !end_key) {
        return ERR_MEMORY;
    }

    for (int i = 0; i < table->msize; i++) {
        KeySpace* current = table->ks[i];
        KeySpace* prev = NULL;

        while (current != NULL) {
            if (strcmp(current->key, start_key) >= 0 && 
                strcmp(current->key, end_key) <= 0) {

                KeySpace* to_delete = current;

                if (prev == NULL) {
                    table->ks[i] = current->next;
                } else {
                    prev->next = current->next;
                }

                current = current->next;

                free(to_delete->key);
                free(to_delete->info);
                free(to_delete);
            } else {
                prev = current;
                current = current->next;
            }
        }
    }

    return ERR_OK;
}

Err table_input_to_bin(Table *table, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) return ERR_OPEN_FILE;
    
    if (fwrite(&table->msize, sizeof(int), 1, file) != 1) {
        fclose(file);
        return ERR_INPUT_TO_FILE;
    }
    
    for (int i = 0; i < table->msize; i++) {
        KeySpace *current = table->ks[i];
        
        int next = 0;
        if(!current) {
            if (fwrite(&next, sizeof(int), 1, file) != 1) {
                fclose(file);
                return ERR_INPUT_TO_FILE;
            }
        }
        while (current) {
            int key_len = strlen(current->key);
            if (fwrite(&key_len, sizeof(int), 1, file) != 1 ||
                fwrite(current->key, sizeof(char), key_len, file) != key_len) {
                fclose(file);
                return ERR_INPUT_TO_FILE;
            }
            
            if (fwrite(current->info, sizeof(int), 1, file) != 1) {
                fclose(file);
                return ERR_INPUT_TO_FILE;
            }

            if(current->next != NULL) {
                next = 1;
            }
            else {
                next = 0;
            }
            if (fwrite(&next, sizeof(int), 1, file) != 1) {
                fclose(file);
                return ERR_INPUT_TO_FILE;
            }
            
            current = current->next;
        }
    }
    
    fclose(file);
    return ERR_OK;
}

Table* table_read_from_bin(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Ошибка открытия файла\n");
        return NULL;
    }

    int msize;
    if (fread(&msize, sizeof(int), 1, file) != 1) {
        fclose(file);
        printf("Ошибка чтения размера\n");
        return NULL;
    }

    Table *table = table_init(msize); 
    if (!table) {
        free(table);
        fclose(file);
        printf("Ошибка создания тблицы\n");
        return NULL;
    }

    for (int i = 0; i < msize; i++) { 
        int next = 1;
        KeySpace *prev = NULL;

        while (next != 0) {
            int key_len;
            if (fread(&key_len, sizeof(int), 1, file) != 1) {
                printf("Ошибка чтения длины ключа\n");
                table_free(table);
                fclose(file);
                return NULL;
            }

            if (key_len == 0) {
                table->ks[i] = NULL;
                break;
            }

            KeyType key = (char *)malloc((key_len + 1)* sizeof(char));
            if (!key) {
                printf("Ошибка памяти\n");
                table_free(table);
                fclose(file);
                return NULL;
            }
            if (fread(key, sizeof(char), key_len, file) != key_len) {
                printf("Ошибка чтения длины ключа\n");
                free(key);
                table_free(table);
                fclose(file);
                return NULL;
            }

            key[key_len] = '\0';

            InfoType *info = (int *)malloc(sizeof(InfoType));
            if (!info) {
                printf("Ошибка памяти\n");
                free(key);
                table_free(table);
                fclose(file);
                return NULL;
            }
            if (fread(info, sizeof(InfoType), 1, file) != 1) {
                printf("Чтения информации\n");
                free(key);
                free(info);
                table_free(table);
                fclose(file);
                return NULL;
            }

            if (fread(&next, sizeof(int), 1, file) != 1) {
                printf("Чтения информации\n");
                free(key);
                free(info);
                table_free(table);
                fclose(file);
                return NULL;

            }

            KeySpace *new_node = (KeySpace *)malloc(sizeof(KeySpace));
            if (!new_node) {
                printf("Ошибка памяти\n");
                free(key);
                free(info);
                table_free(table);
                fclose(file);
                return NULL;
            }

            new_node->key = key;
            new_node->info = info;
            new_node->next = NULL;
            
            if (prev == NULL) {
                table->ks[i] = new_node;
                prev = new_node;
            }
            else {
                prev->next = new_node;
                prev = new_node;
            }
        }       
    }

    fclose(file);
    return table;
}
