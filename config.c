#include <stdlib.h>

#include "config.h"

int random_int(int lower_bound, int upper_bound) {
  int value = rand() % (upper_bound - lower_bound + 1) + lower_bound;
  return value;
}
