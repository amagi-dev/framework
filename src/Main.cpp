#include "FrameWork.hpp"
#include <vector>


int main()
{
    Init(glm::ivec2(2560,1440),"SDL3 Test");
    
    ShaderInfo info;
    
    info.samplerCount = 0;
    info.storageTextureCount = 0;
    info.storageBufferCount = 0;
    info.uniformBufferCount = 0; 
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "../assets/vertex.hlsl";
    //info.path = "../assets/color/vertex.hlsl";
    ShaderFile shaderVertex = LoadShader(info);


    info.samplerCount = 0;
    info.storageTextureCount = 0;
    info.storageBufferCount = 0;
    info.uniformBufferCount = 0; 
    info.stage = ShaderInfo::Stage::Fragment;
    info.path = "../assets/fragment.hlsl";
    //info.path = "../assets/color/fragment.hlsl";
    ShaderFile shaderFragment = LoadShader(info);




    MeshFile mesh = LoadMesh("test case");
    int pipeline = GenPipeline(shaderVertex,shaderFragment);
    

    std::vector<MeshFile> meshes;
    meshes.push_back(mesh);

    while(ShouldClose() == false)
    {
        RegisterCommandBuffer(meshes,pipeline);
    }

    

    Close();
    return 0;
}
