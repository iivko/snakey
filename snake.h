#ifndef SNAKE_H
#define SNAKE_H

#include <stdint.h>

typedef struct {
  int width, height, x_pos, y_pos;
  uint32_t color;
} SnakeBody;

struct Snake {
  int length, score;
  SnakeBody body[]; // Max body
};

struct Apple {
  int width, height, x_pos, y_pos;
  uint32_t color;
};

#endif
