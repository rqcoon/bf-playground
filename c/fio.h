#pragma once

#define READ_CAPACITY 64

typedef enum {
    WRITEOK,
    OHGODOHFUCK
} FileIOStatus;

char *fio_rstream(FILE* fptr, size_t *len);