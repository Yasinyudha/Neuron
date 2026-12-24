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
    for (size_t i = 0; i < count; i++)
    {
        if (table->lines[i] == NULL) continue;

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
                if (c == '\0') break;
                start = j + 1;
            }
        }
    }

    // Print rows left-aligned with a 2-space gutter
    for (size_t i = 0; i < count; i++)
    {
        if (table->lines[i] == NULL) continue;

        size_t start = 0;
        size_t col = 0;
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

BambuDataFrame create_dataframe_impl(const size_t rows_count, const size_t columns_count, char **rows, char **columns)
{
    BambuDataFrame table;

    table.data = create_matrix(rows_count, columns_count);
    table.columns = columns;
    table.lines = rows;
    table.print = print_df_impl;

    return table;
}

BambuDataFrame open_csv_impl(const char *filename, const char delimiter, int is_skip_header)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror("Error when opening file");
        return create_dataframe_impl(0, 0, NULL, NULL);
    }

    size_t capacity = 16;
    char **lines = malloc(capacity * sizeof(char *));

    if (lines == NULL)
    {
        fclose(file);
        return create_dataframe_impl(0, 0, NULL, NULL);
    }

    char line[1024];
    size_t count = 0;
    int row = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        row++;
        if (is_skip_header && row == 1)
        {
            continue;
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

                return create_dataframe_impl(0, 0, NULL, NULL);
            }
            lines = temp;
        }

        lines[count] = malloc(strlen(line) + 1);
        strcpy(lines[count], line);
        count++;
    }

    size_t columns = 0;
    for (size_t i = 0; i < strlen(lines[0]); i++)
    {
        if (lines[0][i] == delimiter)
        {
            columns++;
        }
    }

    fclose(file);
    return create_dataframe_impl(count, columns, lines, NULL);
}

const BambuStatic Bambu =
    {
        .create_dataframe = create_dataframe_impl,
        .open_csv = open_csv_impl};