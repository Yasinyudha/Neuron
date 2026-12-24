#include "dynamic_list.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void list_push_impl(DynamicList *self, double value)
{
    if (self->size == self->capacity)
    {
        size_t new_capacity = (self->capacity == 0) ? 4 : self->capacity * 2;
        double *new_data = realloc(self->data, new_capacity * sizeof(double));

        if (new_data == NULL)
        {
            printf("Memory allocation failed!\n");
            return;
        }

        self->data = new_data;
        self->capacity = new_capacity;
    }

    self->data[self->size++] = value;
}

double list_get_impl(const DynamicList *self, size_t index)
{
    if (index >= self->size)
    {
        fprintf(stderr, "Index out of bounds\n");
        return 0.0;
    }
    return self->data[index];
}

void list_free_impl(DynamicList *self)
{
    free(self->data);

    self->data = NULL;
    self->size = 0;
    self->capacity = 0;
}

DynamicList create_list(size_t initial_capacity)
{
    DynamicList list;
    list.data = malloc(initial_capacity * sizeof(double));
    list.size = 0;
    list.capacity = (list.data != NULL) ? initial_capacity : 0;

    list.push = list_push_impl;
    list.get = list_get_impl;
    list.free = list_free_impl;

    return list;
}

DynamicList create_list_array(const double *values, size_t count)
{
    size_t initial_capacity = (count > 0) ? count : 4;
    DynamicList list = create_list(initial_capacity);

    if (list.data != NULL && count > 0)
    {
        memcpy(list.data, values, count * sizeof(double));
        list.size = count;
    }

    return list;
}