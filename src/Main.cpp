#include "Framework.hpp"
#include <vector>

int main()
{
    Init(glm::ivec2(2560,1440),"SDL3 Test");
    //Init(glm::ivec2(1920 * 2,1080 * 2),"SDL3 Test");

    ShaderInfo info;

    info = {};
    info.stage = ShaderInfo::Stage::Vertex;
    info.path = "assets/shaders/3d/vertex_lighting.hlsl";
    ShaderHandle shaderVertex = LoadShader(info);

    info = {};
    info.stage = ShaderInfo::Stage::Fragment;
    info.path = "assets/shaders/3d/vertex_lighting.hlsl";
    // info.path = "assets/shaders/3d/monochromatic.hlsl";

    ShaderHandle shaderFragment = LoadShader(info);

    PipelineHandle pipeline = CreatePipeline(shaderVertex,shaderFragment);

//    TextureHandle texture = LoadTexture("../assets/textures/tank.png");

    Camera camera;
    camera.type = Camera::Type::Perspective;
    camera.position = glm::vec3(0,0,-10);
    // camera.position = glm::vec3(0,0,-50);
    camera.target = glm::vec3(0,0,-1);

    ModelHandle modelHandle = LoadModel("assets/models/sphere_list.gltf");

    UploadModel(modelHandle);

    std::vector<RenderData> render;

    RenderData data = {};
    data.matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));    // Perspective
    data.matrix.cameraMatrix = camera.GetCameraMatrix();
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



        //std::cout << "Rotation Angle: " << rotationAngle << std::endl;
        render.at(0).matrix.modelMatrix = GetModelMatrix(glm::vec3(0,0,0),angles,glm::vec3(1,1,1));    // Perspective




        RecordCommand(render,pipeline);

    }


    Close();    // Close SDL and GPU

    return 0;
}
