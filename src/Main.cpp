#include "Framework.hpp"
#include <vector>

int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");

    Handle<Shader> shaderHandle = LoadShader("assets/shaders/3d/fragment.hlsl");



    //
    // PipelineHandle pipeline = CreatePipeline("assets/shaders/test.hlsl");
    //
    // Camera camera(glm::vec3(0,20,-20),glm::vec3(0,0,-1));
    //
    // ModelHandle modelHandle = LoadModel("assets/models/object.gltf");
    // UploadModel(modelHandle);
    //
    // std::vector<RenderData> render;
    //
    // RenderData data = { };
    // data.matrix.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));    // Perspective
    // data.matrix.view = camera.getView();
    // data.matrix.projection = camera.getProjection();
    // data.matrix.viewProjection = camera.getViewProjection();
    //
    //
    // data.modelHandle = modelHandle;
    // render.emplace_back(data);
    //
    //
    // glm::vec3 angles = glm::vec3(0,0,0);
    //
    // int time = 0;
    // float deltaTime = 0.0f;
    //



    while(ShouldClose() == false)
    {


    }


    Close();    // Close SDL and GPU


    std::cout << "SDL3 Test End" << std::endl;
    return 0;
}
