#ifndef SNAKE_H
#define SNAKE_H

#include <stdint.h>
#include <stdbool.h>

#include "config.h"

#define MAX_SCORE (GRID - 1)

#define HEAD 0
#define PRIME_COLOR 0xF01111FF
#define SNAKE_SIZE CELL_SIZE

#define STARTING_LENGTH 3
#define STARTING_SCORE 0
#define SPEED CELL_SIZE

typedef struct {
  int width, height, x_pos, y_pos;
  uint32_t color;
} SnakeBody;

typedef struct {
  int length, score;
  SnakeBody body[MAX_SCORE];
} Snake;

typedef struct {
  int width, height, x_pos, y_pos;
  uint32_t color;
  bool is_spawned;
} Apple;

enum Direction {
    UP = 1,
    DOWN = 2,
    RIGHT = 3,
    LEFT = 4
};

// Per-direction cell deltas, indexed by enum Direction (index 0 unused).
// Screen coordinates: y grows downward, so UP is -y.
extern const int DIR_DX[5];
extern const int DIR_DY[5];

Snake init_snake(int *direction);
void reset_game(Snake *s, int *direction);
int snake_game_logic(Snake *s, int dir, Apple *food);
Apple spawn_food(const Snake *s);

#endif
