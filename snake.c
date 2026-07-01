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
  if (
        x - STARTING_LENGTH < 0 || x + STARTING_LENGTH > X_GRID ||
        y - STARTING_LENGTH < 0 || y + STARTING_LENGTH > Y_GRID
    ) return false;

  return true;
}

int snake_game_logic(Snake *s, int dir, Apple *food) {
  /*

  This can be easen up with Linked Lists, but because I'm too lazy, I won't be doing that.

  */

  SnakeBody *head = &s->body[HEAD];

  for (int body_part = s->length - 1; body_part > 0; body_part--) {
    SnakeBody *current = &s->body[body_part];
    SnakeBody *next = &s->body[body_part - 1];

    current->x_pos = next->x_pos;
    current->y_pos = next->y_pos;
  }

  int next_pos;
  if (dir == UP) { // blah blah logic
    next_pos = head->y_pos - 1;
    if (next_pos < 0) return 1;

    head->y_pos = next_pos;
    for (int body_part = 1; body_part < s->length; body_part++) {
      if (head->x_pos == s->body[body_part].x_pos && head->y_pos == s->body[body_part].y_pos) return 1;
    }

  } else if (dir == DOWN) {
    next_pos = head->y_pos + 1;
    if (next_pos > Y_GRID - 1) return 1;

    head->y_pos = next_pos;
    for (int body_part = 1; body_part < s->length; body_part++) {
      if (head->x_pos == s->body[body_part].x_pos && head->y_pos == s->body[body_part].y_pos) return 1;
    }

  } else if (dir == RIGHT) {
    next_pos = head->x_pos + 1;
    if (next_pos > X_GRID - 1) return 1;

    head->x_pos = next_pos;

    for (int body_part = 1; body_part < s->length; body_part++) {
      if (head->x_pos == s->body[body_part].x_pos && head->y_pos == s->body[body_part].y_pos) return 1;
    }

  } else if (dir == LEFT) {
    next_pos = head->x_pos - 1;
    if (next_pos < 0) return 1;

    head->x_pos = next_pos;

    for (int body_part = 1; body_part < s->length; body_part++) {
      if (head->x_pos == s->body[body_part].x_pos && head->y_pos == s->body[body_part].y_pos) return 1;
    }
    
  }

  if (head->x_pos == food->x_pos && head->y_pos == food->y_pos) {
    food->color = 0x00FF08FF;
    food->is_spawned = false;

    if (dir == UP) {
      s->body[s->length] = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = s->body[s->length - 1].x_pos,
                             .y_pos = s->body[s->length - 1].y_pos - 1,
                             .color = 0xF01111FF};
    }
    else if (dir == DOWN) {
      s->body[s->length] = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = s->body[s->length - 1].x_pos,
                             .y_pos = s->body[s->length - 1].y_pos + 1,
                             .color = 0xF01111FF};
    }
    else if (dir == RIGHT) {
      s->body[s->length] = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = s->body[s->length - 1].x_pos + 1,
                             .y_pos = s->body[s->length - 1].y_pos,
                             .color = 0xF01111FF};
    }
    else if (dir == LEFT) {
      s->body[s->length] = (SnakeBody){.width = CELL_SIZE,
                             .height = CELL_SIZE,
                             .x_pos = s->body[s->length - 1].x_pos - 1,
                             .y_pos = s->body[s->length - 1].y_pos,
                             .color = 0xF01111FF};
    }
    
    s->length++;
    s->score++;
  }

  return 0;
}

void reset_game(Snake *s) {
  /*
    hahaha this is the shitiest code ive writen
  */
  s->score = 0;

  for (int i = (*s).length - 1; i > 0; i--) {
    s->body[i] = (SnakeBody){0};
  }
  s->length = STARTING_LENGTH;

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

      s->body[i] = part;
    }

    break;
  }

}

// Every 3 sec food object should be spawned
// if there is 3 apples in the map we stop
Apple spawn_food(void) {
  int x;
  int y;

  do {
        x = random_int(0, X_GRID - 1);
        y = random_int(0, Y_GRID - 1);
    } while (!check_spawn_point(x, y));

  return (Apple){
    .width = CELL_SIZE,
    .height = CELL_SIZE,
    .x_pos = x,
    .y_pos = y,
    .color = 0xFFFF00FF,
    .is_spawned = true
  };
}
