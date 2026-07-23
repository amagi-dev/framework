#include "FrameWork.hpp"
#include <vector>


int main()
{
    Init(glm::ivec2(1920 * 2,1080 * 2),"SDL3 Test");
    
    ShaderInfo info;
    
    info.samplerCount = 0;
    info.storageTextureCount = 0;
    info.storageBufferCount = 0;
    info.uniformBufferCount = 1; 
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "../assets/shaders/2d/vertex_uv.hlsl";
    //info.path = "../assets/2d/vertex.hlsl";
    ShaderFile shaderVertex = LoadShader(info);

    info.samplerCount = 0;
    info.storageTextureCount = 0;
    info.storageBufferCount = 0;
    info.uniformBufferCount = 0; 
    info.stage = ShaderInfo::Stage::Fragment;
    info.path = "../assets/shaders/2d/texture.hlsl";
    //info.path = "../assets/2d/fragment.hlsl";

    ShaderFile shaderFragment = LoadShader(info);


    Camera camera;
    camera.type = Camera::Type::Perspective;
    camera.position = glm::vec3(0,0,-2);
    camera.target = glm::vec3(0,0,1);

    int pipeline = GenPipeline(shaderVertex,shaderFragment);
    
    std::vector<RenderData> render;
    RenderData data = {};
    
    data.matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),45,glm::vec3(1,1,1));    // Perspective
    
    data.matrix.cameraMatrix = camera.GetViewMatrix();

    render.push_back(data);

    while(ShouldClose() == false)
    {
        RegisterCommandBuffer(render,pipeline);
    }

    Close();
    return 0;
}
