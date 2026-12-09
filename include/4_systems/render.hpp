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

    const SDL_GPUDevice* GetDevice();       // get device
    void Initialize();                      // initialize SDL3 GPU device

    // create render texture
    resource::RenderTexture_Handle CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 &color = glm::vec4(0.0f, 0.0f, 0.0f,1.0f));
    resource::RenderTexture_Handle CreateRenderTexture_Depth(const glm::vec2 &size);
    resource::RenderTexture_Handle CreateRenderTexture_Shadow(const float size);
    void Release_RenderTexture(resource::RenderTexture_Handle &handle); // release RenderTexture

    // load mesh
    resource::Mesh_Handle LoadMesh(const char* const path);
    void Release_Mesh(resource::Mesh_Handle &handle);

    /* INFO: load image */
    resource::Image_Handle LoadImage(const char* const path);
    void Release_Image(resource::Image_Handle &handle);

    /* INFO: load Texture2D */
    resource::Texture2D_Handle LoadTexture2D(const char* const path);
    void Release_Image(resource::Texture2D_Handle &handle);


    /* INFO: Upload to VRAM */
    resource::Texture2D_Handle UploadImage(resource::Image_Handle &handle);
    resource::MeshBuffer_Handle Upload_Mesh(resource::Mesh_Handle &handle);


    /* INFO: Shader about */
    resource::Shader_Handle LoadShader(const char* const path,resource::StageType stage);
    resource::Pipeline_Handle CreatePipeline(resource::Shader_Handle vertex,resource::Shader_Handle fragment,const bool isWriteColor,const bool isWriteDepth,const resource::CullMode cull);

    class CommandBuffer
    {
    public:

        CommandBuffer(resource::RenderTexture_Handle color,resource::RenderTexture_Handle depth,const glm::ivec3 clearColor);


        void Record(resource::MeshBuffer_Handle mesh,resource::Pipeline_Handle pipeline);


        void Begin_UI();
        void Begin();

        void Record_UI();
        void Submit();




    private:

        SDL_GPURenderPass* renderPass = NULL;
        SDL_GPUCommandBuffer *command = NULL;
    };

    //
    //

    class Swapchain
    {
    public:
        static void Clear();
        static void Present();


    private:

    };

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
