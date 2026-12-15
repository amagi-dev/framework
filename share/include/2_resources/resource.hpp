#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

#include "0_core/core.hpp"

#include <SDL3/SDL_gpu.h>
#include <vector>
#include <string>

/* NOTE:
 * CPU resource only
 * */
namespace resource
{

    /* INFO: RenderTexture  */

    // texture
    struct RenderTextureData
    {
        // format
        enum class Format
        {
            Color,
            Depth,
            Shadow,

            None,
        };

        SDL_GPUTexture* pointer = NULL;
        Format format = Format::None;
        glm::ivec2 size = glm::ivec2(0,0);
        unsigned int channels = 0;


        unsigned int generation = 0;
    };

    using RenderTexture_Handle = core::Handle<RenderTextureData>;
    RenderTexture_Handle SetRenderTexture(RenderTextureData &texture);
    const RenderTextureData* const GetRenderTexture(const RenderTexture_Handle &handle);




    /* INFO: Mesh  */

    // vertex
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
    };

    // mesh
    struct MeshData
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        std::string path;
        unsigned int generation = 0;
    };


    using Mesh_Handle = core::Handle<MeshData>;
    Mesh_Handle SetMesh(MeshData &mesh);
    const MeshData* const GetMesh(Mesh_Handle &handle);


    /* INFO: Mesh in VRAM  */
    struct MeshBufferData
    {
        SDL_GPUBuffer *vertex = NULL;
        SDL_GPUBuffer *index = NULL;

        unsigned int vertexCount = 0;
        unsigned int indexCount = 0;

        SDL_GPUBufferBinding vertexInfo = { };
        SDL_GPUBufferBinding indexInfo = { };

        unsigned int generation = 0;
    };

    using MeshBuffer_Handle = core::Handle<MeshBufferData>;
    MeshBuffer_Handle SetMeshBuffer(MeshBufferData &mesh);
    MeshBufferData* GetMeshBuffer(MeshBuffer_Handle &handle);






    /* INFO: Image  */

    struct Image
    {
        SDL_Surface* pointer = NULL;
        glm::ivec2 size = glm::ivec2(0,0);
        unsigned int channels = 0;

        unsigned int bytes = 0;
        unsigned int generation = 0;
    };

    using Image_Handle = core::Handle<Image>;
    Image_Handle SetImage(Image &image);
    const Image* const GetImage(Image_Handle &image);

    /* INFO: Texture2D for VRAM */
    struct Texture2D
    {
        SDL_GPUTexture* pointer = NULL;
        glm::ivec2 size = glm::ivec2(0,0);
        unsigned int channels = 0;

        unsigned int bytes = 0;
        unsigned int generation = 0;
    };
    using Texture2D_Handle = core::Handle<Texture2D>;
    Texture2D_Handle SetTexture2D(Texture2D &texture);
    const Texture2D* const GetTexture2D(Texture2D_Handle &texture);

    /* INFO: Shader  */
    enum class StageType
    {
        Vertex,
        Fragment,

        None,
    };

    // Compiled data
    struct Shader
    {
        SDL_GPUShader* pointer = NULL;
        SDL_ShaderCross_GraphicsShaderMetadata medata = { };
        StageType stage = StageType::None;
        std::string path;
    };

    using Shader_Handle = core::Handle<Shader>;
    Shader_Handle SetShader(Shader &shader);
    const Shader* const GetShader(Shader_Handle &handle);


    /* INFO: Pipeline about  */

    enum class CullMode
    {
        Front,
        Back,
        None,
    };

    struct Pipeline
    {
        SDL_GPUGraphicsPipeline* pointer = NULL;
        CullMode cullMode = CullMode::Back;
        bool canDepthTest = true;
        bool canDepthWrite = true;
    };

    using Pipeline_Handle = core::Handle<Pipeline>;
    Pipeline_Handle SetPipeline(Pipeline &data);
    const Pipeline* const GetPipeline(const Pipeline_Handle &handle);

    /* INFO: mesh buffer about  */

    // uniform buffer
    struct UniformBuffer
    {
        void* vertexData = NULL;
        size_t vertexSize = 0;

        void* fragmentData = NULL;
        size_t fragmentSize = 0;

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

// using Shader     = Shader_Handle;
// using Pipeline   = Pipeline_Handle;
using Mesh       = Mesh_Handle;
// using MeshBuffer = MeshBuffer_Handle;
using RenderTex  = RenderTexture_Handle;
using Stage      = StageType;
using CullMode   = CullMode;
}

namespace res = resource; // alias for resource namespace

#endif


