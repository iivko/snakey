#include <stdbool.h>

#include "config.h"
#include "loop.h"
#include "graphics.h"
#include "snake.h"
#include "q_learning.h"

#include <SDL3/SDL.h>

bool run;
bool is_game_started;

bool is_ai;

int direction;
int next_direction;

int last_key_down;

Uint64 last_move_time;

Apple food;
Uint64 last_spawn_food;

void loop(void) {
  int init_failed = initialize_sdl();
  if (init_failed)
    return;

  Snake snake = init_snake();

  run = true;
  is_game_started = false;
  direction = random_int(1, 4);
  last_move_time = SDL_GetTicks();
  last_spawn_food = SDL_GetTicks();
  

  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    // spawn food
    Uint64 current_time = SDL_GetTicks();
    if (current_time - last_spawn_food >= 3000) {
      if (!food.is_spawned) {
        food = spawn_food();
        last_spawn_food = current_time;
      }
    }

    if (is_game_started && SDL_GetTicks() - last_move_time >= MOVE_INTERVAL_MS) {
      if (is_ai) {
        int died = q_learning(&snake, &direction, &food);
        if (died == 1) {
          reset_game(&snake);
          direction = random_int(1, 4);
        }
      }
      else {
        if (next_direction != direction) {
          direction = next_direction;
        }

        if (snake_game_logic(&snake, direction, &food) == 1) {
          reset_game(&snake);
          is_game_started = false;
          direction = random_int(1, 4);
        }
      }
      last_move_time = SDL_GetTicks();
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

        if (event.key.scancode == SDL_SCANCODE_M) {
          if (is_ai) {
            is_ai = false;
            SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Player mode is activated");
            continue;
          }

          is_ai = true;
          SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "AI mode activated");
        }

        if (event.key.scancode == SDL_SCANCODE_SPACE) {
          if (is_game_started) {
            is_game_started = false;
            last_key_down = SDL_SCANCODE_SPACE;
            break;
          }
          is_game_started = true;
          last_key_down = SDL_SCANCODE_SPACE;
        }
        else if (is_game_started) {

            switch (event.key.scancode) {
            case SDL_SCANCODE_W:
              if (direction != DOWN && last_key_down != SDL_SCANCODE_W) {
                  last_key_down = SDL_SCANCODE_W;
                  next_direction = UP;
                }
              break;
          
            case SDL_SCANCODE_S:
              if (direction != UP && last_key_down != SDL_SCANCODE_S) {
                  last_key_down = SDL_SCANCODE_S;
                  next_direction = DOWN;
                }
              break;
          
            case SDL_SCANCODE_D:
                if (direction != LEFT && last_key_down != SDL_SCANCODE_D) {
                  last_key_down = SDL_SCANCODE_D;
                  next_direction = RIGHT;
                }
              break;
          
            case SDL_SCANCODE_A:
              if (direction != RIGHT && last_key_down != SDL_SCANCODE_A) {
                  last_key_down = SDL_SCANCODE_A;
                  next_direction = LEFT;
                }
              break;
          
            default:
              break;
          }

        }

      }

    }

    snake_rendering(&snake);
    if (food.is_spawned) {
      apple_rendering(&food);
    }

    update_framebuffer(renderer, texture);
  }

  cleanup(window, renderer, texture);
  return;
}
