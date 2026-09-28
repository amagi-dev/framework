#include "3_resource/resource.hpp"
#include "0_core/core.hpp"
#include <SDL3/SDL_log.h>

namespace resource
{
    struct Model
    {
        const std::string path = NULL;
        std::vector<core::Mesh> mesh = { };
        bool isUploadGPU = false;
    };

    std::vector<Model> models = { };

    void LoadMeshFromNode_Recursive(std::vector<core::Mesh> *const mesh_out,const aiScene &scene,const aiNode &node);
    void BuldMesh(core::Mesh *const mesh_out,const aiMesh& mesh);
    void LoadFile(std::string *source_out,const char* path);

    core::Handle<core::Model> LoadModel(const char* path);
    core::Handle<core::Shader> LoadShader(const char* path);


    core::Handle<core::Shader> LoadShader(const char* path)
    {
        std::string source;
        LoadFile(&source,path);

        return render::CreateShader(source);
    }

    void LoadFile(std::string *source_out,const char* path)
    {
        size_t size = 0;
        *source_out = std::string((const char*)SDL_LoadFile(path,&size));

        if(source_out->empty() == true)
        {
            SDL_Log("LoadFile(): Failed to load file: %s",SDL_GetError());
            SDL_Quit();
        }
    }



    core::Handle<core::Model> LoadModel(const char* path)
    {
        Assimp::Importer importer;

        // ロードオプション (フラグ) の指定
        const unsigned int flags =
        aiProcess_Triangulate |             // ポリゴンをすべて三角形に変換
        // aiProcess_GenNormals |           // 法線がない場合、自動生成
        aiProcess_CalcTangentSpace |        // 接線（Tangent/Bitangent）を計算
        aiProcess_FlipUVs |                 // 画像の上下反転（必要に応じて）
        aiProcess_GenSmoothNormals;         // 法線がない場合、滑らかな法線を自動生成する
    //    aiProcess_JoinIdenticalVertices;  // 重複頂点を結合して法線を共有させる// 画像の上下反転（必要に応じて）

        const aiScene* scene = importer.ReadFile(path,flags);
        if(scene == NULL)
        {
            SDL_Log("Assimp Error:  %s",importer.GetErrorString());
            SDL_Quit();
        }

        if ( (!scene) || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || (!scene->mRootNode) )
        {
            SDL_Log("Assimp Error:  %s",importer.GetErrorString());
            SDL_Quit();
        }

        models.push_back(Model{path});

        LoadMeshFromNode_Recursive(&models.back().mesh,*scene,*scene->mRootNode);

        return core::Handle<core::Model>{models.size() - 1};

    }


    void Upload_VRAM(const core::Handle<core::Model> &handle)
    {
        if(handle.getId() >= models.size())
        {
            SDL_LogDebug(SDL_LOG_CATEGORY_INPUT,"Invalid model handle: ");
            return;
        }

        if(models.at(handle.getId()).isUploadGPU == true)
        {
            SDL_LogDebug(SDL_LOG_CATEGORY_GPU,"This model is already uploaded to GPU: ");
            return;
        }

        render::Upload(models.at(handle.getId()).mesh);
        models.at(handle.getId()).isUploadGPU = true;
    }


    void BuildMesh(core::Mesh *const mesh_out,const aiMesh& mesh)
    {
        if(mesh_out == NULL)
        {
            SDL_Log("BuildMesh: mesh_out is NULL");
            SDL_Quit();
        }

        // Indices
        for(unsigned int i = 0; i < mesh.mNumFaces; i++)
        {
            const aiFace face = mesh.mFaces[i];
            for(unsigned int j = 0; j < face.mNumIndices; j++)
            {
                if(mesh_out->vertices.size() > 0)
                {
                    mesh_out->indices.emplace_back( mesh_out->vertices.size() + face.mIndices[j]);
                }
                else
                {
                    mesh_out->indices.emplace_back(face.mIndices[j]);
                }
            }
        }

        for(unsigned int i = 0; i < mesh.mNumVertices; i++)
        {
            core::Vertex vertex;

            // Positions
            vertex.position = glm::vec3(mesh.mVertices[i].x,mesh.mVertices[i].y,mesh.mVertices[i].z);

            // Normals
            if(mesh.HasNormals())
            {
                vertex.normal = glm::vec3(mesh.mNormals[i].x,mesh.mNormals[i].y,mesh.mNormals[i].z);
            }
            else
            {
                vertex.normal = glm::vec3(0,0,-1);
            }

            // UVs
            if(mesh.mTextureCoords[0])
            {
                vertex.uv = glm::vec2(mesh.mTextureCoords[0][i].x,mesh.mTextureCoords[0][i].y);
            }
            else
            {
                vertex.uv = glm::vec2(0.0f,0.0f);
            }

            mesh_out->vertices.emplace_back(vertex);
        }
    }

    void LoadMeshFromNode_Recursive(std::vector<core::Mesh> *const mesh_out,const aiScene &scene,const aiNode &node)
    {
        for(unsigned int i = 0; i < node.mNumMeshes; i++)
        {
            mesh_out->push_back(core::Mesh{});
            BuildMesh(&mesh_out->back(),*scene.mMeshes[node.mMeshes[i]]);
        }

        for(unsigned int i = 0; i < node.mNumChildren; i++)
        {
            LoadMeshFromNode_Recursive(mesh_out,scene,*node.mChildren[i]);
        }
    }


    Pipeline_Handle CreatePipeline(const core::Handle<core::Shader> &shader,const bool )
    {
        return Pipeline_Handle{render::CreatePipeline(shader.id,info.canWriteColor,info.canWriteDepth,info.cull)};
    }

    RenderTexture_Handle CreateRenderTexture(const glm::ivec2 &size,const RenderTextureType type)
    {
        if(type == RenderTextureType::Color)
        {
            return RenderTexture_Handle{render::CreateRenderTexture_Color(size)};
        }
        else if(type == RenderTextureType::Depth)
        {
            return RenderTexture_Handle{render::CreateRenderTexture_Depth(size)};
        }
        else if(type == RenderTextureType::Shadow)
        {
            if(size.x != size.y)
            {
                SDL_Log("CreateRenderTexture(): Shadow map must be square");
                SDL_Quit();
            }

            return RenderTexture_Handle{render::CreateRenderTexture_Shadow(size.x)};
        }



        SDL_Log("CreateRenderTexture(): Invalid type or size");
        SDL_Quit();
        return RenderTexture_Handle{0};

    }


}
