#include "activations.h"
#include "math_processing.h"
#include <stdio.h>
#include <stdlib.h>

double get_impl(Matrix *matrix, size_t row, size_t col)
{
    if (row >= matrix->rows || col >= matrix->cols)
    {
        fprintf(stderr, "Matrix index out of bounds\n");
        return 0.0;
    }

    return matrix->list.data[row * matrix->cols + col];
}

void set_impl(Matrix *matrix, size_t row, size_t col, double val)
{
    if (row >= matrix->rows || col >= matrix->cols)
    {
        fprintf(stderr, "Matrix index out of bounds\n");
        return;
    }

    matrix->list.data[row * matrix->cols + col] = val;
}

void free_impl(Matrix *matrix)
{
    matrix->list.free(&matrix->list);
    matrix->rows = 0;
    matrix->cols = 0;
}

Matrix dot_impl(Matrix *first_matrix, Matrix *second_matrix)
{
    if (first_matrix->cols != second_matrix->rows)
    {
        fprintf(stderr,
                "Error: Cannot multiply matrices (%zu x %zu) and (%zu x %zu)\n",
                first_matrix->rows, first_matrix->cols,
                second_matrix->rows, second_matrix->cols);
        return create_matrix(0, 0);
    }

    Matrix result = create_matrix(first_matrix->rows, second_matrix->cols);

    for (size_t i = 0; i < first_matrix->rows; i++)
    {
        for (size_t j = 0; j < second_matrix->cols; j++)
        {
            double sum = 0.0;

            for (size_t k = 0; k < first_matrix->cols; k++)
            {
                sum += first_matrix->get(first_matrix, i, k) *
                       second_matrix->get(second_matrix, k, j);
            }

            result.set(&result, i, j, sum);
        }
    }

    return result;
}

Matrix transpose_impl(Matrix *matrix)
{
    Matrix result = create_matrix(matrix->cols, matrix->rows);

    for (size_t i = 0; i < matrix->rows; i++)
    {
        for (size_t j = 0; j < matrix->cols; j++)
        {
            result.set(&result, j, i, matrix->get(matrix, i, j));
        }
    }

    return result;
}

Matrix add_impl(Matrix *first_matrix, Matrix *second_matrix)
{
    if (first_matrix->cols != second_matrix->cols ||
        (second_matrix->rows != 1 &&
         first_matrix->rows != second_matrix->rows))
    {
        fprintf(stderr,
                "Error: Cannot add matrices (%zu x %zu) and (%zu x %zu)\n",
                first_matrix->rows, first_matrix->cols,
                second_matrix->rows, second_matrix->cols);
        return create_matrix(0, 0);
    }

    Matrix result = create_matrix(first_matrix->rows, first_matrix->cols);

    for (size_t i = 0; i < first_matrix->rows; i++)
    {
        for (size_t j = 0; j < first_matrix->cols; j++)
        {
            size_t second_row = (second_matrix->rows == 1) ? 0 : i;

            double value = first_matrix->get(first_matrix, i, j) +
                           second_matrix->get(second_matrix, second_row, j);

            result.set(&result, i, j, value);
        }
    }

    return result;
}

Matrix sub_impl(Matrix *first_matrix, Matrix *second_matrix)
{
    if (first_matrix->rows != second_matrix->rows ||
        first_matrix->cols != second_matrix->cols)
    {
        fprintf(stderr,
                "Error: Cannot subtract matrices (%zu x %zu) and (%zu x %zu)\n",
                first_matrix->rows, first_matrix->cols,
                second_matrix->rows, second_matrix->cols);
        return create_matrix(0, 0);
    }

    Matrix result = create_matrix(first_matrix->rows, first_matrix->cols);

    for (size_t i = 0; i < first_matrix->rows; i++)
    {
        for (size_t j = 0; j < first_matrix->cols; j++)
        {
            double value = first_matrix->get(first_matrix, i, j) -
                           second_matrix->get(second_matrix, i, j);

            result.set(&result, i, j, value);
        }
    }

    return result;
}

Matrix scalar_multipy_impl(double val, Matrix *matrix)
{
    Matrix result = create_matrix(matrix->rows, matrix->cols);

    for (size_t i = 0; i < matrix->rows; i++)
    {
        for (size_t j = 0; j < matrix->cols; j++)
        {
            result.set(&result, i, j, val * matrix->get(matrix, i, j));
        }
    }

    return result;
}

Matrix hadamard_impl(Matrix *first_matrix, Matrix *second_matrix)
{
    if (first_matrix->rows != second_matrix->rows ||
        first_matrix->cols != second_matrix->cols)
    {
        fprintf(stderr,
                "Error: Cannot perform Hadamard multiplication on matrices (%zu x %zu) and (%zu x %zu)\n",
                first_matrix->rows, first_matrix->cols,
                second_matrix->rows, second_matrix->cols);
        return create_matrix(0, 0);
    }

    Matrix result = create_matrix(first_matrix->rows, first_matrix->cols);

    for (size_t i = 0; i < first_matrix->list.size; i++)
    {
        result.list.data[i] = first_matrix->list.data[i] *
                              second_matrix->list.data[i];
    }

    return result;
}

Matrix sum_rows_impl(Matrix *matrix)
{
    Matrix result = create_matrix(1, matrix->cols);

    for (size_t j = 0; j < matrix->cols; j++)
    {
        double sum = 0.0;

        for (size_t i = 0; i < matrix->rows; i++)
        {
            sum += matrix->get(matrix, i, j);
        }

        result.set(&result, 0, j, sum);
    }

    return result;
}

void print_impl(Matrix *matrix)
{
    for (size_t i = 0; i < matrix->rows; i++)
    {
        for (size_t j = 0; j < matrix->cols; j++)
        {
            printf(" %lf ", matrix->get(matrix, i, j));
        }

        printf("\n");
    }

    printf("size=(%zux%zu)\n", matrix->rows, matrix->cols);
}

Matrix create_matrix(size_t rows, size_t cols)
{
    Matrix matrix;

    matrix.rows = rows;
    matrix.cols = cols;
    matrix.list = create_list(rows * cols);

    matrix.get = get_impl;
    matrix.set = set_impl;
    matrix.free = free_impl;
    matrix.print = print_impl;

    for (size_t i = 0; i < rows * cols; i++)
    {
        matrix.list.push(&matrix.list, 0.0);
    }

    return matrix;
}

Matrix create_matrix_array(const double *values, size_t count, size_t rows, size_t cols)
{
    Matrix matrix;

    matrix.get = get_impl;
    matrix.set = set_impl;
    matrix.free = free_impl;
    matrix.print = print_impl;

    if (rows * cols != count)
    {
        fprintf(stderr,
                "Error: Matrix dimensions (%zu x %zu) do not match array length %zu\n",
                rows, cols, count);

        matrix.rows = 0;
        matrix.cols = 0;
        matrix.list = create_list(0);

        return matrix;
    }

    matrix.rows = rows;
    matrix.cols = cols;
    matrix.list = create_list_array(values, count);

    return matrix;
}

const MatrixProcessingStatic MatrixProcessing =
    {
        .dot = dot_impl,
        .transpose = transpose_impl,
        .add = add_impl,
        .sub = sub_impl,
        .scalar_multiply = scalar_multipy_impl,
        .hadamard = hadamard_impl,
        .sum_rows = sum_rows_impl};