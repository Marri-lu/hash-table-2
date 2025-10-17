#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "error_codes.h"

typedef int IndexType;
typedef unsigned int InfoType;
typedef char* KeyType;
typedef struct KeySpace KeySpace;

struct KeySpace{
    KeyType key;
    InfoType *info;
    KeySpace *next;
};

typedef struct {
    KeySpace **ks;
    IndexType msize;
} Table;

Table* table_init(IndexType msize);

void table_free(Table* table);
Err table_insert(Table* table, KeyType key, InfoType info);
Err table_remove(Table* table, KeyType key);
Err table_remove_range(Table* table, KeyType start_key, KeyType end_key);
KeySpace *table_search(const Table* table, KeyType key, int* index);
void table_print(const Table* table);
Err table_input_to_bin(Table *table, const char *filename);
Table* table_read_from_bin(const char *filename);

#endif
