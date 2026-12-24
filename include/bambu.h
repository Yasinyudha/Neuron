#ifndef BAMBU_H
#define BAMBU_H

#include "math_processing.h"

typedef struct BambuDataFrame BambuDataFrame;

struct BambuDataFrame
{
    char **lines;
    char **columns;
    char **index;
    Matrix data;

    void (*print)(BambuDataFrame *table, size_t count);
};

typedef struct
{
    BambuDataFrame (*create_dataframe)(const size_t rows_count, const size_t columns_count, char **rows, char **columns, char **index);
    BambuDataFrame (*open_csv)(const char *filename, const char delimiter);
} BambuStatic;

extern const BambuStatic Bambu;

#endif