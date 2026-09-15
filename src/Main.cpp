#include "Framework.hpp"
#include <vector>

int main()
{
    Init(glm::ivec2(2560,1440),"SDL3 Test");
    //Init(glm::ivec2(1920 * 2,1080 * 2),"SDL3 Test");

    ShaderInfo info;

    info = {};
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "assets/shaders/3d/fragment_lighting.hlsl";
    ShaderHandle shaderVertex = LoadShader(info);

    info = {};
    info.stage = ShaderInfo::Stage::Fragment;
    info.path = "assets/shaders/3d/fragment_lighting.hlsl";

    ShaderHandle shaderFragment = LoadShader(info);

    PipelineHandle pipeline = CreatePipeline(shaderVertex,shaderFragment);

//    TextureHandle texture = LoadTexture("../assets/textures/tank.png");

    Camera camera(glm::vec3(0,0,-5),glm::vec3(0,0,-1));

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
    while(ShouldClose() == false)
    {

        deltaTime = (SDL_GetTicks() - time) * 0.001f; // Convert milliseconds to seconds
        // std::cout << "DeltaTime: " << deltaTime << std::endl;
        time = SDL_GetTicks();

        angles.x += deltaTime * 30.0f; // Adjust the speed of rotation as needed
        angles.y += deltaTime * 30.0f; // Adjust the speed of rotation as needed
        angles.z += deltaTime * 30.0f; // Adjust the speed of rotation as needed
        angles = glm::mod(angles, glm::vec3(360.0f)); // Keep angles within [0, 360)



        render.at(0).matrix.model = GetModelMatrix(glm::vec3(0,0,0),angles,glm::vec3(1,1,1));    // Perspective
        render.at(0).matrix.modelNormal = GetModelMatrix_Normal(glm::vec3(0,0,0),angles,glm::vec3(1,1,1));    // Perspective
        render.at(0).matrix.view = camera.getView();
        render.at(0).matrix.projection = camera.getProjection();
        render.at(0).matrix.viewProjection = camera.getViewProjection();



        RecordCommand(render,pipeline);

    }


    Close();    // Close SDL and GPU

    return 0;
}
