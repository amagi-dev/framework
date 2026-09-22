#include "Resource.hpp"

void resource::BuildMesh(resource::Mesh *const mesh_out,const aiMesh& mesh)
{
    assert(mesh_out && "BuildMesh(): mesh is null");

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
        VertexAttribute vertex = {};

        // Positions
        vertex.position[0] = mesh.mVertices[i].x;
        vertex.position[1] = mesh.mVertices[i].y;
        vertex.position[2] = mesh.mVertices[i].z;

        // Normals
        if(mesh.HasNormals())
        {
            vertex.normal[0] = mesh.mNormals[i].x;
            vertex.normal[1] = mesh.mNormals[i].y;
            vertex.normal[2] = mesh.mNormals[i].z;
        }
        else
        {
            vertex.normal[0] = 1.0f;
            vertex.normal[1] = 0.0f;
            vertex.normal[2] = 0.0f;
        }

        // UVs
        if(mesh.mTextureCoords[0])
        {
            vertex.texcoord[0] = mesh.mTextureCoords[0][i].x;
            vertex.texcoord[1] = mesh.mTextureCoords[0][i].y;
        }
        else
        {
            vertex.texcoord[0] = 1.0f;
            vertex.texcoord[1] = 0.0f;
        }

        mesh_out->vertices.emplace_back(vertex);
    }
}

void resource::LoadMeshFromNode_Recursive(Mesh *const mesh_out,const aiScene &scene,const aiNode &node)
{
    for(unsigned int i = 0; i < node.mNumMeshes; i++)
    {
        BuildMesh(mesh_out,*scene.mMeshes[node.mMeshes[i]]);
    }

    for(unsigned int i = 0; i < node.mNumChildren; i++)
    {
        LoadMeshFromNode_Recursive(mesh_out,scene,*node.mChildren[i]);
    }
}


resource::Model *const resource::GetModel(const Handle<resource_tag::Model> &handle)
{
    if(handle.getValid() == false)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"GetModel(): Invalid handle");
        SDL_Quit();
    }

    return &models.at(handle.getId());
}


resource::Shader *const resource::GetShader(const Handle<resource_tag::Shader> &handle)
{

    if(handle.getValid() == false)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"GetModel(): Invalid handle");
        SDL_Quit();
    }

    return &shaders.at(handle.getId());
}
