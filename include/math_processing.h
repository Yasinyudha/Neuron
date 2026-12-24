#ifndef MATH_PROCESSING_H
#define MATH_PROCESSING_H

#include "dynamic_list.h"

typedef struct Matrix Matrix;

struct Matrix
{
    size_t rows;
    size_t cols;
    DynamicList list;

    double (*get)(Matrix *list, size_t row, size_t col);
    void (*set)(Matrix *matrix, size_t row, size_t col, double val);
    void (*free)(Matrix *matrix);
    void (*print)(Matrix *matrix);
};

typedef struct
{
    Matrix (*dot)(Matrix *first_matrix, Matrix *second_matrix);
    Matrix (*transpose)(Matrix *matrix);
    Matrix (*add)(Matrix *first_matrix, Matrix *second_matrix);
    Matrix (*sub)(Matrix *first_matrix, Matrix *second_matrix);
    Matrix (*scalar_multiply)(double val, Matrix *matrix);
    Matrix (*hadamard)(Matrix *first_matrix, Matrix *second_matrix);
    Matrix (*sum_rows)(Matrix *matrix);
} MatrixProcessingStatic;

extern const MatrixProcessingStatic MatrixProcessing;

Matrix create_matrix(size_t rows, size_t cols);
Matrix create_matrix_array(const double *values, size_t count, size_t rows, size_t cols);

#define ARRAY(...) \
    (double[]) { __VA_ARGS__ }
#define create_matrix_from_array(arr, rows, cols) \
    create_matrix_array((arr), sizeof(arr) / sizeof(double), (rows), (cols))

#endif