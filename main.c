#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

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

int main(void)
{
    FILE* file = fopen("input.txt", "r");
    char * line = NULL;
    size_t len = 0;
    size_t read;

    Array ids;
    initArray(&ids, 10);

    if (file == NULL)
      exit(EXIT_FAILURE);

    while ((read = getline(&line, &len, file)) != -1) {
      // printf("Retrieved line of length %zu:\n", read);
      // printf("%s", line);
      long a = strtol(line, NULL, 10 );
      insertArray(&ids, (int) a);
      // printf("num: %ld\n", a);
    }

    int largest = 0;

    for (int i = 0; i < ids.used; i++) {
        if (ids.array[i] > largest)
          largest = ids.array[i];
    }

    int * hist = (int *) malloc(largest * sizeof(int));

    printf("largest num: %d\n", largest);

    for (int i = 0; i < ids.used; i++) {
      // printf("checking: %d\n", ids.array[i]);
      hist[ids.array[i]]++;
    }

    for (int i = 0; i < largest; i++) {
        printf("hist nums: %d\n", hist[i]);
    }

    printf("Done hist.\n");

    int numbers_occurences[3] = {INT_MAX, INT_MAX, INT_MAX};
    int numbers[3] = {0,0,0};
    
    for (int i = 0; i < 3; i++) {
      // printf("index: %d\n", i);
      for (int j = 0; j < largest; j++) {
        // printf("index j : %d\n", j);
        if (hist[j] > 0 && hist[j] < numbers_occurences[i]) {
          numbers_occurences[i] = hist[j];
          numbers[i] = j;
        }
      }

      printf("Least common num: %d\n", numbers[i]);
      hist[numbers[i]] = INT_MAX;
    }

    printf("three largest: %d, %d, %d\n", numbers[0], numbers[1], numbers[2]);

    printf("ans: %d\n", numbers[0] * numbers[1] * numbers[2]);

    fclose(file);

    freeArray(&ids);
    free(hist);

    if (line)
        free(line);

    exit(EXIT_SUCCESS);
}