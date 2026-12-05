#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

const char pattern[6] = {"roygbv"};
const char pattern_new[6] = {"rvbgyo"};

// typedef int arraytype;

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

int get_steps_taken(char destination){
  
  static int pointer = 0;
  int steps_taken = 0;

  if (steps_taken == 0 && pattern[pointer] == destination) {
    return 6; // special case, do a full loop
  }

  while(pattern[pointer] != destination) {

    if (pointer == 5) {
      pointer = 0;
    } else {
      pointer++;
    }

    steps_taken++;
  }

  return steps_taken;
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
      rows++;
    }

    cols = len + 1;

    rewind(file);

    matrix = malloc(rows * sizeof(char *));

    int i = 0;

    while ((read = getline(&line, &len, file)) != -1) {
      matrix[i] = malloc((read) * sizeof(char));
      memmove(matrix[i], line, read);
      matrix[i][read -1] = '\0';
      i++;
    }

    for (i = 0; i < rows -1; i++) {
      for (int j = 0; j < cols -1; j++) {
        // printf("%c\n", matrix[i][j]);

        if (matrix[i][j] == '#') {
          // Check from furthest corner from this hash and work backwards
          // check distance from edges
          int distance_to_right = cols - 1 - j;
          int distance_to_bottom = rows - 1 - i;

          // Get the smallest
          int smallest = distance_to_right < distance_to_bottom ? distance_to_right : distance_to_bottom;

          while (smallest > 0 && smallest > i && smallest > j) {
            if (matrix[i + smallest][j + smallest] == '#'
              && matrix[i][j + smallest] == '#'
              && matrix[i + smallest][j] == '#') {
                counter ++;
            }
            smallest--;
          }
        }
      }
    }

    printf("count: %d", counter);
    
    fclose(file);

    if (line)
      free(line);

    exit(EXIT_SUCCESS);
}