#include <stdbool.h>

#include "config.h"
#include "graphics.h"
#include "snake.h"

#include <SDL3/SDL.h>

bool run;
bool has_game_started;

int direction;
int last_direction;

void loop(void) {
  int init_failed = initialize_sdl();
  if (init_failed)
    return;

  Snake snake = init_snake();

  run = true;
  has_game_started = false;
  direction = random_int(1, 4);
  last_direction = direction;

  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    if (has_game_started) {
      snake_game_logic(&snake, direction);
    }

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
        has_game_started = false;
      } else if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.scancode == SDL_SCANCODE_SPACE) {
          has_game_started = true;
        } 
        else if (has_game_started && event.type == SDL_EVENT_KEY_DOWN) {
            // Problem with longer key press the snake goooooooooooooooooooooeeeeeeeeeeeeeeeeeeeeeeeeeesssssssssssssss
          switch (event.key.scancode) {
          case SDL_SCANCODE_W:
            if (last_direction != DOWN) {
                direction = UP;
                last_direction = UP;
                snake_game_logic(&snake, direction);
            }
            break;

          case SDL_SCANCODE_S:
            if (last_direction != UP) {
                direction = DOWN;
                last_direction = DOWN;
                snake_game_logic(&snake, direction);
            }
            break;

          case SDL_SCANCODE_D:
            if (last_direction != LEFT) {
                direction = RIGHT;
                last_direction = RIGHT;
                snake_game_logic(&snake, direction);
            }
            break;

          case SDL_SCANCODE_A:
            if (last_direction != RIGHT) {
                direction = LEFT;
                last_direction = LEFT;
                snake_game_logic(&snake, direction);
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
