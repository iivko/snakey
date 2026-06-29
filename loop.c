#include <stdbool.h>

#include "config.h"
#include "graphics.h"
#include "snake.h"

#include <SDL3/SDL.h>

bool run;
bool is_game_started;

int direction;
int last_key_down;

void loop(void) {
  int init_failed = initialize_sdl();
  if (init_failed)
    return;

  Snake snake = init_snake();

  run = true;
  is_game_started = false;
  direction = random_int(1, 4);

  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    if (is_game_started) {
      if (snake_game_logic(&snake, direction) == 1) {
        reset_game(&snake);
        is_game_started = false;
      }
    }

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
        is_game_started = false;
      }
      else if (event.type == SDL_EVENT_KEY_DOWN) {
        /*

          Very primitive and nested way, but it works
           
        */

        if (event.key.scancode == SDL_SCANCODE_SPACE) {
          if (is_game_started) {
            is_game_started = false;
            break;
          }
          is_game_started = true;
        }
        else if (is_game_started) {

            switch (event.key.scancode) {
            case SDL_SCANCODE_W:
              if (direction != DOWN && last_key_down != SDL_SCANCODE_W) {
                  last_key_down = SDL_SCANCODE_W;
                  direction = UP;
                  if (snake_game_logic(&snake, direction) == 1) {
                    reset_game(&snake);
                    is_game_started = false;
                  }
                }
              break;
          
            case SDL_SCANCODE_S:
              if (direction != UP && last_key_down != SDL_SCANCODE_S) {
                  last_key_down = SDL_SCANCODE_S;
                  direction = DOWN;
                  if (snake_game_logic(&snake, direction) == 1) {
                    reset_game(&snake);
                    is_game_started = false;
                  }
                }
              break;
          
            case SDL_SCANCODE_D:
                if (direction != LEFT && last_key_down != SDL_SCANCODE_D) {
                  last_key_down = SDL_SCANCODE_D;
                  direction = RIGHT;
                  if (snake_game_logic(&snake, direction) == 1) {
                    reset_game(&snake);
                    is_game_started = false;
                  }
                }
              break;
          
            case SDL_SCANCODE_A:
              if (direction != RIGHT && last_key_down != SDL_SCANCODE_A) {
                  last_key_down = SDL_SCANCODE_A;
                  direction = LEFT;
                  if (snake_game_logic(&snake, direction) == 1) {
                    reset_game(&snake);
                    is_game_started = false;
                  }
                }
              break;
          
            default:
              break;
          }

        }

      }

    }

    snake_rendering(&snake);

    update_framebuffer(renderer, texture);
  }

  cleanup(window, renderer, texture);
  return;
}
