#include "FrameWork.hpp"
#include <vector>


int main()
{
    Init(glm::ivec2(2560,1440),"SDL3 Test");
    
    ShaderInfo info;
    
    info.samplerCount = 0;
    info.storageTextureCount = 0;
    info.storageBufferCount = 0;
    info.uniformBufferCount = 1; 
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

    

    glm::mat4 model = GetModelMatrix(glm::vec3(0,0,10),45,glm::vec3(1,1,1));
    
    Camera camera;
    camera.type = Camera::Type::Orthographic;
    camera.position = glm::vec3(0,0,-10);
    camera.target = glm::vec3(0,0,0);

    int pipeline = GenPipeline(shaderVertex,shaderFragment);
    
    std::vector<RenderData> render;
    RenderData data = {};
    data.matrix.modelMatrix = model;
    data.matrix.cameraMatrix = camera.GetViewMatrix();


//    data.matrix.viewMatrix = glm::transpose(data.matrix.viewMatrix);
//    data.matrix.modelMatrix = glm::transpose(data.matrix.modelMatrix);

    
    render.push_back(data);
    
    while(ShouldClose() == false)
    {

        RegisterCommandBuffer(render,pipeline);
    }

    

     

    Close();
    return 0;
}
