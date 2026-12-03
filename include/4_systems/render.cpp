#ifndef ___RENDER_HPP___
#define ___RENDER_HPP___

#include "0_core/core.hpp"
#include "1_platform/platform.hpp"
#include "2_render/ui.hpp"
#include "imgui_internal.h"
#include <SDL3/SDL_gpu.h>

#include <SDL3/SDL_gpu.h>
#include <vector>
#include <string>

// Render class

/* NOTE: SDL3 and ImGui
 * GPU resource only
 * */
namespace render
{
    struct Mesh
    {
        SDL_GPUBuffer *vertex = NULL;
        SDL_GPUBuffer *index = NULL;
        unsigned int indexCount = 0;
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

    struct Data
    {

    };

    SDL_GPUDevice* GetDevice();

    void Initialize();   // initialize SDL3 GPU device

    glm::ivec2 GetRenderTexture_ColorSize(const core::Handle<core::RenderTexture_Color> &handle);

    void Release_RenderTexture(const core::Handle<core::RenderTexture_Color> &handle);
    void RecreateRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle,const glm::ivec2 size,const glm::vec4 color);

    // render texture
    core::Handle<core::RenderTexture_Color> CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 color = glm::vec4(0.0f, 0.0f, 0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> CreateRenderTexture_Depth(const glm::vec2 &size);
    core::Handle<core::RenderTexture_Shadow>  CreateRenderTexture_Shadow(const float size);

    SDL_GPUTexture const* GetRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle);

    // pipeline
    core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader);

    // shader
    core::Handle<core::Shader> CreateShader(const std::string &source);

    //VRAM upload
    void Upload(const std::vector<core::Mesh> &meshs);


    SDL_GPUGraphicsPipeline const* GetPipeline(const core::Handle<core::Pipeline> &handle);

    class CommandBuffer
    {
    public:
        CommandBuffer() = default;


        static void RenderWindow(const core::Handle<core::RenderTexture_Color> &renderColor);

        void Begin_UI();
        void Begin();
        void Clear(const core::Handle<core::RenderTexture_Color> &renderColor,const core::Handle<core::RenderTexture_Depth> &renderDepth,const core::Handle<core::Pipeline> &pipeline);

        void Record(const core::Handle<core::Model> &model,const core::Material &material);
        void Record_UI();
        void Submit();





        SDL_GPUCommandBuffer const* GetBuffer() const
        {
            return buffer;
        }
    private:

        SDL_GPURenderPass* renderPass = NULL;
        SDL_GPUCommandBuffer *buffer = NULL;
    };




    class Swapchain
    {
    public:
        static void Clear();
        static void Present();


    private:

    };

    void Release();

}

#endif
