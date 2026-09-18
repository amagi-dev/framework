#include "Framework.hpp"
#include <SDL3/SDL_timer.h>
#include <vector>

#include <SDL3/SDL.h>


#include "imgui.h"
#include "backends/imgui_impl_sdlgpu3.h"
#include "backends/imgui_impl_sdl3.h"
#include "imgui_internal.h"

int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");

    ShaderHandle shaderHandle = LoadShader("assets/shaders/3d/fragment.hlsl");

    PipelineHandle pipelineHandle = CreatePipeline(shaderHandle,PipelineStateFlags::None);

    // ModelHandle modelHandle = LoadModel("assets/models/sphere_list.gltf");
    ModelHandle groundHandle = LoadModel("assets/models/ground.gltf");
    ModelHandle cubeHandle = LoadModel("assets/models/cube.gltf");

    UploadModel(groundHandle);
    UploadModel(cubeHandle);


    Camera camera(glm::vec3(0,20,-5),glm::vec3(0,0,0));


    // ground

    struct GroundVertex
    {
        glm::mat4 model;
        glm::mat4 viewProjection;
    };

    struct GroundFragment
    {
        glm::vec3 color;
        float padding;
    };

    GroundVertex vertexGround;
    GroundFragment fragmentGround;
    ShaderUniform uniformGround;

    vertexGround.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));
    vertexGround.viewProjection = camera.getViewProjection();

    fragmentGround.color = glm::vec3(0,0.4,0);

    uniformGround.vertex.data = &vertexGround;
    uniformGround.vertex.size = sizeof(GroundVertex);

    uniformGround.fragment.data = &fragmentGround;
    uniformGround.fragment.size = sizeof(GroundFragment);


    // cube

    struct CubeVertex
    {
        glm::mat4 model;
        glm::mat4 viewProjection;
    };

    struct CubeFragment
    {
        glm::vec3 color;
        float padding;
    };

    CubeVertex vertexCube;
    CubeFragment fragmentCube;
    ShaderUniform uniformCube;

    vertexCube.model = GetModelMatrix(glm::vec3(0,4,0),glm::vec3(0,0,0),glm::vec3(1,1,1));
    vertexCube.viewProjection = camera.getViewProjection();

    fragmentCube.color = glm::vec3(0.4,0,0);

    uniformCube.vertex.data = &vertexCube;
    uniformCube.vertex.size = sizeof(CubeVertex);

    uniformCube.fragment.data = &fragmentCube;
    uniformCube.fragment.size = sizeof(CubeFragment);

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

        ImGui_ImplSDLGPU3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_PassthruCentralNode;
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), dockspace_flags);

             ImGui::Begin("Test");
             ImGui::Text("Hello, SDL3 GPU + ImGui!");

         ImGui::End();
//         ImGui::EndFrame();
        ImGui::Render();


        commandBuffer.Clear();
        commandBuffer.Begin();

            commandBuffer.Record(groundHandle,uniformGround.vertex,uniformGround.fragment);
            commandBuffer.Record(cubeHandle,uniformCube.vertex,uniformCube.fragment);

        commandBuffer.End();
        commandBuffer.Submit();




        preTime = SDL_GetTicks() * 0.001f;



    }



    Close();    // Close SDL and GPU

    return 0;
}
