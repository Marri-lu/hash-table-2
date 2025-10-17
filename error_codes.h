#ifndef ERROR_CODES_H
#define ERROR_CODES_H

typedef enum {
    ERR_OK = 0,
    ERR_TABLE_FULL = 1,
    ERR_KEY_EXISTS = 2,
    ERR_KEY_NOT_FOUND = 3,
    ERR_MEMORY = 4,
    ERR_EOF = 5,
    ERR_RANGE = 6,
    ERR_TABLE_INIT = 7,
    ERR_READ = 8,
    ERR_INPUT_VALUES = 10,
    ERR_INPUT_TO_FILE = 11,
    ERR_OPEN_FILE = 12,
    ERR_SEARCH = 13,
    ERR_FILE = 14,
} Err;

#endif

