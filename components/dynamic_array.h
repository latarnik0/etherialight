#ifndef DARRAY_H
#define DARRAY_H

typedef struct
{
    int* data;
    int size;
    int capacity;
} darray;

void darray_init(darray* arr);
void darray_free(darray* arr);
static void darray_resize(darray* arr);
void darray_insBack(darray* arr, int val);
void darray_insFront(darray* arr, int val);
void darray_insAt(darray* arr, int val, int index);
void darray_eraseFront(darray* arr);
void darray_eraseBack(darray* arr);
void darray_eraseAt(darray* arr, int index);
void darray_replaceAt(darray* arr, int val, int index);
int darray_peekAt(const darray* arr, int index);

#endif