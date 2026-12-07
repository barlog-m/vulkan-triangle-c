#include "window.h"

//#include <dlfcn.h>

#include <SDL3/SDL.h>
#include "SDL3/SDL_init.h"

#include "alloc.h"
#include "assert.h"

Window* window_init()
{
    ASSERT_SDL(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS));

    // Diagnostic only: keep the NVIDIA ICD mapped for LSan symbolization.
    // ASSERT(dlopen("libGLX_nvidia.so.0", RTLD_NOW | RTLD_LOCAL) != nullptr);

    constexpr Uint32 window_flags = SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE;
    SDL_Window* window = SDL_CreateWindow("Vulkan Triangle", 1920, 1080, window_flags);

    ASSERT_SDL(window != nullptr);

    Window* self = xmalloc(sizeof(Window));
    self->sdl_window = window;

    window_update_size(self);

    return self;
}

void window_fini(Window* self)
{
    SDL_DestroyWindow(self->sdl_window);
    free(self);
}

void window_update_size(Window* self)
{
    int width = 0;
    int height = 0;
    SDL_GetWindowSizeInPixels(self->sdl_window, &width, &height);
    self->width = (uint32_t)width;
    self->height = (uint32_t)height;
}

bool window_is_zero_size(const Window* self)
{
    return self->width == 0 || self->height == 0;
}
