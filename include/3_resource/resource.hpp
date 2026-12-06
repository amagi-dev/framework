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
    const RenderTexture* const GetRenderTexture(RenderTexture_Handle &handle);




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
    const Mesh* const GetMesh(Mesh_Handle &handle);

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

    struct Shader
    {

    };

    using Shader_Handle = core::Handle<Shader>;



}
#endif


