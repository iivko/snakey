#include <stdlib.h>

#include "config.h"

int random_int(int lower_bound, int upper_bound) {
  int value = rand() % (upper_bound - lower_bound + 1) + lower_bound;
  return value;
}

double rand_double(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);  // [0, 1)
}

int dot(int a[2], int b[2]) {
  return (a[0] * b[0]) + (a[1] * b[1]);
}