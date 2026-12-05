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