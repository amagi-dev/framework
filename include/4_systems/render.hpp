#ifndef ___RENDER_HPP___
#define ___RENDER_HPP___

#include "0_core/core.hpp"
#include "1_platform/platform.hpp"
#include "3_resource/resource.hpp"
#include "./ui.hpp"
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

    // vertex
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
    };

    // mesh
    struct Mesh
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
    };

    struct UniformBuffer
    {
        void* vertexData = NULL;
        size_t vertexSize = 0;

        void* fragmentData = NULL;
        size_t fragmentSize = 0;

    };

    enum class Culling
    {
        Front,
        Back,
        None,
    };

    enum class ShaderStage
    {
        Vertex,
        Fragment,
    };

    struct UniformVertex
    {
        glm::mat4 modelMatrix;
        glm::mat4 viewProjection;
    };


    struct Model
    {
        SDL_GPUBuffer *vertex = NULL;
        SDL_GPUBuffer *index = NULL;
        unsigned int indexCount = 0;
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


    using RenderTexture_Handle = core::Handle<resource::RenderTexture>;

    SDL_GPUDevice* GetDevice();

    void Initialize();   // initialize SDL3 GPU device

    // glm::ivec2 GetRenderTexture_ColorSize(const core::Handle<core::RenderTexture_Color> &handle);

    // void Release_RenderTexture(const core::Handle<core::RenderTexture_Color> &handle);
    // void RecreateRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle,const glm::ivec2 size,const glm::vec4 color);

    // render texture
    core::Handle<resource::RenderTexture> CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 &color = glm::vec4(0.0f, 0.0f, 0.0f,1.0f));
    core::Handle<resource::RenderTexture> CreateRenderTexture_Depth(const glm::vec2 &size);
    core::Handle<resource::RenderTexture>  CreateRenderTexture_Shadow(const float size);
    //
    // SDL_GPUTexture const* GetRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle);
    //
    // // pipeline
    // core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader);
    //
    // // shader
    // core::Handle<core::Shader> CreateShader(const std::string &source);
    //
    // //VRAM upload
    // void Upload(const std::vector<core::Mesh> &meshs);
    //
    //
    // SDL_GPUGraphicsPipeline const* GetPipeline(const core::Handle<core::Pipeline> &handle);
    //
    // class CommandBuffer
    // {
    // public:
    //     CommandBuffer() = default;
    //
    //
    //     static void RenderWindow(const core::Handle<core::RenderTexture_Color> &renderColor);
    //
    //     void Begin_UI();
    //     void Begin();
    //     void Clear(const core::Handle<core::RenderTexture_Color> &renderColor,const core::Handle<core::RenderTexture_Depth> &renderDepth,const core::Handle<core::Pipeline> &pipeline);
    //
    //     void Record(const core::Handle<core::Model> &model,const core::Material &material);
    //     void Record_UI();
    //     void Submit();
    //
    //
    //
    //
    //
    //     SDL_GPUCommandBuffer const* GetBuffer() const
    //     {
    //         return buffer;
    //     }
    // private:
    //
    //     SDL_GPURenderPass* renderPass = NULL;
    //     SDL_GPUCommandBuffer *buffer = NULL;
    // };
    //
    //
    //
    //
    // class Swapchain
    // {
    // public:
    //     static void Clear();
    //     static void Present();
    //
    //
    // private:
    //
    // };
    //
    // void Release();
    //

    //core::Handle<core::RenderTexture_Color> CreateRenderTexture_Color(const glm::ivec2 size,const glm::vec3 color,const float alpha = 1.0f);
    // core::Handle<core::RenderTexture_Depth> CreateRenderTexture_Depth(const glm::ivec2 size);
    //
    // core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader);
    //
    // core::Handle<core::Model> LoadModel(const char* path);
    // core::Handle<core::Shader> LoadShader(const char* path);
    //
    // bool Resize_RenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle,const glm::ivec2 size);
    //
    //
    // void Upload_VRAM(const core::Handle<core::Model> &handle);
    // //
    // inline SDL_GPUTexture const* GetRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle)
    // {
    //     return render::GetRenderTexture_Color(handle);
    // }
}

#endif
