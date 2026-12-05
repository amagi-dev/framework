#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

#include "0_core/core.hpp"
#include "imgui.h"

#include <SDL3/SDL_gpu.h>
#include <vector>
#include <string>

/* NOTE:
 * CPU resource only
 * */
namespace resource
{

    struct RenderTexture;
    void SetRenderTexture(RenderTexture &texture);
}

#endif


