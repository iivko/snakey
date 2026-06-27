#include <stdbool.h>

#include "config.h"
#include "graphics.h"
#include "snake.h"

#include <SDL3/SDL.h>

bool run;

void loop(void) {
  int init_failed = initialize_sdl();
  if (init_failed)
    return;

  run = true;
  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    // 0xF01111FF
    SnakeBody s = {.width = CELL_SIZE,
                   .height = CELL_SIZE,
                   .x_pos = 20,
                   .y_pos = 15,
                   .color = 0xF01111FF};

    int position = (s.y_pos * CELL_SIZE) * WINDOW_WIDTH + (s.x_pos * CELL_SIZE);
    for (int i = 0; i < s.height; i++) {
      for (int j = 0; j < s.width; j++) {

        buffer[position + (i * WINDOW_WIDTH) + j] = s.color;
      }
    }

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
      }
    }

    update_framebuffer(renderer, texture);
  }

  cleanup(window, renderer, texture);
  return;
}
