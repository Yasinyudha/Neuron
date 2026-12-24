#ifndef LAYER_H
#define LAYER_H

#include "math_processing.h"
#include <stdlib.h>

typedef struct Layer Layer;

struct Layer
{
    size_t rows;
    size_t cols;

    Matrix weights;
    Matrix biases;

    Matrix z;
    Matrix a;

    Matrix z_test;
    Matrix a_test;

    Matrix delta;
    Matrix grad_w;
    Matrix grad_b;

    char activation[16];
};

Layer dense(size_t rows, size_t cols, const char *activation);

#endif