#ifndef ___RENDER_HPP___
#define ___RENDER_HPP___

#include "1_platform/platform.hpp"

#include <SDL3/SDL_gpu.h>
#include <vector>
#include <string>


/* NOTE: SDL3 and ImGui
 * GPU resource only
 * */
namespace render
{

    struct Mesh
    {
        SDL_GPUBuffer *vertex = NULL;
        SDL_GPUBuffer *index = NULL;
    };

    struct RenderTexture_Color
    {
        SDL_GPUTexture *texture = NULL;
        glm::vec2 size = glm::vec2(0.0f, 0.0f);
        glm::vec4 clearColor = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    };

    struct RenderTexture_Depth
    {
        SDL_GPUTexture *texture = NULL;
        glm::vec2 size = glm::vec2(0.0f, 0.0f);
        float clearDepth = 1.0f;
    };

    struct RenderTexture_Shadow
    {
        SDL_GPUTexture *texture = NULL;
        float size = 0.0f;
    };

    struct Shader
    {
        const SDL_GPUShader *vertex = NULL;
        const SDL_GPUShader *fragment = NULL;
    };

    struct Pipeline
    {
        SDL_GPUGraphicsPipeline *program = NULL;
    };


    void Initialize();   // initialize SDL3 GPU device

    // clear render texture
    void Clear(const handle &renderTexture,const handle &pipeline);
    void Submit();

    // render texture
    core::Handle<core::RenderTexture_Color> CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 color = glm::vec4(0.0f, 0.0f, 0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> CreateRenderTexture_Depth(const glm::vec2 &size);
    core::Handle<core::RenderTexture_Shadow>  CreateRenderTexture_Shadow(const float size);

    // pipeline
    core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader,const bool canWriteColor,const bool canWriteDepth,const core::Culling cull);

    // shader
    core::Handle<core::Shader> CreateShader(const std::string &source);

    // shader compile
    SDL_GPUShader *const CompileShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const core::ShaderStage stage);

    //VRAM upload
    void Upload(const std::vector<core::Mesh> &meshs);

    class Scene
    {
    public:

        void Clear(const core::Handle<core::RenderTexture_Color> *renderColor,const core::Handle<core::RenderTexture_Depth> *renderDepth,const core::Handle<core::Pipeline> &pipeline);
        void Submit();
    };

}

#endif
