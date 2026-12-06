#ifndef ___RESOURCE_HPP___
#define ___RESOURCE_HPP___

#include "0_core/core.hpp"
#include "imgui.h"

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
    struct RenderTexture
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

    using RenderTexture_Handle = core::Handle<RenderTexture>;
    RenderTexture_Handle SetRenderTexture(RenderTexture &texture);
    RenderTexture* GetRenderTexture(RenderTexture_Handle &handle);




    /* INFO: Mesh  */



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

        std::string path;
        unsigned int generation = 0;
    };


    using Mesh_Handle = core::Handle<Mesh>;
    Mesh_Handle SetMesh(Mesh &mesh);
    Mesh* GetMesh(Mesh_Handle &handle);


    /* INFO: Texture  */








}
#endif


