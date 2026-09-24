#ifndef ___RENDER_HPP___
#define ___RENDER_HPP___

#include "1_platform/platform.hpp"

#include <vector>
#include <string>


/* NOTE: SDL3 and ImGui
 * GPU resource only
 * */
namespace render
{



    enum class Culling
    {
        Front,
        Back,
        None,
    };

    struct PipelineInfo
    {
        bool canWriteDepth = true;
        bool canWriteColor = true;
        Culling cull = Culling::Back;
    };

    struct PassInfo
    {
        glm::vec3 clearColor = glm::vec3(0.0f, 0.0f, 0.0f);
        float clearDepth = 1.0f;
    };

    enum class ShaderStage
    {
        Vertex,
        Fragment,
    };


    struct Shader
    {
        const SDL_GPUShader *fragment = NULL;
        const SDL_GPUShader *vertex = NULL;
    };

    struct Pipeline
    {
        const SDL_GPUGraphicsPipeline *program = NULL;
        const PipelineInfo info = { };
    };
    inline void Initialize();

    void CreatePass_Depth();
    void CreatePass_Color();

    size_t CreatePipeline(const Shader &shader,const PipelineInfo &info);
    size_t CreateShader(const std::string &source);

    SDL_GPUShader *const CompileShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const ShaderStage stage);


    static std::vector<Shader> shaders;
    static std::vector<Pipeline> pipelines;
    static std::vector<SDL_GPUSampler*> samplers;

    static SDL_GPUDevice* device = NULL;


}

#endif


