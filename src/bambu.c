#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "bambu.h"
#include "math_processing.h"

size_t trim_field_len(const char *s, size_t len)
{
    while (len > 0 && (s[len - 1] == '\r' || s[len - 1] == '\n'))
    {
        len--;
    }
    return len;
}

void print_df_impl(BambuDataFrame *table, size_t count)
{
    if (table == NULL || table->lines == NULL || count == 0)
    {
        return;
    }

    // Count columns from the first non-null line
    size_t num_cols = 1;
    for (size_t j = 0; table->lines[0][j] != '\0'; j++)
    {
        if (table->lines[0][j] == ',')
        {
            num_cols++;
        }
    }

    size_t *col_widths = calloc(num_cols, sizeof(size_t));
    if (col_widths == NULL)
    {
        return;
    }

    // Compute max width per column (including final column)
    int index_width = 1;
    for (size_t i = 0; i < count; i++)
    {
        if (table->lines[i] == NULL)
            continue;

        if (table->index[i] != NULL)
        {
            int len = (int)strlen(table->index[i]);
            if (len > index_width)
            {
                index_width = len;
            }
        }

        size_t start = 0;
        size_t col = 0;
        for (size_t j = 0;; j++)
        {
            char c = table->lines[i][j];
            if (c == ',' || c == '\0')
            {
                size_t len = trim_field_len(&table->lines[i][start], j - start);
                if (col < num_cols && len > col_widths[col])
                {
                    col_widths[col] = len;
                }
                col++;
                if (c == '\0')
                    break;
                start = j + 1;
            }
        }
    }

    // Print rows left-aligned with a 2-space gutter
    for (size_t i = 0; i < count; i++)
    {
        if (table->lines[i] == NULL)
            continue;

        size_t start = 0;
        size_t col = 0;

        if (i != 0)
        {
            int index_length = (int)strlen(table->index[i]);
            printf("%-*.*s", index_width, index_length, table->index[i]);
            printf("  ");
        }
        else
        {
            printf("%-*s", index_width + 2, "");
        }

        for (size_t j = 0;; j++)
        {
            char c = table->lines[i][j];
            if (c == ',' || c == '\0')
            {
                size_t len = trim_field_len(&table->lines[i][start], j - start);
                int width = (col < num_cols) ? (int)col_widths[col] : (int)len;

                printf("%-*.*s", width, (int)len, &table->lines[i][start]);
                if (c == ',')
                {
                    printf("   ");
                    start = j + 1;
                }
                else
                {
                    break;
                }
                col++;
            }
        }
        printf("\n");
    }

    free(col_widths);
}

BambuDataFrame create_dataframe_impl(const size_t rows_count, const size_t columns_count, char **rows, char **columns, char **index)
{
    BambuDataFrame table;

    table.data = create_matrix(rows_count, columns_count);
    table.columns = columns;
    table.lines = rows;
    table.index = index;

    table.print = print_df_impl;

    return table;
}

BambuDataFrame open_csv_impl(const char *filename, const char delimiter)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror("Error when opening file");
        return create_dataframe_impl(0, 0, NULL, NULL, NULL);
    }

    size_t capacity = 16;
    size_t columns_capacity = 2;
    size_t columns_count = 0;
    char **lines = malloc(capacity * sizeof(char *));
    char **columns = malloc(columns_capacity * sizeof(char *));

    if (lines == NULL)
    {
        fclose(file);
        return create_dataframe_impl(0, 0, NULL, NULL, NULL);
    }

    char line[1024];
    size_t count = 0;
    int row = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        row++;
        if (row == 1)
        {
            size_t start = 0;
            for (size_t i = 0;; i++)
            {
                if (line[i] == delimiter || line[i] == '\0')
                {
                    if (columns_count >= columns_capacity)
                    {
                        columns_capacity *= 2;
                        char **temp = realloc(columns, columns_capacity * sizeof(char *));
                        if (temp == NULL)
                        {
                            for (size_t k = 0; k < columns_count; k++)
                                free(columns[k]);
                            free(columns);
                            for (size_t k = 0; k < count; k++)
                                free(lines[k]);
                            free(lines);
                            fclose(file);
                            return create_dataframe_impl(0, 0, NULL, NULL, NULL);
                        }
                        columns = temp;
                    }

                    size_t len = i - start;
                    columns[columns_count] = malloc(len + 1);
                    if (columns[columns_count] == NULL)
                    {
                        for (size_t k = 0; k < columns_count; k++)
                            free(columns[k]);
                        free(columns);
                        for (size_t k = 0; k < count; k++)
                            free(lines[k]);
                        free(lines);
                        fclose(file);
                        return create_dataframe_impl(0, 0, NULL, NULL, NULL);
                    }
                    memcpy(columns[columns_count], &line[start], len);
                    columns[columns_count][len] = '\0';
                    columns_count++;

                    if (line[i] == '\0')
                    {
                        break;
                    }
                    start = i + 1;
                }
            }
        }

        line[strcspn(line, "\r\n")] = '\0';

        if (count >= capacity)
        {
            capacity *= 2;
            char **temp = realloc(lines, capacity * sizeof(char *));
            if (temp == NULL)
            {
                for (size_t i = 0; i < count; i++)
                    free(lines[i]);
                free(lines);
                fclose(file);

                return create_dataframe_impl(0, 0, NULL, NULL, NULL);
            }
            lines = temp;
        }

        lines[count] = malloc(strlen(line) + 1);
        strcpy(lines[count], line);
        count++;
    }

    char **index = malloc(count * sizeof(char *));
    for (int i = 0; i < (int)count; i++)
    {
        index[i] = malloc(16 * sizeof(char));
        snprintf(index[i], 16, "%d", i - 1);
    }

    fclose(file);
    return create_dataframe_impl(count, columns_count, lines, columns, index);
}

const BambuStatic Bambu =
    {
        .create_dataframe = create_dataframe_impl,
        .open_csv = open_csv_impl};