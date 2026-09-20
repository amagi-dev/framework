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
#include <spirv_cross/spirv.hpp>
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



SDL_GPUDevice *const GetDevice();
SDL_Window *const GetWindow();


glm::vec3 GetRadianToVector(const glm::vec2 radian);


struct Ray
{
    glm::vec3 origin = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 direction = glm::vec3(0.0f, 0.0f, 0.0f);  // distance vector
};

class Camera
{
public:
    glm::mat4 projection = glm::mat4(0.0f); // Projection matrix
    glm::mat4 view = glm::mat4(0.0f);       // View matrix
    glm::vec3 position = glm::vec3(0.0f, 0.0f,0.0f);
    float aspectRatio = 16.0f / 9.0f; // width / height
    float fov = glm::radians(90.0f);
    glm::vec3 targetPosition = glm::vec3(0.0f, 0.0f, 1.0f);



    enum class Type
    {
        Perspective,
        Orthographic
    };

    const Type type = Type::Perspective;

    Camera(const glm::vec3 &position,const glm::vec3 &targetPosition)
    {
        this->position = position;
        this->targetPosition = targetPosition;

        projection = glm::perspective(glm::radians(90.0f),aspectRatio,0.1f,1000.0f);
        view = glm::lookAt(position,targetPosition,glm::vec3(0.0f, 1.0f, 0.0f));
    }

    glm::vec3 getForwardVector() const
    {
        glm::vec3 forward = glm::normalize(targetPosition - position);
        // glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
        // glm::vec3 right   = glm::normalize(glm::cross(forward, worldUp));
        // glm::vec3 up      = glm::normalize(glm::cross(right, forward));

        return forward;
    }

    Ray getVectorFromScreen(const glm::vec2 &mousePosition)
    {
        glm::ivec2 windowSize;
        glm::vec2 ndc;
        SDL_GetWindowSizeInPixels(GetWindow(),&windowSize.x,&windowSize.y);
        ndc.x = (2.0f * mousePosition.x) / windowSize.x  - 1.0f;
        ndc.y = 1.0f - (2.0f * mousePosition.y) / windowSize.y;  // Y反転


        glm::vec4 viewport(0, 0, windowSize.x, windowSize.y);

        // ニアプレーン上の点（winZ = 0.0）
        // glm::vec3 nearPoint = glm::unProject(
        //     glm::vec3(mousePosition.x, windowSize.y - mousePosition.y, 0.0f),  // Y反転に注意
        //     view, projection,viewport
        // );

        // ファープレーン上の点（winZ = 1.0）
        glm::vec3 farPoint = glm::unProject(
            glm::vec3(mousePosition.x,windowSize.y - mousePosition.y,1.0f),
            view,projection,viewport
        );

        glm::vec3 origin = glm::vec3(glm::inverse(view)[3]);    // Camera position
        glm::vec3 rayDirection = glm::normalize(farPoint - origin);

        return Ray{origin,rayDirection};
    }

    const glm::mat4 getViewProjection()
    {

        view = glm::lookAt(position,targetPosition,glm::vec3(0.0f, 1.0f, 0.0f));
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
    void Record(const ModelHandle &model);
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

struct UniformBuffer
{
    void* data = NULL;
    size_t size = 0;
};

void SetVertexUniform(const ModelHandle &model,const void* data,const size_t &size);
void SetFragmentUniform(const ModelHandle &model,const void* data,const size_t &size);

glm::mat4 GetModelMatrix_Normal(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale);
// glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale);

Handle<Shader> LoadShader(const char* path);
Handle<Model> LoadModel(const char* path);
Handle<Pipeline> CreatePipeline(const Handle<Shader> &handle,const uint32_t &state);
void UploadModel(const Handle<Model> &handle);
void Init(const glm::ivec2 windowSize,const char* windowTitle);
bool ShouldClose();
void Close();

#endif
