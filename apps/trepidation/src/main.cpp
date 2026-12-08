//! This module implements the entry point to the Trepidation simulator

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <ulog.h>

import gbox.runtime;
import gbox.core;

int32_t main(int32_t argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        ulog_error("Failed to initialize window subsystem. Reason: %d", SDL_GetError());
        return 1;
    }

    const char *title = "trepidation";
    const int32_t width = 1080;
    const int32_t height = 720;
    const SDL_WindowFlags flags = 0;
    auto *window = SDL_CreateWindow(title, width, height, flags);

    if (window == nullptr) {
        ulog_error("Failed to create window. Reason: %d", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == nullptr) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
