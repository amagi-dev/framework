#include "Framework.hpp"
#include <SDL3/SDL_timer.h>
#include <vector>

#include <SDL3/SDL.h>
int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");

    ShaderHandle shaderHandle = LoadShader("assets/shaders/3d/fragment.hlsl");

    PipelineHandle pipelineHandle = CreatePipeline(shaderHandle,PipelineStateFlags::None);

    // ModelHandle modelHandle = LoadModel("assets/models/sphere_list.gltf");
    ModelHandle modelHandle = LoadModel("assets/models/ground.gltf");
    ModelHandle cubeHandle = LoadModel("assets/models/cube.gltf");

    UploadModel(modelHandle);
    UploadModel(cubeHandle);


    Camera camera(glm::vec3(0,10,-10),glm::vec3(0,0,0));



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


    // ground
    VertexUniform vertex;
    vertex.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(20,1,20));
    vertex.viewProjection = camera.getViewProjection();


    FragmentUniform fragment;
    fragment.color = glm::vec3(0,0.4,0);

    UniformBuffer vertexBuffer;
    UniformBuffer fragmentBuffer;

    vertexBuffer.data = &vertex;
    vertexBuffer.size = sizeof(VertexUniform);

    fragmentBuffer.data = &fragment;
    fragmentBuffer.size = sizeof(FragmentUniform);


    // cube
    VertexUniform vertexCube;
    vertexCube.model = GetModelMatrix(glm::vec3(0,0,-4),glm::vec3(0,0,0),glm::vec3(1,1,1));
    vertexCube.viewProjection = camera.getViewProjection();

    FragmentUniform fragmentCube;
    fragmentCube.color = glm::vec3(1,0,1);

    UniformBuffer cubeBuffer_Vertex;
    UniformBuffer cubeBuffer_Fragment;

    cubeBuffer_Vertex.data = &vertexCube;
    cubeBuffer_Vertex.size = sizeof(VertexUniform);

    cubeBuffer_Fragment.data = &fragmentCube;
    cubeBuffer_Fragment.size = sizeof(FragmentUniform);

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


        commandBuffer.Clear();
        commandBuffer.Begin();

            commandBuffer.Record(modelHandle,vertexBuffer,fragmentBuffer);
            commandBuffer.Record(cubeHandle,cubeBuffer_Vertex,cubeBuffer_Fragment);

        commandBuffer.End();
        commandBuffer.Submit();




        preTime = SDL_GetTicks() * 0.001f;



    }



    Close();    // Close SDL and GPU

    return 0;
}
