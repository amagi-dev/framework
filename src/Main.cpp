#include "Framework.hpp"
#include <vector>

int main()
{
    Init(glm::ivec2(2560,1440),"SDL3 Test");
    //Init(glm::ivec2(1920 * 2,1080 * 2),"SDL3 Test");

    ShaderInfo info;

    info = {};
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "assets/shaders/2d/vertex_uv.hlsl";
    // info.path = "../assets/shaders/2d/vertex_uv.hlsl";
    ShaderHandle shaderVertex = LoadShader(info);

    info = {};
    info.stage = ShaderInfo::Stage::Fragment;
   info.path = "assets/shaders/2d/monochromatic.hlsl";
    //info.path = "../assets/shaders/2d/monochromatic.hlsl";
    //info.path = "../assets/shaders/2d/texture.hlsl";

    ShaderHandle shaderFragment = LoadShader(info);

    PipelineHandle pipeline = CreatePipeline(shaderVertex,shaderFragment);

//    TextureHandle texture = LoadTexture("../assets/textures/tank.png");

    Camera camera;
    camera.type = Camera::Type::Perspective;
    camera.position = glm::vec3(0,0,-50);
    // camera.position = glm::vec3(0,0,-50);
    camera.target = glm::vec3(0,0,-1);

    // ModelHandle modelHandle = LoadModel("../assets/models/object.gltf");
    ModelHandle modelHandle = LoadModel("assets/models/object.gltf");

    UploadModel(modelHandle);

    std::vector<RenderData> render;
    RenderData data = {};

//    data.textureBinds.push_back(texture);
    data.matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));    // Perspective
    // data.matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,45,45),glm::vec3(1,1,1));    // Perspective
    // data.matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));    // Perspective

    data.matrix.cameraMatrix = camera.GetCameraMatrix();
    data.modelHandle = modelHandle;

    render.push_back(data);

    while(ShouldClose() == false)
    {
        RecordCommand(render,pipeline);
    }


    Close();    // Close SDL and GPU

    return 0;
}
