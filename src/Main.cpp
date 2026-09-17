#include "Framework.hpp"
#include <SDL3/SDL_timer.h>
#include <vector>

#include <SDL3/SDL.h>
int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");

    ShaderHandle shaderHandle = LoadShader("assets/shaders/3d/fragment.hlsl");

    PipelineHandle pipelineHandle = CreatePipeline(shaderHandle,PipelineStateFlags::None);

    ModelHandle modelHandle = LoadModel("assets/models/sphere_list.gltf");
    // ModelHandle modelHandle = LoadModel("assets/models/object.gltf");
    UploadModel(modelHandle);


    Camera camera(glm::vec3(0,20,-8),glm::vec3(0,0,-1));



    struct VertexUniform
    {
        glm::mat4 model;
        glm::mat4 viewProjection;
    };

    struct FragmentUniform
    {
        glm::vec3 color;
        float padding;
    };


    VertexUniform vertex;
    vertex.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,45,45),glm::vec3(1,1,1));
    vertex.viewProjection = camera.getViewProjection();

    FragmentUniform fragment;
    fragment.color = glm::vec3(1,0,0);



    UniformBuffer vertexBuffer;
    UniformBuffer fragmentBuffer;

    vertexBuffer.data = &vertex;
    vertexBuffer.size = sizeof(VertexUniform);

    fragmentBuffer.data = &fragment;
    fragmentBuffer.size = sizeof(FragmentUniform);

    CommandBuffer commandBuffer(pipelineHandle,CommandBuffer::RenderType::Default);


    float angle = 0.0f;
    float preTime = 0.0f;

    float time = SDL_GetTicks() * 0.001f;
    preTime = time;
    while(ShouldClose() == false)
    {

        float deltaTime = std::abs(time - preTime);
        time = SDL_GetTicks() * 0.001f;

        angle += 30.0f * deltaTime;

        angle = glm::mod(angle,360.0f);
        vertex.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,angle,angle),glm::vec3(1,1,1));
        vertex.viewProjection = camera.getViewProjection();



        commandBuffer.Clear();
        commandBuffer.Begin();

            commandBuffer.Record(modelHandle,vertexBuffer,fragmentBuffer);

        commandBuffer.End();
        commandBuffer.Submit();




        preTime = SDL_GetTicks() * 0.001f;



    }



    Close();    // Close SDL and GPU

    return 0;
}
