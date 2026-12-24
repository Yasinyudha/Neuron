#include "layer.h"
#include "sequential.h"
#include "activations.h"

#include <stdio.h>
#include <stdlib.h>

Layer dense(size_t rows, size_t cols, const char *activation)
{
    Layer layer;
    layer.rows = rows;
    layer.cols = cols;

    Matrix weights = create_matrix(rows, cols);
    Matrix biases = create_matrix(1, cols);

    for (size_t i = 0; i < weights.list.size; i++)
    {
        weights.list.data[i] = 0.1;
    }

    for (size_t i = 0; i < biases.list.size; i++)
    {
        biases.list.data[i] = 0.0;
    }

    layer.weights = weights;
    layer.biases = biases;

    snprintf(layer.activation, sizeof(layer.activation), "%s", activation);

    return layer;
}