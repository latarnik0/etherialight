#include <stdio.h>
#include <stdlib.h>
#include "dynamic_array.h"

void darray_init(darray* arr)
{
    arr->capacity = 1;
    arr->size = 0;
    arr->data = (int*)malloc(arr->capacity * sizeof(int));
    if (arr->data == NULL)
    {
        fprintf("Cannot allocate memory!\n");
        exit(EXIT_FAILURE);
    }
}

void darray_free(darray* arr)
{
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

static void darray_resize(darray* arr)
{
    arr->capacity *= 2;
    int* data_new = (int*)realloc(arr->data, arr->capacity * sizeof(int));
    if (data_new == NULL)
    {
        fprintf("Cannot reallocate memory!\n");
        free(arr->data);
        exit(EXIT_FAILURE);
    }
    arr->data = data_new;
}

void darray_insBack(darray* arr, int val)
{
    if (arr->size == arr->capacity)
    {
        darray_resize(arr);
    }
    arr->data[arr->size] = val;
    arr->size++;
}

void darray_insFront(darray* arr, int val)
{
    if (arr->size == arr->capacity)
    {
        darray_resize(arr);
    }
    for (int i = arr->size - 1; i >= 0; i--)
    {
        arr->data[i + 1] = arr->data[i];
    }
    arr->data[0] = val;
    arr->size++;
}

void darray_insAt(darray* arr, int val, int index)
{
    if (index < 0 || index > arr->size)
    {
        fprintf("Index out of bounds!\n");
        exit(EXIT_FAILURE);
    }

    if (arr->size == arr->capacity)
    {
        darray_resize(arr);
    }

    if (index == arr->size)
    {
        darray_insBack(arr, val);
    }
    else if (index == 0)
    {
        darray_insFront(arr, val);
    } 
    else
    {
        for (int i = arr->size - 1; i >= index; i--)
        {
            arr->data[i + 1] = arr->data[i];
        }
        arr->data[index] = val;
        arr->size++;
    }
}

void darray_eraseFront(darray* arr)
{
    if (arr->size == 0) return;
    for (int i = 0; i < arr->size - 1; i++)
    {
        arr->data[i] = arr->data[i + 1];
    }
    arr->size--;
}

void darray_eraseBack(darray* arr)
{
    if (arr->size == 0) return;
    arr->data[arr->size - 1] = 0;
    arr->size--;
}

void darray_eraseAt(darray* arr, int index)
{
    if (index < 0 || index >= arr->size)
    {
        fprintf("Index out of bounds!\n");
        exit(EXIT_FAILURE);
    }
    for (int i = index + 1; i < arr->size; i++)
    {
        arr->data[i - 1] = arr->data[i];
    }
    arr->size--;
}

void darray_replaceAt(darray* arr, int val, int index)
{
    if (index < 0 || index >= arr->size)
    {
        fprintf("Index out of bounds!\n");
        exit(EXIT_FAILURE);
    }
    arr->data[index] = val;
}

int darray_peekAt(const darray* arr, int index)
{
    if (index < 0 || index >= arr->size)
    {
        fprintf("Index out of bounds!\n");
        exit(EXIT_FAILURE);
    }
    return arr->data[index];
}