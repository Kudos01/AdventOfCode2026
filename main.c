#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

typedef struct {
  int *array;
  size_t used;
  size_t size;
} Array;

void initArray(Array *a, size_t initialSize) {
  a->array = malloc(initialSize * sizeof(int));
  a->used = 0;
  a->size = initialSize;
}

void insertArray(Array *a, int element) {
  // a->used is the number of used entries, because a->array[a->used++] updates a->used only *after* the array has been accessed.
  // Therefore a->used can go up to a->size 
  if (a->used == a->size) {
    a->size *= 2;
    a->array = realloc(a->array, a->size * sizeof(int));
  }
  a->array[a->used++] = element;
}

void freeArray(Array *a) {
  free(a->array);
  a->array = NULL;
  a->used = a->size = 0;
}

int main(void)
{
    FILE* file = fopen("input.txt", "r");
    char * line = NULL;
    size_t len = 0;
    size_t read;

    int counter =0;

    if (file == NULL)
      exit(EXIT_FAILURE);

    int rows = 0;
    int cols = 0;

    char ** matrix = NULL;

    while ((read = getline(&line, &len, file)) != -1) {
      // printf("Retrieved line of length %zu\n", read);
      // printf("string : %s\n", line);
      // memmove(matrix[rows], line, len + 1 );

      cols = read;
      rows++;
    }

    rewind(file);

    matrix = malloc(rows * sizeof(char *));

    int i = 0;

    while ((read = getline(&line, &len, file)) != -1) {
      matrix[i] = malloc((cols + 1) * sizeof(char));
      memmove(matrix[i], line, cols);
      matrix[i][cols] = '\0';
      i++;
    }

    // Find only squares, no diagonals
    for (i = 0; i < rows -1; i++) {
      for (int j = 0; j < cols -1; j++) {
        // printf("%c\n", matrix[i][j]);

        if (matrix[i][j] == '#') {

          int r_test = i + 1;
          int c_test = j + 1;

          while (r_test < rows && c_test < cols) {

            if (matrix[r_test][c_test] == '#'
              && matrix[i][c_test] == '#'
              && matrix[r_test][j] == '#') {
                counter++;
            }
            
            r_test++;
            c_test++;
          }
        }
      }
    }

    for (i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {

        if (matrix[i][j] == '#') {

          int r_test = i + 1;
          // Iterate through rows and cols
          while (r_test < rows) {
            int c_test = j + 1;
            while (c_test < cols) {
              if (matrix[r_test][c_test] == '#') {
                // calculate at which "offset" from i,j this is at, th try to find the other hashes.
                int rows_down = r_test - i;
                int cols_forward = c_test - j;

                int row_p1 = r_test + cols_forward; // first point to test
                int col_p1 = c_test - rows_down; // first point to test

                int row_p2 = r_test + cols_forward - rows_down; // second point to test
                int col_p2 = c_test - rows_down - cols_forward; // second point to test

                if (row_p1 >= 0 && row_p1 < rows
                && col_p1 >= 0 && col_p1 < cols
                && row_p2 >= 0 && row_p2 < rows
                && col_p2 >= 0 && col_p2 < cols) { // Bounds check
                  if (matrix[row_p1][col_p1] == '#' && matrix[row_p2][col_p2] == '#') { // check the points themselves
                    counter++;
                  }
                }
              }
              c_test++;
            }
            r_test++;
          }
        }
      }
    }

    for (int i = 0; i < rows; i++) {
      free(matrix[i]);
    }

    free(matrix);

    printf("count: %d\n", counter);
    
    fclose(file);

    if (line)
      free(line);

    exit(EXIT_SUCCESS);
}