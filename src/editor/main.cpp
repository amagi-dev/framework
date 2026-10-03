#include "4_scene/scene.hpp"

int main()
{

    platform::Initialize(glm::ivec2(2560,1440),"SDL3 GPU Test");
    render::Initialize();
    ui::Initialize();

    core::Handle<core::RenderTexture_Color> offColor = resource::CreateRenderTexture_Color(glm::vec2(2560,1440),glm::vec4(0.0f,0.0f,0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> offDepth = resource::CreateRenderTexture_Depth(glm::vec2(2560,1440));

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

    glm::mat4 view = core::GetViewMatrix(glm::vec3(0.0f,0.0f,5.0f),glm::vec3(0.0f,0.0f,0.0f));
    glm::mat4 projection = core::GetProjectionMatrix(90.0f,16.0f / 9.0f);
    glm::mat4 modelMatrix = core::GetModelMatrix(glm::vec3(0.0f,0.0f,0.0f),glm::vec3(0.0f,0.0f,0.0f),glm::vec3(1.0f,1.0f,1.0f));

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

        // INFO: Tab : Scene
        offCommand.Begin();
        offCommand.Clear(offColor,offDepth,pipeline);

             offCommand.Record(model,uniform);

        offCommand.Submit();

        // INFO: UI
        ui::NewFrame();
        {
            ImGui::BeginMainMenuBar();
            {
                if(ImGui::BeginMenu("File"))
                {
                    if(ImGui::MenuItem("New","Ctrl+N"))
                    {

                    }

                    if(ImGui::MenuItem("Open...","Ctrl+O"))
                    {

                    }

                    ImGui::Separator();
                    if(ImGui::MenuItem("Exit","Alt+F4"))
                    {

                    }

                    ImGui::EndMenu();
                }

                if(ImGui::BeginMenu("Edit"))
                {
                    if(ImGui::MenuItem("Undo","Ctrl+Z"))
                    {

                    }

                    if(ImGui::MenuItem("Redo","Ctrl+Y",false,false))
                    {

                    }

                    ImGui::EndMenu();
                }

            }

            ImGui::EndMainMenuBar();

            if(ImGui::Begin("Hierarchy") == true)
            {
                ImGui::Text("This is sample text");

            }
            ImGui::End();

            if(ImGui::Begin("Scene View") == true)
            {
                ImGui::Text("This is some useful text.");

                ImVec2 availSize = ImGui::GetContentRegionAvail();
                ImTextureID textureID = (ImTextureID)resource::GetRenderTexture_Color(offColor);
                ImGui::Image(textureID,availSize);
            }
            ImGui::End();

            if(ImGui::Begin("Game View") == true)
            {
                ImGui::Text("This is some useful text.");
            }
            ImGui::End();

            if(ImGui::Begin("Inspector") == true)
            {
                ImGui::Text("This is sample text");

            }
            ImGui::End();




            if(ImGui::Begin("Asset") == true)
            {
                ImGui::Text("This is sample text");

            }
            ImGui::End();


        }
        ui::EndFrame();








        // INFO: Window Render
        renderCommand.Begin();
        renderCommand.Begin_UI();
        renderCommand.Clear(renderColor,renderDepth,pipeline);

        renderCommand.Record_UI();

        renderCommand.Submit();

        render::CommandBuffer::RenderWindow(renderColor);



    }

    // std::cout<<"Hello World!"<<std::endl;

    return 0;
}
