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

    struct Model_Handle
    {
        const std::string path = NULL;
        const unsigned long id = 0;
        bool isUploadGPU = false;
    };

    struct Shader_Handle
    {
        const std::string path = NULL;
        const unsigned long id = 0;
    };

    struct Pipeline_Handle
    {
        const unsigned long id = 0;
    };

    struct RenderTexture_Handle
    {
        const unsigned long id = 0;
    };

    RenderTexture_Handle CreateRenderTexture(const glm::ivec2 &size,const RenderTextureType type);
    Pipeline_Handle CreatePipeline(const render::handle &shader,const render::PipelineInfo &info);

    Model_Handle LoadModel(const char* path);
    Shader_Handle LoadShader(const char* path);

    void Upload_VRAM(const Model_Handle &handle);
}

#endif


