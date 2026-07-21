#ifndef Q_LEARNING_H
#define Q_LEARNING_H

#include <stdbool.h>

#include "config.h"
#include "snake.h"

#define EPOCHS 1000



int taken_direction(int dir, int action);
void is_danger(Snake *s, int direction);
void find_food(Snake *s, int direction, Apple *food);
int state_to_idx();
int get_state(Snake *s, int direction, Apple *food);
int argmax_float(float *array, int length);
int q_learning(Snake *s, int *direction, Apple *food);

#endif
