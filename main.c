#include <stdlib.h>
#include <time.h>

#include "config.h"
#include "graphics.h"
#include "loop.h"
#include "snake.h"

#include <SDL3/SDL.h>


int main(void) {
  srand(time(NULL));
  loop();

  return 0;
}
