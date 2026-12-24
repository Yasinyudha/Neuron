#ifndef SEQUENTIAL_H
#define SEQUENTIAL_H

#include "math_processing.h"
#include "layer.h"

typedef struct Sequential Sequential;

struct Sequential
{
    Layer *layers;

    Matrix x;
    Matrix y;

    size_t count;
    size_t capacity;

    void (*add)(Sequential *self, Layer layer);
    void (*forward)(Sequential *self);
    void (*backward)(Sequential *self);
    void (*train)(Sequential *model, size_t epochs, double learning_rate);
    Matrix (*predict)(Sequential *self, Matrix *x);
};

Sequential create(Matrix x, Matrix y);

#endif