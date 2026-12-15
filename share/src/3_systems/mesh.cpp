#include "0_core/core.hpp"
#include "1_platforms/platform.hpp"
#include "2_resources/resource.hpp"
#include "3_systems/render.hpp"

#include "imgui.h"
#include <SDL3/SDL_gpu.h>
// #include "0_core/core.hpp"


namespace render
{

    void BuildMesh(resource::MeshData *const mesh_out,const aiMesh& mesh)
    {
        if(mesh_out == NULL)
        {
            SDL_Log("BuildMesh: mesh_out is NULL");
            SDL_Quit();
        }

        // indices
        for(unsigned int i = 0; i < mesh.mNumFaces; i++)
        {
            const aiFace face = mesh.mFaces[i];
            for(unsigned int j = 0; j < face.mNumIndices; j++)
            {
                if(mesh_out->vertices.size() > 0)
                {
                    mesh_out->indices.emplace_back(mesh_out->vertices.size() + face.mIndices[j]);
                }
                else
                {
                    mesh_out->indices.emplace_back(face.mIndices[j]);
                }
            }
        }

        for(unsigned int i = 0; i < mesh.mNumVertices; i++)
        {
            resource::Vertex vertex;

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

    void LoadMeshFromNode_Recursive(std::vector<resource::MeshData>* const mesh_out,const aiScene &scene,const aiNode &node)
    {
        for(unsigned int i = 0; i < node.mNumMeshes; i++)
        {
            mesh_out->push_back(resource::MeshData{});
            BuildMesh(&mesh_out->back(),*scene.mMeshes[node.mMeshes[i]]);
        }

        for(unsigned int i = 0; i < node.mNumChildren; i++)
        {
            LoadMeshFromNode_Recursive(mesh_out,scene,*node.mChildren[i]);
        }
    }

    resource::Mesh_Handle LoadMesh(const char* path)
    {
        Assimp::Importer importer;

        // load options
        const unsigned int flags =
        aiProcess_Triangulate |             // polygons to triangles
        aiProcess_GenNormals |              // normals is not generated if the model has normals
        aiProcess_CalcTangentSpace |        // calc Tangent and Bitangent
        aiProcess_FlipUVs;                  // flip the UV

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

        std::vector<resource::MeshData> mesh;
        LoadMeshFromNode_Recursive(&mesh,*scene,*scene->mRootNode);

        return resource::SetMesh(mesh.back());
    }

    void Release_Mesh(resource::Mesh_Handle &handle)
    {
        resource::MeshData* mesh = (resource::MeshData*)resource::GetMesh(handle);
        *mesh = resource::MeshData{ };
    }


    //
    // core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader)
    // {
    //     return core::Handle<core::Pipeline>{render::CreatePipeline(shader)};
    // }

}
