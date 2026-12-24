#ifndef ACTIVATIONS_H
#define ACTIVATIONS_H

#include "dynamic_list.h"
#include "math_processing.h"

typedef struct
{
    struct
    {
        DynamicList (*raw_logit)(DynamicList *x, DynamicList *w, DynamicList *b);
    } forward;

    struct
    {
        Matrix (*relu)(Matrix *matrix);
        Matrix (*relu_grad)(Matrix *matrix);

        Matrix (*sigmoid)(Matrix *matrix);
        Matrix (*sigmoid_grad)(Matrix *matrix);

        Matrix (*tanh)(Matrix *matrix);
        Matrix (*tanh_grad)(Matrix *matrix);

        double (*linear)(double raw_logit);
    } activations;

    struct
    {
        double (*mse)(Matrix *matrix_first, Matrix *matrix_second);
        DynamicList (*mse_grad)(DynamicList *y_pred, DynamicList *y_true);
    } loss;

} NeuralNetStatic;

extern const NeuralNetStatic NeuralNet;

#endif