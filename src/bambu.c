#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "bambu.h"
#include "math_processing.h"

void print_df_impl(BambuDataFrame *table, size_t count)
{
    size_t maximum_character_count = 0;
    if (table->lines != NULL)
    {
        for (size_t i = 0; i < count; i++)
        {
            size_t character_count = 0;
            for (size_t j = 0; table->lines[i][j] != '\0'; j++)
            {
                if (table->lines[i][j] == ',')
                {
                    if (character_count > maximum_character_count)
                    {
                        maximum_character_count = character_count;
                    }
                    character_count = 0;
                }
                else
                {
                    character_count++;
                    maximum_character_count = character_count;
                }
            }
        }

        for (size_t i = 0; i < count; i++)
        {
            size_t start = 0;
            for (size_t j = 0;; j++)
            {
                char c = table->lines[i][j];
                if (c == ',' || c == '\n' || c == '\r' || c == '\0')
                {
                    int len = (int)(j - start);
                    printf("%*.*s", (int)maximum_character_count, len, &table->lines[i][start]);

                    if (c == ',')
                    {
                        printf("  ");
                        start = j + 1;
                    }
                    else
                    {
                        break;
                    }
                }
            }
            printf("\n");
        }
    }
}

BambuDataFrame create_dataframe_impl(const size_t count, const size_t columns, char **rows)
{
    BambuDataFrame table;

    table.data = create_matrix(count, columns);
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
        return create_dataframe_impl(0, 0, NULL);
    }

    size_t capacity = 16;
    char **lines = malloc(capacity * sizeof(char *));
    if (lines == NULL)
    {
        fclose(file);
        return create_dataframe_impl(0, 0, NULL);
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

                return create_dataframe_impl(0, 0, NULL);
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
    return create_dataframe_impl(count, columns, lines);
}

const BambuStatic Bambu =
    {
        .create_dataframe = create_dataframe_impl,
        .open_csv = open_csv_impl};