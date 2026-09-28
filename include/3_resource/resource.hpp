#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

#include "0_core/core.hpp"
#include "2_render/render.hpp"
#include "imgui.h"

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

    RenderTexture_Handle CreateRenderTexture(const glm::ivec2 &size,const RenderTextureType type);

    core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader,const core::PipelineInfo &info);

    core::Handle<core::Model> LoadModel(const char* path);
    core::Handle<core::Shader> LoadShader(const char* path);

    void Upload_VRAM(const core::Handle<core::Model> &handle);
}

#endif


