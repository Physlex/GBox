//! This module implements the entry point to the Trepidation simulator

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <ulog.h>

import gbox.runtime;
import gbox.core;

int32_t main(int32_t argc, char *argv[]) {
    ulog_trace("Hello World!");
    return 0;
}
