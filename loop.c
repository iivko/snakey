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

  Snake snake = init_snake();

  run = true;
  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
      }
    }

    snake_rendering(&snake);

    update_framebuffer(renderer, texture);
  }

  cleanup(window, renderer, texture);
  return;
}
