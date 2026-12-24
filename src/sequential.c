#include "sequential.h"
#include "layer.h"
#include "math_processing.h"
#include "activations.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void sequential_add_impl(Sequential *sequential, Layer layer)
{
    if (sequential == NULL)
    {
        return;
    }

    if (sequential->count == sequential->capacity)
    {
        size_t new_capacity = (sequential->capacity == 0) ? 4 : sequential->capacity * 2;
        Layer *new_layers = realloc(sequential->layers, new_capacity * sizeof(Layer));

        if (new_layers == NULL)
        {
            return;
        }

        sequential->layers = new_layers;
        sequential->capacity = new_capacity;
    }

    size_t index = sequential->count;
    sequential->layers[index] = layer;
    sequential->count++;
}

void sequential_forward_impl(Sequential *sequential)
{
    for (size_t i = 0; i <= sequential->count - 1; i++)
    {
        Matrix *input_layer = (i == 0) ? &sequential->x : &sequential->layers[i - 1].a;

        Matrix xw = MatrixProcessing.dot(input_layer, &sequential->layers[i].weights);
        Matrix z = MatrixProcessing.add(&xw, &sequential->layers[i].biases);

        Matrix a;
        if (strcmp(sequential->layers[i].activation, "relu") == 0)
        {
            a = NeuralNet.activations.relu(&z);
        }
        else if (strcmp(sequential->layers[i].activation, "sigmoid") == 0)
        {
            a = NeuralNet.activations.sigmoid(&z);
        }
        else if (strcmp(sequential->layers[i].activation, "tanh") == 0)
        {
            a = NeuralNet.activations.tanh(&z);
        }
        else
        {
            fprintf(stderr, "Error: Must specify activation function. Example: 'relu', etc");
        }

        sequential->layers[i].z = z;
        sequential->layers[i].a = a;
    }
}

void sequential_backward_impl(Sequential *sequential)
{
    for (size_t i = sequential->count; i-- > 0;)
    {
        Layer *layer = &sequential->layers[i];

        Matrix delta;
        if (i == sequential->count - 1)
        {
            Matrix error = MatrixProcessing.sub(&layer->a, &sequential->y);
            delta = MatrixProcessing.scalar_multiply(
                1.0 / sequential->y.rows, &error);
        }
        else
        {
            Matrix activation;
            if (strcmp(sequential->layers[i].activation, "relu") == 0)
            {
                activation = NeuralNet.activations.relu_grad(&layer->z);
            }
            else if (strcmp(sequential->layers[i].activation, "sigmoid") == 0)
            {
                activation = NeuralNet.activations.sigmoid_grad(&layer->z);
            }
            else if (strcmp(sequential->layers[i].activation, "tanh") == 0)
            {
                activation = NeuralNet.activations.tanh_grad(&layer->z);
            }

            Matrix w_transposed = MatrixProcessing.transpose(
                &sequential->layers[i + 1].weights);

            Matrix delta_w = MatrixProcessing.dot(
                &sequential->layers[i + 1].delta,
                &w_transposed);

            delta = MatrixProcessing.hadamard(&delta_w, &activation);
        }

        Matrix a_transposed = MatrixProcessing.transpose(
            i == 0 ? &sequential->x : &sequential->layers[i - 1].a);

        Matrix grad_w = MatrixProcessing.dot(&a_transposed, &delta);
        Matrix grad_b = MatrixProcessing.sum_rows(&delta);

        layer->delta = delta;
        layer->grad_w = grad_w;
        layer->grad_b = grad_b;
    }
}

void train_impl(Sequential *model, size_t epochs, double learning_rate)
{
    for (size_t i = 1; i <= epochs; i++)
    {
        model->forward(model);
        model->backward(model);

        if (i % 100 == 0)
        {
            double loss = NeuralNet.loss.mse(&model->layers[model->count - 1].a, &model->y);
            printf("Losses on epoch %zu: %lf\n", i, loss);
        }

        for (size_t j = 0; j < model->count; j++)
        {
            Matrix scalar_grad_w = MatrixProcessing.scalar_multiply(learning_rate, &model->layers[j].grad_w);
            Matrix scalar_grad_b = MatrixProcessing.scalar_multiply(learning_rate, &model->layers[j].grad_b);

            model->layers[j].weights = MatrixProcessing.sub(&model->layers[j].weights, &scalar_grad_w);
            model->layers[j].biases = MatrixProcessing.sub(&model->layers[j].biases, &scalar_grad_b);
        }
    }
}

Matrix predict_impl(Sequential *sequential, Matrix *x)
{
    for (size_t i = 0; i < sequential->count; i++)
    {
        Matrix *layer_input = (i == 0) ? x : &sequential->layers[i - 1].a_test;

        Matrix current_bias = sequential->layers[i].biases;
        Matrix bias_test = create_matrix(layer_input->rows, sequential->layers[i].cols);

        for (size_t k = 0; k < bias_test.rows; k++)
        {
            for (size_t j = 0; j < bias_test.cols; j++)
            {
                bias_test.set(&bias_test, k, j, current_bias.get(&current_bias, 0, j));
            }
        }

        Matrix xw = MatrixProcessing.dot(layer_input, &sequential->layers[i].weights);
        Matrix z_test = MatrixProcessing.add(&xw, &bias_test);

        Matrix a_test;
        if (strcmp(sequential->layers[i].activation, "relu") == 0)
        {
            a_test = NeuralNet.activations.relu(&z_test);
        }
        else if (strcmp(sequential->layers[i].activation, "sigmoid") == 0)
        {
            a_test = NeuralNet.activations.sigmoid(&z_test);
        }
        else if (strcmp(sequential->layers[i].activation, "tanh") == 0)
        {
            a_test = NeuralNet.activations.tanh(&z_test);
        }
        else
        {
            fprintf(stderr, "Error: Must specify activation function. Example: 'relu', etc");
        }

        sequential->layers[i].a_test = a_test;
        sequential->layers[i].z_test = z_test;
    }

    return sequential->layers[sequential->count - 1].a_test;
}

Sequential create(Matrix x, Matrix y)
{
    Sequential sequential = {
        .layers = NULL,
        .count = 0,
        .capacity = 0,
        .x = x,
        .y = y,
        .add = sequential_add_impl,
        .forward = sequential_forward_impl,
        .backward = sequential_backward_impl,
        .train = train_impl,
        .predict = predict_impl};

    return sequential;
}