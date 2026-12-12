#include "0_core/core.hpp"
#include "2_resources/resource.hpp"
#include "3_systems/ui.hpp"
#include "6_scenes/scene.hpp"

#include "asset.hpp"
#include "menu.hpp"
#include "inspector.hpp"
#include "hierarchy.hpp"
#include "scene.hpp"

 int main()
 {

    // initialize
    platform::Initialize(glm::ivec2(core::windowWidth,core::windowHeight),"SDL3 GPU Test"); // ploatform

    render::Initialize(); // render


    // ImGui
    ui::Initialize();
    ui::IntegrateWithRenderer();

    // dock initialize
    editor::Asset::Initialize();

    // std::cout<<"Error begin"<<std::endl;

    resource::Shader_Handle vertex = render::LoadShader("assets/shaders/3d/basic.hlsl",resource::StageType::Vertex);
    resource::Shader_Handle fragment = render::LoadShader("assets/shaders/3d/basic.hlsl",resource::StageType::Fragment);

    resource::Pipeline_Handle pipeline = render::CreatePipeline(vertex,fragment,true,true,resource::CullMode::Back);

    resource::Mesh_Handle mesh = render::LoadMesh("assets/models/cube.gltf");
    resource::MeshBuffer_Handle meshBuffer = render::Upload_Mesh(mesh); // upload VRAM

    render::Release_Mesh(mesh); // release CPU mesh

    resource::RenderTexture_Handle renderColor = render::CreateRenderTexture_Color(glm::vec2(core::windowWidth,core::windowHeight));
    resource::RenderTexture_Handle renderDepth = render::CreateRenderTexture_Depth(glm::vec2(core::windowWidth,core::windowHeight));

    // std::cout<<"Error end"<<std::endl;
    while(platform::ShouldClose() == false)
    {
        render::CommandBuffer commandBuffer(renderColor,renderDepth,glm::vec3(0.0f,0.0f,0.0f)); // generate command buffer


        // std::cout<<"Editor begin"<<std::endl;

            commandBuffer.Record(meshBuffer,pipeline); // record command buffer

        // std::cout<<"Editor end"<<std::endl;
        commandBuffer.Submit();

        // INFO: UI
        ui::NewFrame();
        {
            // editor::Menu::Render();
            //
            // editor::Hierarchy::Render();
            // editor::Inspector::Render();
            // editor::Asset::Render();
            // editor::Scene::Render(renderColor);
        }

        ui::EndFrame();

        // INFO: Window final render
        render::Swapchain::Present();
    }

     // render::Release();  // Release render resources

     return 0;
 }
