#include <stdbool.h>

#include "config.h"
#include "snake.h"

Snake init_snake(void) {
  Snake s = {.length = STARTING_LENGTH, .score = 0, .body = {0}};

  while (true) {
    int x = random_int(0, X_GRID - 1);
    int y = random_int(0, Y_GRID - 1);

    // Check if spawn point is okay
    if (!check_spawn_point(x, y)) {
      continue;
    }

    // body creation
    SnakeBody part;
    int direction = random_int(1, 4);
    for (int i = 0; i < STARTING_LENGTH; i++) {
      if (i == 0) {
        part = (SnakeBody){.width = CELL_SIZE,
                           .height = CELL_SIZE,
                           .x_pos = x,
                           .y_pos = y,
                           .color = 0xF01111FF};
      } else {

        switch (direction) {
        case 1:
          part = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = x - i,
                             .y_pos = y,
                             .color = 0xF01111FF};
          break;
        case 2:
          part = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = x + i,
                             .y_pos = y,
                             .color = 0xF01111FF};
          break;
        case 3:
          part = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = x,
                             .y_pos = y - i,
                             .color = 0xF01111FF};
          break;
        case 4:
          part = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = x,
                             .y_pos = y + i,
                             .color = 0xF01111FF};
          break;
        default:
          part = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = x + i,
                             .y_pos = y,
                             .color = 0xF01111FF};
          break;
        }
      }

      s.body[i] = part;
    }

    break;
  }

  return s;
}

bool check_spawn_point(int x, int y) {
  if (x - STARTING_LENGTH < 0 || x + STARTING_LENGTH > X_GRID ||
      y - STARTING_LENGTH < 0 || y + STARTING_LENGTH > Y_GRID) {
    return false;
  }

  return true;
}
