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

struct Shader;
struct Pipeline;
struct Model;
struct FrameTexture;

template <typename type>
struct Handle
{
    explicit Handle(const uint32_t &handle)
    {
        id = handle;
    };

    Handle()
    {
        id = 0;
    };


    uint32_t id;
};

using ShaderHandle = Handle<Shader>;
using ModelHandle = Handle<Model>;
using PipelineHandle = Handle<Pipeline>;
using FrameTextureHandle = Handle<FrameTexture>;

class CommandBuffer
{
public:

    enum class RenderType
    {
        Shadow,
        Default,
        AlphaBlend
    };

    CommandBuffer(const PipelineHandle &handle,const FrameTextureHandle &renderTextureHandle);

    void Clear();


    void Begin();
    void Record(const ModelHandle &model);
    void End();

    void Submit();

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

    SDL_GPURenderPass* renderPass = NULL;
    SDL_GPUGraphicsPipeline *pipeline = NULL;
    SDL_GPUDepthStencilState depthStencilState = { };

    FrameTextureHandle renderHandle;

    bool valid = false;
};

struct PipelineInfo
{
    enum class Cull
    {
        None,
        Front,
        Back,
    };

    bool canWriteDepth = true;


    Cull cull = Cull::Back;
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

Handle<Pipeline> CreatePipeline_Shadow(const Handle<Shader> &handle);
//Handle<Pipeline> CreatePipeline(const Handle<Shader> &handle);

Handle<FrameTexture> CreateRenderTextureHandle();

void UploadModel(const Handle<Model> &handle);
void Init(const glm::ivec2 windowSize,const char* windowTitle);
bool ShouldClose();
void Close();

#endif
