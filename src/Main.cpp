#include "FrameWork.hpp"
#include <vector>


int main()
{
    Init(glm::ivec2(1920 * 2,1080 * 2),"SDL3 Test");

    ShaderInfo info;
    
    info = {};
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "../assets/shaders/2d/vertex_uv.hlsl";
    ShaderHandle shaderVertex = LoadShader(info);

    info = {};
    info.stage = ShaderInfo::Stage::Fragment;
    info.path = "../assets/shaders/2d/monochromatic.hlsl";
    //info.path = "../assets/shaders/2d/texture.hlsl";
    ShaderHandle shaderFragment = LoadShader(info);

    PipelineHandle pipeline = CreatePipeline(shaderVertex,shaderFragment);
   
//    SDL_Log("%d",(int)meshes.at(0).vertices.size());


    Camera camera;
    camera.type = Camera::Type::Perspective;
    camera.position = glm::vec3(0,0,-2);
    camera.target = glm::vec3(0,0,1);




    std::vector<RenderData> render;
    RenderData data = {};

    data.matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),45,glm::vec3(1,1,1));    // Perspective
    data.matrix.cameraMatrix = camera.GetCameraMatrix();

    render.push_back(data);

    while(ShouldClose() == false)
    {
        RecordCommand(render,pipeline);
    }



    Close();
    return 0;
}
