#include "0_core/core.hpp"
#include "editor/ui.hpp"

int main()
{

    platform::Initialize(glm::ivec2(2560,1440),"SDL3 GPU Test");
    render::Initialize();
    ui::Initialize();


    core::Handle<core::RenderTexture_Color> offRenderColor = resource::CreateRenderTexture_Color(glm::vec2(2560,1440),glm::vec4(0.0f,1.0f,0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> offRenderDepth = resource::CreateRenderTexture_Depth(glm::vec2(2560,1440));

    core::Handle<core::RenderTexture_Color> renderColor = resource::CreateRenderTexture_Color(glm::vec2(2560,1440),glm::vec4(1.0f,0.0f,0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> renderDepth = resource::CreateRenderTexture_Depth(glm::vec2(2560,1440));

    core::Handle<core::Shader> shader = resource::LoadShader("assets/shaders/3d/fragment.hlsl");
    core::Handle<core::Pipeline> pipeline = resource::CreatePipeline(shader);

    core::Handle<core::Model> model = resource::LoadModel("assets/models/cube.gltf");
    resource::Upload_VRAM(model);
    render::CommandBuffer offCommand;
    render::CommandBuffer renderCommand;

    struct Matrix
    {
        glm::mat4 model;
        glm::mat4 viewProjection;

    };
    Matrix matrix;


    glm::mat4 view = core::GetViewMatrix(glm::vec3(0.0f, 0.0f, 5.0f),glm::vec3(0.0f, 0.0f, 0.0f));
    glm::mat4 projection = core::GetProjectionMatrix(90.0f,16.0f / 9.0f);
    glm::mat4 modelMatrix = core::GetModelMatrix(glm::vec3(0.0f, 0.0f, 0.0f),glm::vec3(0.0f, 0.0f, 0.0f),glm::vec3(1.0f, 1.0f, 1.0f));

    matrix.model = modelMatrix;
    matrix.viewProjection = projection * view;



    glm::vec4 color = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);


    core::UniformBuffer uniform;
    uniform.vertexData = &matrix;
    uniform.vertexSize = sizeof(Matrix);

    uniform.fragmentData = &color;
    uniform.fragmentSize = sizeof(glm::vec4);

    while(platform::ShouldClose() == false)
    {

        renderCommand.Clear(renderColor,renderDepth,pipeline);

            renderCommand.Record(model,uniform);

        renderCommand.Submit();

/*
        ui::Clear();

            if(ImGui::Begin("Hello, world!") == true)
            {
                ImVec2 availSize = ImGui::GetContentRegionAvail();

//                ImTextureID textureID = (ImTextureID)resource::GetRenderTexture_Color(offRenderColor);

                ImGui::Text("This is some useful text.");

 //               ImGui::Image(textureID, availSize);
            }
            ImGui::End();

        ui::Submit();
*/



    }

    std::cout<<"Hello World!"<<std::endl;

    return 0;
}
