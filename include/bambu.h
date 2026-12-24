#ifndef BAMBU_H
#define BAMBU_H

#include "math_processing.h"

typedef struct BambuDataFrame BambuDataFrame;

struct BambuDataFrame
{
    char **lines;
    Matrix data;

    void (*print)(BambuDataFrame *table, size_t count);
};

typedef struct
{
    BambuDataFrame (*create_dataframe)(const size_t count, const size_t columns, char **rows);
    BambuDataFrame (*open_csv)(const char *filename, const char delimiter, int is_skip_header);
} BambuStatic;

extern const BambuStatic Bambu;

#endif