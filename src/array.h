#pragma once

#include <stdlib.h>
#include <assert.h>
#include <stddef.h>



typedef long double max_align;
typedef struct {
    int size;
    int length;
    max_align storage[];
} ArrayHeader;


#define get_header(arr) ( (ArrayHeader*)((unsigned char*)arr - offsetof(ArrayHeader, storage)) )


void *array_grow(void* arr, int type_size) {
    ArrayHeader *header = get_header(arr);

    if (header->length == header->size) {
        header = (ArrayHeader*)realloc(header, sizeof(ArrayHeader) + (type_size * header->size) * 2);
        header->size *= 2;
    }

    return header->storage;
}


#define array_push(arr, element)                        \
do {                                                    \
    (arr) = array_grow((arr), sizeof(*(arr)));          \
    ArrayHeader *head = get_header((arr));              \
    (arr)[head->length] = element;                      \
    head->length++;                                     \
} while(0);                                             \



void *array_create(int type_size, int size) {
    ArrayHeader *header = (ArrayHeader*)malloc(sizeof(ArrayHeader) + type_size * size);

    header->length = 0; header->size = size;

    return header->storage;
}


void array_free(void *arr) {
    ArrayHeader *h = get_header(arr);
    free(h);
}