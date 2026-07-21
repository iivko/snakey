#include <stdbool.h>
#include <stdio.h>

#include "config.h"
#include "loop.h"
#include "graphics.h"
#include "snake.h"
#include "q_learning.h"

#include <SDL3/SDL.h>

bool run;
bool is_game_started;

bool is_ai;
bool turbo; // AI only: simulate thousands of steps per rendered frame

int direction;
int next_direction;

Uint64 last_move_time;

Apple food;

int last_episode_score;
int best_score;

// One place for "the snake died, set up the next round" — used by both the
// AI (which keeps playing) and the human path (which waits for Space).
static void start_new_episode(Snake *snake) {
  reset_game(snake, &direction);
  next_direction = direction;
  food = spawn_food(snake);
}

static void update_title(const Snake *snake) {
  char title[128];

  if (is_ai) {
    snprintf(title, sizeof(title),
             "AI Snake%s — ep %d | score %d | last %d | best %d | eps %.3f",
             turbo ? " [TURBO]" : "", q_episodes, snake->score,
             last_episode_score, best_score, exploration_prob);
  } else {
    snprintf(title, sizeof(title), "Snake — score %d | best %d",
             snake->score, best_score);
  }

  SDL_SetWindowTitle(window, title);
}

void loop(void) {
  int init_failed = initialize_sdl();
  if (init_failed)
    return;

  Snake snake = init_snake(&direction);
  next_direction = direction;
  food = spawn_food(&snake);

  run = true;
  is_game_started = false;
  last_move_time = SDL_GetTicks();

  if (load_q_table(QTABLE_PATH)) {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                "Loaded %s — %d episodes trained, eps %.3f", QTABLE_PATH,
                q_episodes, exploration_prob);
  }

  Uint64 last_title_time = 0;

  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    Uint64 now = SDL_GetTicks();

    if (is_game_started) {
      if (is_ai) {
        // Turbo runs a big batch of simulated steps per frame; normal AI
        // mode takes one step per MOVE_INTERVAL_MS so you can watch it.
        int steps = turbo ? TURBO_STEPS_PER_FRAME
                          : (now - last_move_time >= MOVE_INTERVAL_MS ? 1 : 0);

        for (int i = 0; i < steps; i++) {
          if (q_learning(&snake, &direction, &food) == 1) {
            last_episode_score = snake.score;
            if (snake.score > best_score) {
              best_score = snake.score;
            }

            if (q_episodes % 1000 == 0) {
              SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION,
                          "episode %d | best %d | eps %.3f", q_episodes,
                          best_score, exploration_prob);
              save_q_table(QTABLE_PATH);
            }

            start_new_episode(&snake); // AI keeps training through deaths
          }
        }

        if (steps > 0) {
          last_move_time = now;
        }
      }
      else if (now - last_move_time >= MOVE_INTERVAL_MS) {
        direction = next_direction; // validated against 180° at key-press time

        if (snake_game_logic(&snake, direction, &food) == 1) {
          if (snake.score > best_score) {
            best_score = snake.score;
          }
          start_new_episode(&snake);
          is_game_started = false; // human gets a breather; Space restarts
        }
        last_move_time = now;
      }
    }

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
      }
      else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        switch (event.key.scancode) {
        case SDL_SCANCODE_M:
          is_ai = !is_ai;
          if (!is_ai) {
            turbo = false;
            // don't let a stale queued turn yank the snake around
            next_direction = direction;
          }
          SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "%s mode activated",
                      is_ai ? "AI" : "Player");
          break;

        case SDL_SCANCODE_T:
          if (is_ai) {
            turbo = !turbo;
            SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Turbo %s",
                        turbo ? "ON" : "OFF");
          }
          break;

        case SDL_SCANCODE_SPACE:
          is_game_started = !is_game_started;
          last_move_time = SDL_GetTicks(); // no instant catch-up step on resume
          break;

        default:
          break;
        }

        if (is_game_started && !is_ai) {
          switch (event.key.scancode) {
          case SDL_SCANCODE_W:
            if (direction != DOWN) next_direction = UP;
            break;

          case SDL_SCANCODE_S:
            if (direction != UP) next_direction = DOWN;
            break;

          case SDL_SCANCODE_D:
            if (direction != LEFT) next_direction = RIGHT;
            break;

          case SDL_SCANCODE_A:
            if (direction != RIGHT) next_direction = LEFT;
            break;

          default:
            break;
          }
        }
      }
    }

    if (now - last_title_time >= 250) {
      update_title(&snake);
      last_title_time = now;
    }

    snake_rendering(&snake);
    if (food.is_spawned) {
      apple_rendering(&food);
    }

    update_framebuffer(renderer, texture);
  }

  save_q_table(QTABLE_PATH);
  SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Saved %s (%d episodes trained)",
              QTABLE_PATH, q_episodes);

  cleanup(window, renderer, texture);
}
