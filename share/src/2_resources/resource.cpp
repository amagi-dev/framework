#include "2_resources/resource.hpp"

#include "0_core/core.hpp"
#include <SDL3/SDL_log.h>

namespace resource
{

    /* INFO: RenderTexture */
    static std::vector<RenderTextureData> renderTextures = { };

    // set data
    RenderTexture_Handle SetRenderTexture(RenderTextureData &texture)
    {


        renderTextures.push_back(texture);
        return RenderTexture_Handle{(unsigned int)(renderTextures.size() - 1),0};
    }

    // get data pointer
    const RenderTextureData* const GetRenderTexture(const RenderTexture_Handle &handle)
    {
        return &renderTextures.at(handle.index);
    };

    /* INFO: Mesh */
    static std::vector<MeshData> meshes = { };

    // set
    Mesh_Handle SetMesh(MeshData &mesh)
    {
        meshes.push_back(std::move(mesh));
        return Mesh_Handle{(unsigned int)(meshes.size() - 1),0};
    }

    // get
    const MeshData* const GetMesh(Mesh_Handle &handle)
    {
        return &meshes.at(handle.index);
    };


    /* INFO: Mesh in VRAM */
    static std::vector<MeshBufferData> mesheBuffer = { };

    // set
    resource::MeshBuffer_Handle SetMeshBuffer(MeshBufferData &mesh)
    {
        mesheBuffer.push_back(std::move(mesh));
        return MeshBuffer_Handle{(unsigned int)(mesheBuffer.size() - 1),0};
    }

    MeshBufferData* GetMeshBuffer(MeshBuffer_Handle &handle)
    {
        return &mesheBuffer.at(handle.index);
    }



    /* INFO: Image */
    static std::vector<Image> images = { };

    // set data
    Image_Handle SetImage(Image &image)
    {
        int index = 0;
        for(auto &img : images)
        {
            if(img.pointer == NULL)
            {
                unsigned int generation = img.generation;

                img = std::move(image);
                return Image_Handle{(unsigned int)(index),generation};
            }

            index++;
        }

        images.push_back(std::move(image));
        return Image_Handle{(unsigned int)(images.size() - 1),0};

    }

    const Image* const GetImage(Image_Handle &image)
    {
        if(image.index >= images.size())
        {
            SDL_Log("GetImage(): Invalid image handle index: %u",image.index);
            SDL_Quit();
        }

        if(images.at(image.index).generation != image.generation)
        {
            SDL_Log("GetImage(): Invalid image handle generation: %u",image.generation);
            return NULL;
        }

        return &images.at(image.index);
    }


    /* INFO: Texture2D for VRAM */

    static std::vector<Texture2D> texture2ds = { };
    Texture2D_Handle SetTexture2D(Texture2D &texture)
    {
        texture2ds.push_back(std::move(texture));
        return Texture2D_Handle{(unsigned int)(texture2ds.size() - 1),0};
    }


    const Texture2D* const GetTexture2D(Texture2D_Handle &texture)
    {
        return &texture2ds.at(texture.index);
    }


    /* INFO: Shader about */

    static std::vector<Shader> shaders = { };

    // set
    Shader_Handle SetShader(Shader &shader)
    {
        shaders.push_back(std::move(shader));
        return Shader_Handle{(unsigned int)(shaders.size() - 1),0};

    }

    // get
    const Shader* const GetShader(Shader_Handle &handle)
    {
        return &shaders.at(handle.index);
    }

    /* INFO: Pipeline about */
    static std::vector<Pipeline> pipelines = { };

    // set
    Pipeline_Handle SetPipeline(Pipeline &data)
    {
        pipelines.push_back(std::move(data));
        return Pipeline_Handle{(unsigned int)(pipelines.size() - 1),0};
    }

    // get
    const Pipeline* const GetPipeline(const Pipeline_Handle &handle)
    {
        return &pipelines.at(handle.index);
    }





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
