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

    while ((read = getline(&line, &len, file)) != -1) {
      printf("Retrieved line of length %zu:\n", read);
      // printf("string : %s\n", line);
    }

    char * rearranged = malloc((len + 1) * sizeof(char));
    rearranged[len] = '\0';

    int r_counter = 0;
    for (size_t a = 0; a < 6; a++) {
      for (size_t i = 0; i < (len - 1); i++) {
        if (pattern_new[a] == line[i]){ // we want to check pattern new to rearrange in order of furthest possible letters
          // add it to the rearranged array
          rearranged[r_counter++] = line[i]; 
        }
        // printf("char: %c\n", line[i]);
        // counter += get_steps_taken(line[i]);
      }
    }

      for (size_t i = 0; i < (len - 1); i++) {
        // printf("char: %c\n", line[i]);
        counter += get_steps_taken(rearranged[i]);
      }

    printf("counter : %d\n", counter);
    // printf("og : %s\n", line);
    // printf("rearranged : %s\n", rearranged);

    fclose(file);

    if (line)
      free(line);

    exit(EXIT_SUCCESS);
}