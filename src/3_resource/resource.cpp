#include "3_resource/resource.hpp"
#include "0_core/core.hpp"
#include <SDL3/SDL_log.h>

namespace resource
{
    static std::vector<RenderTexture> renderTextures = { };
    static std::vector<Mesh> meshes = { };

    /* INFO: RenderTexture */

    // set data
    RenderTexture_Handle SetRenderTexture(RenderTexture &texture)
    {


        renderTextures.push_back(texture);
        return RenderTexture_Handle{(unsigned int)(renderTextures.size() - 1),0};
    }

    // get data pointer
    RenderTexture* GetRenderTexture(RenderTexture_Handle &handle)
    {
        return &renderTextures.at(handle.index);
    };

    /* INFO: Mesh */


    // set data
    Mesh_Handle SetMesh(Mesh &mesh)
    {
        meshes.push_back(std::move(mesh));
        return Mesh_Handle{(unsigned int)(meshes.size() - 1),0};
    }

    Mesh* GetMesh(Mesh_Handle &handle)
    {
        return &meshes.at(handle.index);
    };


    // struct Model
    // {
    //     const std::string path = NULL;
    //     std::vector<core::Mesh> mesh = { };
    //     bool isUploadGPU = false;
    // };
    //
    // std::vector<Model> models = { };
    //
    // void LoadMeshFromNode_Recursive(std::vector<core::Mesh> *const mesh_out,const aiScene &scene,const aiNode &node);
    // void BuldMesh(core::Mesh *const mesh_out,const aiMesh& mesh);
    // void LoadFile(std::string *source_out,const char* path);
    //
    // core::Handle<core::Model> LoadModel(const char* path);
    // core::Handle<core::Shader> LoadShader(const char* path);
    // //
    // // core::Handle<core::Shader> LoadShader(const char* path)
    // // {
    // //     std::string source;
    // //     LoadFile(&source,path);
    // //
    // //     return render::CreateShader(source);
    // // }
    // //
    // // // Resize render texture color
    // // bool Resize_RenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle,const glm::ivec2 size)
    // // {
    // //     glm::ivec2 originalSize = render::GetRenderTexture_ColorSize(handle);
    // //
    // //     if( (originalSize.x == size.x) && (originalSize.y == size.y))
    // //     {
    // //         return false;
    // //     }
    // //
    // //     // std::cout<<size.x<<","<<size.y<<std::endl;
    // //     render::Release_RenderTexture(handle);
    // //     render::RecreateRenderTexture_Color(handle,size,glm::vec4(0.0f,0.0f,0.0f,1.0f));
    // //
    // //     return true;
    // // }
    // //
    // //
    // // core::Handle<core::RenderTexture_Color> CreateRenderTexture_Color(const glm::ivec2 size,const glm::vec3 color,const float alpha)
    // // {
    // //     return render::CreateRenderTexture_Color(glm::vec2(size.x,size.y),glm::vec4(color.x,color.y,color.z,alpha));
    // // }
    // //
    // //
    // // core::Handle<core::RenderTexture_Depth> CreateRenderTexture_Depth(const glm::ivec2 size)
    // // {
    // //     return render::CreateRenderTexture_Depth(glm::vec2(size.x,size.y));
    // // }
    // //
    //
    //
    // // // Upload model data to GPU VRAM
    // // // INFO: Only if it has not been uploaded to VRAM
    // // void Upload_VRAM(const core::Handle<core::Model> &handle)
    // // {
    // //     if(handle.getId() >= models.size())
    // //     {
    // //         SDL_LogDebug(SDL_LOG_CATEGORY_INPUT,"Invalid model handle: ");
    // //         return;
    // //     }
    // //
    // //     if(models.at(handle.getId()).isUploadGPU == true)
    // //     {
    // //         SDL_LogDebug(SDL_LOG_CATEGORY_GPU,"This model is already uploaded to GPU: ");
    // //         return;
    // //     }
    // //
    // //     render::Upload(models.at(handle.getId()).mesh);
    // //     models.at(handle.getId()).isUploadGPU = true;
    // // }
    // //
    // //

}
