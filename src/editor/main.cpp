#include "0_core/core.hpp"
#include "4_scene/scene.hpp"

#include "editor/menu_bar.hpp"
#include "editor/inspector.hpp"
#include "editor/scene_view.hpp"

int main()
{
    platform::Initialize(glm::ivec2(core::windowWidth,core::windowHeight),"SDL3 GPU Test");
    render::Initialize();
    ui::Initialize();
    physics::Initialize();

    core::Handle<core::RenderTexture_Color> renderColor = resource::CreateRenderTexture_Color(glm::vec2(core::windowWidth,core::windowHeight),glm::vec4(0.0f,0.0f,0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> renderDepth = resource::CreateRenderTexture_Depth(glm::vec2(core::windowWidth,core::windowHeight));

    core::Handle<core::RenderTexture_Color> offColor = resource::CreateRenderTexture_Color(glm::vec2(core::windowWidth,core::windowHeight),glm::vec4(0.0f,0.0f,0.0f,1.0f));
    core::Handle<core::RenderTexture_Depth> offDepth = resource::CreateRenderTexture_Depth(glm::vec2(core::windowWidth,core::windowHeight));



    render::CommandBuffer renderCommand;
    render::CommandBuffer finalCommand;

    core::Handle<core::Shader> shader = resource::LoadShader("assets/shaders/3d/fragment.hlsl");
    core::Handle<core::Pipeline> pipeline = resource::CreatePipeline(shader);

    editor::Inspector inspector;
    editor::SceneView sceneView;

    while(platform::ShouldClose() == false)
    {

        renderCommand.Begin();                              // Begin render pass
        renderCommand.Clear(offColor,offDepth,pipeline);    // Clear render target and bind pipeline

            scene::Scene::Update();
            scene::Scene::Render(renderCommand);

        renderCommand.Submit();     // Submit command

        // INFO: UI
        ui::NewFrame();
        {
            editor::MenuBar::Render();
            inspector.Render();
            sceneView.Render(offColor);

        }
        ui::EndFrame();



        // INFO: Window final render
        finalCommand.Begin();                                  // Begin render pass
        finalCommand.Begin_UI();                               // Begin UI render pass
        finalCommand.Clear(renderColor,renderDepth,pipeline);  // Clear render target and bind pipeline


        finalCommand.Record_UI();  // Recrd UI
        finalCommand.Submit();     // Submit command

        physics::RayCast(glm::vec3(0.0f,0.0f,0.0f),glm::vec3(0.0f,0.0f,-50.0f));
        physics::Update();


        render::CommandBuffer::RenderWindow(renderColor); // windows render
    }

    render::Release();  // Release render resources

    return 0;
}
