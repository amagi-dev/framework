#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

#include "0_core/core.hpp"
#include "2_render/render.hpp"
#include "2_render/ui.hpp"
#include "imgui.h"

#include <SDL3/SDL_gpu.h>
#include <vector>
#include <string>

/* NOTE:
 * CPU resource only
 * */
namespace resource
{
    enum class RenderTextureType
    {
        Color,
        Depth,
        Shadow,
    };

    core::Handle<core::RenderTexture_Color> CreateRenderTexture_Color(const glm::ivec2 size,const glm::vec3 color,const float alpha = 1.0f);
    core::Handle<core::RenderTexture_Depth> CreateRenderTexture_Depth(const glm::ivec2 size);

    core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader);

    core::Handle<core::Model> LoadModel(const char* path);
    core::Handle<core::Shader> LoadShader(const char* path);


    bool Resize_RenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle,const glm::ivec2 size);


    void Upload_VRAM(const core::Handle<core::Model> &handle);

    inline SDL_GPUTexture const* GetRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle)
    {
        return render::GetRenderTexture_Color(handle);
    }
}

#endif


