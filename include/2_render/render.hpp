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


    struct MeshBuffer
    {
        SDL_GPUBuffer *vertex = NULL;
        SDL_GPUBuffer *index = NULL;
    };

    using handle = unsigned long;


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
        const SDL_GPUShader *fragment = NULL;
        const SDL_GPUShader *vertex = NULL;
    };

    struct Pipeline
    {
        const SDL_GPUGraphicsPipeline *program = NULL;
        const PipelineInfo info = { };
    };


    void Initialize();   // initialize SDL3 GPU device

    //
    void Clear();



    // render texture
    handle CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 color = glm::vec4(0.0f, 0.0f, 0.0f,1.0f));
    handle CreateRenderTexture_Depth(const glm::vec2 &size);
    handle CreateRenderTexture_Shadow(const float size);

    // pipeline
    handle CreatePipeline(const handle &shader,const PipelineInfo &info);

    // shader
    handle CreateShader(const std::string &source);

    SDL_GPUShader *const CompileShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const ShaderStage stage);
    //VRAM upload
    void Upload_VRAM(const std::vector<core::Mesh> &meshs);

    static std::vector<RenderTexture_Color> renderTextureColor;
    static std::vector<RenderTexture_Depth> renderTextureDepth;
    static std::vector<RenderTexture_Shadow> renderTextureShadow;

    static std::vector<Shader> shaders;
    static std::vector<Pipeline> pipelines;

    static std::vector<MeshBuffer> meshBuffers;
    static std::vector<SDL_GPUSampler*> samplers;
    static SDL_GPUDevice* device = NULL;

}

#endif
