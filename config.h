#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800

#define WINDOW_SIZE (WINDOW_WIDTH * WINDOW_HEIGHT) // 960000 pixels

#define CELL_SIZE 20

#define SNAKE_COLOR 0xF01111FF
#define START_BODY_SIZE 3

#define X_GRID (WINDOW_WIDTH / CELL_SIZE)  // 1200 / 20 = 60
#define Y_GRID (WINDOW_HEIGHT / CELL_SIZE) // 800 / 20 = 40
#define GRID (X_GRID * Y_GRID)

#define DELAY 16 // 16 ms because 1000 ms / 60 fps ≈ 16.67

int random_int(int lower_bound, int upper_bound);
double rand_double(void);
int dot(int a[2], int b[2]);

#endif
