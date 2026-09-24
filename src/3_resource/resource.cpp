#include "3_resource/resource.hpp"

namespace resource
{

    struct Mesh
    {
        std::vector<glm::vec3> positions;
        std::vector<glm::vec3> normals;
        std::vector<glm::vec2> uvs;
        std::vector<unsigned int> indices;
    };

    struct Model
    {
        const std::string path = NULL;
        std::vector<Mesh> mesh = { };
    };

    std::vector<Model> models = { };

    void LoadMeshFromNode_Recursive(std::vector<Mesh> *const mesh_out,const aiScene &scene,const aiNode &node);
    void BuldMesh(Mesh *const mesh_out,const aiMesh& mesh);
    SDL_GPUShader *const CreateShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const render::ShaderStage stage);
    void LoadFile(std::string *source_out,const char* path);

    Model_Handle LoadModel(const char* path);
    Shader_Handle LoadShader(const char* path);


    Shader_Handle LoadShader(const char* path)
    {
        std::string source;
        LoadFile(&source,path);

        return Shader_Handle{path,render::CreateShader(source)};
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



    Model_Handle LoadModel(const char* path)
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

        return Model_Handle{path,(models.size() - 1)};

    }


    void BuildMesh(Mesh *const mesh_out,const aiMesh& mesh)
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
                if(mesh_out->positions.size() > 0)
                {
                    mesh_out->indices.emplace_back( mesh_out->positions.size() + face.mIndices[j]);
                }
                else
                {
                    mesh_out->indices.emplace_back(face.mIndices[j]);
                }
            }
        }

        for(unsigned int i = 0; i < mesh.mNumVertices; i++)
        {
            // Positions
            mesh_out->positions.emplace_back(glm::vec3(mesh.mVertices[i].x,mesh.mVertices[i].y,mesh.mVertices[i].z));

            // Normals
            if(mesh.HasNormals())
            {
                mesh_out->normals.emplace_back(glm::vec3(mesh.mNormals[i].x,mesh.mNormals[i].y,mesh.mNormals[i].z));
            }
            else
            {
                mesh_out->normals.emplace_back(glm::vec3(1.0f,0,0));
            }

            // UVs
            if(mesh.mTextureCoords[0])
            {
                mesh_out->uvs.emplace_back(glm::vec2(mesh.mTextureCoords[0][i].x,mesh.mTextureCoords[0][i].y));
            }
            else
            {
                mesh_out->uvs.emplace_back(glm::vec2(0.0f,0.0f));
            }

        }
    }

    void LoadMeshFromNode_Recursive(std::vector<Mesh> *const mesh_out,const aiScene &scene,const aiNode &node)
    {
        for(unsigned int i = 0; i < node.mNumMeshes; i++)
        {
            mesh_out->push_back(Mesh{});
            BuildMesh(&mesh_out->back(),*scene.mMeshes[node.mMeshes[i]]);
        }

        for(unsigned int i = 0; i < node.mNumChildren; i++)
        {
            LoadMeshFromNode_Recursive(mesh_out,scene,*node.mChildren[i]);
        }
    }
}
