#ifndef ___FRAMEWORK_HPP___
#define ___FRAMEWORK_HPP___
#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

#include <SDL3/SDL_timer.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_shadercross/SDL_shadercross.h>
#include <spirv_cross/spirv_hlsl.hpp>

#include "backends/imgui_impl_sdl3.h"

#include <assimp/Importer.hpp>
#include <assimp/light.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <filesystem>
#include <vector>
#include <system_error>
#include <assert.h>
#include <strings.h>
#include <string>
#include <vector>





float GetDeltaTime();
glm::vec3 GetRadianToVector(const glm::vec2 radian);

class Camera
{
public:
    glm::mat4 projection = glm::mat4(0.0f); // Projection matrix
    glm::mat4 view = glm::mat4(0.0f);       // View matrix
    glm::vec3 position = glm::vec3(0.0f, 0.0f,0.0f);
    float aspectRatio = 16.0f / 9.0f; // width / height
    float fov = glm::radians(90.0f);
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 1.0f);



    enum class Type
    {
        Perspective,
        Orthographic
    };

    const Type type = Type::Perspective;

    Camera(glm::vec3 position,glm::vec3 target)
    {
        this->position = position;
        this->target = target;

        projection = glm::perspective(glm::radians(90.0f),aspectRatio,0.1f,1000.0f);
        //projection[1][1] *= -1; // Flip Y for SDL3 gpu

        view = glm::lookAt(position,target,glm::vec3(0.0f, 1.0f, 0.0f));
    }


    const glm::mat4 getViewProjection()
    {

        view = glm::lookAt(position,target,glm::vec3(0.0f, 1.0f, 0.0f));
        return projection * view;
    }

    const glm::mat4 getView() const
    {
        return view;
    }

    const glm::mat4 getProjection() const
    {
        return projection;
    }
};

enum ShaderStage
{
    Vertex,
    Fragment

};

enum PipelineStateFlags : uint32_t
{
    None            = 0,

    // --- 1. 機能のON/OFF（独立して組み合わせ可能） ---
    DepthTest       = 1 << 0, // 0x01
    DepthWrite      = 1 << 1, // 0x02
    AlphaBlend      = 1 << 2, // 0x04

    // --- 2. カリング設定（ビット 3〜4 を使用） ---
    Cull_Back       = 1 << 3, // 0x08
    Cull_Front      = 1 << 4, // 0x10
    Cull_None       = 1 << 5, // 0x20
    Cull_Mask       = Cull_Back | Cull_Front | Cull_None, // クリア用

    // --- 3. 描画モード（ビット 6〜8 を使用） ---
    Draw_Triangle   = 1 << 6, // 0x40
    Draw_Line       = 1 << 7, // 0x80
    Draw_Point      = 1 << 8, // 0x100
    Draw_Mask       = Draw_Triangle | Draw_Line | Draw_Point // クリア用
};
struct Shader;
struct Pipeline;
struct Model;
template <typename type>
struct Handle
{
    explicit Handle(uint32_t handle) : id(handle) { }

    const uint32_t id;
};



using ShaderHandle = Handle<Shader>;
using ModelHandle = Handle<Model>;
using PipelineHandle = Handle<Pipeline>;

struct UniformBuffer
{
    void* data;
    size_t size;
};

struct ShaderUniform
{
    UniformBuffer vertex;
    UniformBuffer fragment;
};

class CommandBuffer
{
public:

    enum class RenderType
    {
        Shadow,
        Default,
        AlphaBlend
    };

    CommandBuffer(const PipelineHandle &handle,const RenderType &type);

    void Clear();


    void Begin();
    void Record(const ModelHandle &model,const UniformBuffer &vertexBuffer,const UniformBuffer &fragmentBuffer);
    void End();

    void Submit();
    const RenderType type;

    inline SDL_GPUGraphicsPipeline*const getPipeline() const
    {
        return pipeline;
    }

    inline SDL_GPUCommandBuffer* const getCommnadBuffer() const
    {
        return commandList;
    }

private:
    SDL_GPUCommandBuffer * commandList = NULL;
    SDL_GPUTexture* swapchainTexture = NULL;
    SDL_GPUTexture* depthTexture = NULL;
    SDL_GPURenderPass* renderPass = NULL;
    SDL_GPUGraphicsPipeline *pipeline = NULL;

    SDL_GPUDepthStencilState depthStencilState = { };

    bool valid = false;
};

int GetShaderVertexInput(const ShaderHandle &handle);

SDL_GPUDevice *const GetDevice();
SDL_Window *const GetWindow();

glm::mat4 GetModelMatrix_Normal(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale);
glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale);

Handle<Shader> LoadShader(const char* path);
Handle<Model> LoadModel(const char* path);
Handle<Pipeline> CreatePipeline(const Handle<Shader> &handle,const uint32_t &state);
void UploadModel(const Handle<Model> &handle);
void Init(const glm::ivec2 windowSize,const char* windowTitle);
bool ShouldClose();
void Close();

#endif
