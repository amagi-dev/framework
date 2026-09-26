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
    struct MeshBuffer
    {
        SDL_GPUBuffer *vertex = NULL;
        SDL_GPUBuffer *index = NULL;

        core::UniformBuffer uniform = { };
    };


    struct PassInfo
    {
        glm::vec3 clearColor = glm::vec3(0.0f, 0.0f, 0.0f);
        float clearDepth = 1.0f;

        enum class Type
        {
            Color,
            Depth,

            None,
        };
    };

    enum class ShaderStage
    {
        Vertex,
        Fragment,
    };

    enum class RenderTextureType
    {
        Color,
        Depth,
    };

    struct RenderTexture_Color
    {
        SDL_GPUTexture *texture = NULL;
        SDL_GPUColorTargetInfo info = { };
        glm::vec2 size = glm::vec2(0.0f, 0.0f);
        glm::vec4 clearColor = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    };

    struct RenderTexture_Depth
    {
        SDL_GPUTexture *texture = NULL;
        SDL_GPUDepthStencilTargetInfo info = { };
        glm::vec2 size = glm::vec2(0.0f, 0.0f);
        float clearDepth = 1.0f;
    };

    struct RenderTexture_Shadow
    {
        SDL_GPUTexture *texture = NULL;
        SDL_GPUDepthStencilTargetInfo info = { };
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
    handle CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 color = glm::vec4(0.0f, 0.0f, 0.0f,1.0f));
    handle CreateRenderTexture_Depth(const glm::vec2 &size);
    handle CreateRenderTexture_Shadow(const float size);

    // pipeline
    handle CreatePipeline(const handle &shader,const bool canWriteColor,const bool canWriteDepth,const core::Culling cull);

    // shader
    handle CreateShader(const std::string &source);

    // shader compile
    SDL_GPUShader *const CompileShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const ShaderStage stage);

    //VRAM upload
    void Upload(const std::vector<core::Mesh> &meshs);

    // uniform buffer
    void SetUniformBuffer(const handle &model,const core::UniformBuffer &buffer);

    class CommandBuffer
    {
    public:
        CommandBuffer();

    };

    class RenderScene
    {
    public:
        RenderScene() = default;

        virtual void Add(core::RenderData &data) = 0;

        void setRenderTexture(const handle &renderColor,const handle &renderDepth,const handle &pipeline);

        void Clear();
        void Submit();
    protected:
        RenderTexture_Color color;
        RenderTexture_Depth depth;
        Pipeline pipeline;
        SDL_GPURenderPass *renderPass = NULL;

        std::vector<core::RenderData> renderDatas;
    };
}

#endif
