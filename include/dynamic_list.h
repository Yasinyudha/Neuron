#ifndef DYNAMIC_LIST_H
#define DYNAMIC_LIST_H

#include <stddef.h>

typedef struct DynamicList DynamicList;

struct DynamicList
{
    double *data;
    size_t size;
    size_t capacity;

    // Public "methods"
    void (*push)(DynamicList *self, double value);
    double (*get)(const DynamicList *self, size_t index);
    void (*free)(DynamicList *self);
};

// Public constructor
DynamicList create_list(size_t initial_capacity);
DynamicList create_list_array(const double *values, size_t count);

#define create_list_from_array(...) \
    create_list_array((double[]){__VA_ARGS__}, sizeof((double[]){__VA_ARGS__}) / sizeof(double))

#endif