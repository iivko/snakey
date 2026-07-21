#include <stdbool.h>

#include "config.h"
#include "snake.h"

// Per-direction cell deltas, indexed by enum Direction (index 0 unused).
// Screen coordinates: y grows downward, so UP is -y.
const int DIR_DX[5] = { 0,  0, 0, 1, -1 };   // -, UP, DOWN, RIGHT, LEFT
const int DIR_DY[5] = { 0, -1, 1, 0,  0 };

static bool in_grid(int x, int y) {
  return x >= 0 && x < X_GRID && y >= 0 && y < Y_GRID;
}

static SnakeBody make_part(int x, int y) {
  return (SnakeBody){ .width = CELL_SIZE,
                      .height = CELL_SIZE,
                      .x_pos = x,
                      .y_pos = y,
                      .color = PRIME_COLOR };
}

// Lay the snake out at a random spot with the body trailing BEHIND the
// direction of travel, and hand that direction back to the caller. Layout
// and movement direction always agree this way — when they were picked
// independently the snake could spawn facing straight into its own body
// and die on the very first move.
static void spawn_snake(Snake *s, int *direction) {
  s->length = STARTING_LENGTH;
  s->score = STARTING_SCORE;

  int dir = random_int(1, 4);

  int x, y;
  do {
    x = random_int(0, X_GRID - 1);
    y = random_int(0, Y_GRID - 1);
    // the trailing end of the body has to fit on the grid too
  } while (!in_grid(x - DIR_DX[dir] * (STARTING_LENGTH - 1),
                    y - DIR_DY[dir] * (STARTING_LENGTH - 1)));

  for (int i = 0; i < s->length; i++) {
    s->body[i] = make_part(x - DIR_DX[dir] * i, y - DIR_DY[dir] * i);
  }

  *direction = dir;
}

Snake init_snake(int *direction) {
  Snake s = {0};
  spawn_snake(&s, direction);
  return s;
}

void reset_game(Snake *s, int *direction) {
  spawn_snake(s, direction);
}

int snake_game_logic(Snake *s, int dir, Apple *food) {
  // Pull the body forward: every segment steps into the one ahead of it.
  for (int i = s->length - 1; i > 0; i--) {
    s->body[i].x_pos = s->body[i - 1].x_pos;
    s->body[i].y_pos = s->body[i - 1].y_pos;
  }

  SnakeBody *head = &s->body[HEAD];
  int next_x = head->x_pos + DIR_DX[dir];
  int next_y = head->y_pos + DIR_DY[dir];

  if (!in_grid(next_x, next_y)) return 1; // hit a wall

  head->x_pos = next_x;
  head->y_pos = next_y;

  for (int i = 1; i < s->length; i++) {
    if (head->x_pos == s->body[i].x_pos && head->y_pos == s->body[i].y_pos)
      return 1; // bit itself
  }

  if (food->is_spawned && head->x_pos == food->x_pos &&
      head->y_pos == food->y_pos) {
    // Grow by duplicating the tail in place: the copy unfolds on the next
    // move. (Extrapolating a new segment from the HEAD's direction could
    // place it outside the grid — and off-grid cells scribble outside the
    // framebuffer when rendered.)
    if (s->length < MAX_SCORE) {
      s->body[s->length] = s->body[s->length - 1];
      s->length++;
    }
    s->score++;

    // Classic snake: there is always food on the board.
    *food = spawn_food(s);
  }

  return 0;
}

// Drop food on a random cell anywhere on the grid that the snake doesn't
// cover. (Previously food used the snake's spawn-margin check, which kept
// it out of a 3-cell border and let it land ON the snake.)
Apple spawn_food(const Snake *s) {
  int x, y;
  bool on_snake;

  do {
    x = random_int(0, X_GRID - 1);
    y = random_int(0, Y_GRID - 1);

    on_snake = false;
    for (int i = 0; i < s->length; i++) {
      if (x == s->body[i].x_pos && y == s->body[i].y_pos) {
        on_snake = true;
        break;
      }
    }
  } while (on_snake);

  return (Apple){
    .width = CELL_SIZE,
    .height = CELL_SIZE,
    .x_pos = x,
    .y_pos = y,
    .color = 0xFFFF00FF,
    .is_spawned = true,
  };
}
