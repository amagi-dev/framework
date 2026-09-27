#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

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
    Pipeline_Handle CreatePipeline(const Shader_Handle &shader,const PipelineInfo &info);

    Model_Handle LoadModel(const char* path);
    Shader_Handle LoadShader(const char* path);

    void Upload_VRAM(const Model_Handle &handle);
}

#endif


