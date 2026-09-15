#include "Framework.hpp"
#include <vector>

int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");
    //Init(glm::ivec2(1920 * 2,1080 * 2),"SDL3 Test");
/*
    ShaderInfo info;

    info = {};
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "assets/shaders/3d/fragment.hlsl";
    ShaderHandle shaderVertex = LoadShader(info);

    info = {};
    info.stage = ShaderInfo::Stage::Fragment;
    info.path = "assets/shaders/3d/fragment.hlsl";

    ShaderHandle shaderFragment = LoadShader(info);

    PipelineHandle pipeline = CreatePipeline(shaderVertex,shaderFragment);

//    TextureHandle texture = LoadTexture("../assets/textures/tank.png");

    Camera camera(glm::vec3(0,20,-20),glm::vec3(0,0,-1));

    ModelHandle modelHandle = LoadModel("assets/models/object.gltf");

    UploadModel(modelHandle);

    std::vector<RenderData> render;

    RenderData data = { };
    data.matrix.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));    // Perspective
    data.matrix.modelNormal = GetModelMatrix_Normal(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));    // Perspective
    data.matrix.view = camera.getView();
    data.matrix.projection = camera.getProjection();
    data.matrix.viewProjection = camera.getViewProjection();


    data.modelHandle = modelHandle;
    render.emplace_back(data);


    glm::vec3 angles = glm::vec3(0,0,0);

    int time = 0;
    float deltaTime = 0.0f;
   */
    while(ShouldClose() == false)
    {

    }


    Close();    // Close SDL and GPU


    std::cout << "SDL3 Test End" << std::endl;
    return 0;
}
