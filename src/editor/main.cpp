#include "0_core/core.hpp"
#include "3_resource/resource.hpp"
#include "5_scene/scene.hpp"
#include "editor/menu_bar.hpp"
#include "editor/inspector.hpp"
#include "editor/scene_view.hpp"
#include <cstddef>

int main()
{
    // initialize
    platform::Initialize(glm::ivec2(core::windowWidth,core::windowHeight),"SDL3 GPU Test"); // ploatform
    render::Initialize();                                                                   // render
    ui::Initialize();                                                                       // UI



    resource::Shader_Handle vertex = render::LoadShader("assets/shaders/3d/basic.hlsl",resource::StageType::Vertex);
    resource::Shader_Handle fragment = render::LoadShader("assets/shaders/3d/basic.hlsl",resource::StageType::Fragment);

    resource::Pipeline_Handle pipeline = render::CreatePipeline(vertex,fragment,true,true,resource::CullMode::Back);

    resource::Mesh_Handle mesh = render::LoadMesh("assets/models/cube.gltf");
    resource::MeshBuffer_Handle meshBuffer = render::Upload_Mesh(mesh); // upload VRAM

    render::Release_Mesh(mesh); // release CPU mesh

    resource::RenderTexture_Handle renderColor = render::CreateRenderTexture_Color(glm::vec2(core::windowWidth,core::windowHeight),glm::vec4(0.0f,0.0f,0.0f,1.0f));
    resource::RenderTexture_Handle renderDepth = render::CreateRenderTexture_Depth(glm::vec2(core::windowWidth,core::windowHeight));





    while(platform::ShouldClose() == false)
    {
        render::CommandBuffer commandBuffer(renderColor,renderDepth,glm::vec3(0.0f,0.2f,0.0f)); // generate command buffer

        commandBuffer.Record(meshBuffer,pipeline); // record command buffer

        commandBuffer.Submit();

        // INFO: UI
        ui::NewFrame();
        {
            editor::MenuBar::Render();

            // FUTURE: scene view
            editor::SceneView::Render(renderColor);
        }
        ui::EndFrame();



        // INFO: Window final render
        render::Swapchain::Present();
    }

    // render::Release();  // Release render resources

    return 0;
}
