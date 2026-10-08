#ifndef ___PLATFORM_HPP___
#define ___PLATFORM_HPP___


#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_log.h>
#include <spirv_cross/spirv_common.hpp>


#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"


#include "0_core/core.hpp"

namespace platform
{
    void Initialize(const glm::ivec2 windowSize,const char* windowTitle);

    bool ShouldClose();





    SDL_Window* GetWindow();
}

#endif
