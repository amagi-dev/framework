#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___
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
#include "imgui_internal.h"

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


#include "Share.hpp"


namespace resource
{

    // cbuffer
    struct Uniform
    {
        void* data = NULL;
        size_t size = 0;
    };

    struct VertexAttribute
    {
        float position[3] = {0.0f, 0.0f, 0.0f};
        float normal[3] = {0.0f, 0.0f, 0.0f};
        float texcoord[2] = {0.0f, 0.0f};
    };

    struct Mesh
    {
        std::vector<VertexAttribute> vertices = {};
        std::vector<uint32_t> indices = {};
        unsigned int drawIndexCount = 0;
        SDL_GPUBuffer* vertexBuffer = nullptr;
        SDL_GPUBuffer* indexBuffer = nullptr;
        Uniform vertexData = {};
        Uniform fragmentData = {};
    };

    struct Pipeline
    {
        SDL_GPUGraphicsPipeline *program = NULL;
    };

    struct RenderPass
    {
        SDL_GPURenderPass *program = NULL;
    };

    struct Texture
    {
        SDL_GPUTextureSamplerBinding sampler = { };
        const std::string path = "";

        const int width = 0;
        const int height = 0;
        const int channels = 0;
    };

    struct Shader
    {
        SDL_GPUShader* const vertexProgram = nullptr;
        SDL_ShaderCross_GraphicsShaderMetadata const vertexMeta = { };

        SDL_GPUShader* const fragmentProgram = nullptr;
        SDL_ShaderCross_GraphicsShaderMetadata const fragmentMeta = { };

        const std::string path = { };
    };

    struct Model
    {
        std::string path = "";
        Mesh mesh = { };
        bool isUploaded = false; // push to GPU
        std::vector<Texture> textures = {};
    };

    struct RenderTexture
    {
        SDL_GPUTexture *const texture = NULL;
        glm::vec2 size = glm::vec2(0.0f, 0.0f);
    };


    static std::vector<Pipeline> pipelines;
    static std::vector<Shader> shaders;
    static std::vector<Texture> textures;
    static std::vector<Model> models;
    static std::vector<RenderTexture> renderDepths;
    static std::vector<RenderTexture> renderColors;
    static std::vector<RenderTexture> renderShadows;


    const Pipeline* GetPipeline(const Handle<resource_tag::Pipeline> &handle);
    Model *const GetModel(const Handle<resource_tag::Model> &handle);
    Shader *const GetShader(const Handle<resource_tag::Shader> &handle);
    RenderTexture *const GetRenderTexture(Handle<resource_tag::RenderTexture> &type);



    Shader LoadShader(const char* path);
    Model LoadModel(const char* path);

    Pipeline CreatePipeline(const Shader &handle,const PipelineInfo &info);
    RenderPass CreateRenderPass(const RenderPass &handle);


    void BuildMesh(resource::Mesh *const mesh_out,const aiMesh& mesh);
    void LoadMeshFromNode_Recursive(Mesh *const mesh_out,const aiScene &scene,const aiNode &node);

}

#endif
