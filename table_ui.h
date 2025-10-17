#ifndef TABLE_UI_H
#define TABLE_UI_H

#include "table.h"
#include "error_codes.h"

Err table_search_ui(Table *table);
Err table_insert_ui(Table *table);
Err table_remove_range_ui(Table *table);
Err table_remove_ui(Table *table);
Err table_init_ui(Table **table, IndexType *msize);
Err table_read_from_bin_ui(Table **table);
Err table_input_to_bin_ui(Table *table);

#endif
