#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "config.h"
#include "snake.h"

#include <SDL3/SDL.h>


extern SDL_Window   *window;
extern SDL_Renderer *renderer;
extern SDL_Texture  *texture;

extern uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

int initialize_sdl(void);
void rendering(uint32_t color);
void update_framebuffer(SDL_Renderer *rnd, SDL_Texture *ter);
void cleanup(SDL_Window *win, SDL_Renderer *rnd, SDL_Texture *ter);
void snake_rendering(const Snake *s);
void apple_rendering(const Apple *apple);

#endif
