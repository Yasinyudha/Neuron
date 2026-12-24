#include "activations.h"
#include "dynamic_list.h"
#include "math_processing.h"
#include "layer.h"

#include <math.h>
#include <stdio.h>

Matrix relu_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->list.size; i++)
    {
        double value = matrix->list.get(&matrix->list, i);
        result.list.data[i] = (value > 0.0) ? value : 0.0;
    }

    return result;
}

Matrix relu_grad_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->list.size; i++)
    {
        result.list.data[i] = (matrix->list.data[i] > 0.0) ? 1.0 : 0.0;
    }

    return result;
}

Matrix sigmoid_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->list.size; i++)
    {
        double value = matrix->list.get(&matrix->list, i);
        double sigma = 1.0 / (1.0 + exp(-value));

        result.list.data[i] = sigma;
    }

    return result;
}

Matrix sigmoid_grad_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->list.size; i++)
    {
        double value = matrix->list.get(&matrix->list, i);

        double first = 1 + (1 + exp(-value));
        double second = exp(-value) / (1 + exp(-value));
        double grad_val = first * second;

        result.list.data[i] = grad_val;
    }

    return result;
}

Matrix tanh_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->list.size; i++)
    {
        double value = matrix->list.get(&matrix->list, i);
        double hasil = sinh(value) / cosh(value);

        result.list.data[i] = hasil;
    }

    return result;
}

Matrix tanh_grad_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->list.size; i++)
    {
        double value = matrix->list.get(&matrix->list, i);
        double hasil = sinh(value) / cosh(value);
        double hasil_last = 1 - pow(hasil, 2.0);

        result.list.data[i] = hasil_last;
    }

    return result;
}

double linear_impl(double raw_logit)
{
    return raw_logit;
}

double mse_impl(Matrix *matrix_pred, Matrix *matrix_true)
{
    if (matrix_pred->rows != matrix_true->rows ||
        matrix_pred->cols != matrix_true->cols)
    {
        fprintf(stderr, "Error: Mismatched matrix dimensions\n");
        return 0.0;
    }

    double result = 0.0;

    for (size_t i = 0; i < matrix_pred->list.size; i++)
    {
        double error = matrix_pred->list.get(&matrix_pred->list, i) -
                       matrix_true->list.get(&matrix_true->list, i);

        result += error * error;
    }

    result /= (2.0 * (double)matrix_pred->list.size);

    return result;
}

DynamicList mse_grad_impl(DynamicList *y_pred, DynamicList *y_true)
{
    if (y_pred->size != y_true->size)
    {
        fprintf(stderr, "Error: Mismatched y_pred and y_true\n");
        return create_list(0);
    }

    DynamicList result = create_list(y_pred->size);

    if (y_pred->size == 0)
    {
        return result;
    }

    for (size_t i = 0; i < y_pred->size; i++)
    {
        double predicted = y_pred->get(y_pred, i);
        double actual = y_true->get(y_true, i);

        double value = (predicted - actual) / (double)y_pred->size;

        result.push(&result, value);
    }

    return result;
}

DynamicList raw_logit_impl(DynamicList *x, DynamicList *w, DynamicList *b)
{
    if (x->size != w->size || x->size != b->size)
    {
        fprintf(stderr, "Error: Mismatched x, w, and b dimensions\n");
        return create_list(0);
    }

    DynamicList result = create_list(x->size);

    for (size_t i = 0; i < x->size; i++)
    {
        double value = x->get(x, i) * w->get(w, i) + b->get(b, i);
        result.push(&result, value);
    }

    return result;
}

const NeuralNetStatic NeuralNet =
    {
        .forward =
            {
                .raw_logit = raw_logit_impl,
            },

        .activations =
            {
                .relu = relu_impl,
                .relu_grad = relu_grad_impl,
                .sigmoid = sigmoid_impl,
                .sigmoid_grad = sigmoid_grad_impl,
                .tanh = tanh_impl,
                .tanh_grad = tanh_grad_impl,
                .linear = linear_impl,
            },

        .loss =
            {
                .mse = mse_impl,
                .mse_grad = mse_grad_impl,
            },
};