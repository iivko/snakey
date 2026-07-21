#ifndef Q_LEARNING_H
#define Q_LEARNING_H

#include "snake.h"

// Learning stats, exposed for the HUD / logging.
extern float exploration_prob;
extern int q_episodes;

int taken_direction(int dir, int action);
int get_state(Snake *s, int direction, Apple *food);
int q_learning(Snake *s, int *direction, Apple *food);

void save_q_table(const char *path);
int load_q_table(const char *path);

#endif
