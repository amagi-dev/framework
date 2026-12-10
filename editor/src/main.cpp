#include "0_core/core.hpp"
#include "2_resources/resource.hpp"
#include "6_scenes/scene.hpp"

#include "asset.hpp"
#include "menu_bar.hpp"
#include "inspector.hpp"
#include "hierarchy.hpp"
#include "scene.hpp"

#include "imgui.h"
int main()
{

    return 0;
}
//
// int main()
// {
//     // initialize
//     platform::Initialize(glm::ivec2(core::windowWidth,core::windowHeight),"SDL3 GPU Test"); // ploatform
//     render::Initialize();                                                                   // render
//     ui::Initialize();                                                                       // UI
//
//     // resource::Shader_Handle vertex = render::LoadShader("assets/shaders/3d/basic.hlsl",resource::StageType::Vertex);
//     // resource::Shader_Handle fragment = render::LoadShader("assets/shaders/3d/basic.hlsl",resource::StageType::Fragment);
//     //
//     // resource::Pipeline_Handle pipeline = render::CreatePipeline(vertex,fragment,true,true,resource::CullMode::Back);
//     //
//     // resource::Mesh_Handle mesh = render::LoadMesh("assets/models/cube.gltf");
//     // resource::MeshBuffer_Handle meshBuffer = render::Upload_Mesh(mesh); // upload VRAM
//     //
//     // render::Release_Mesh(mesh); // release CPU mesh
//     //
//     // resource::RenderTexture_Handle renderColor = render::CreateRenderTexture_Color(glm::vec2(core::windowWidth,core::windowHeight));
//     // resource::RenderTexture_Handle renderDepth = render::CreateRenderTexture_Depth(glm::vec2(core::windowWidth,core::windowHeight));
//
//
//
//     while(platform::ShouldClose() == false)
//     {
//         // render::CommandBuffer commandBuffer(renderColor,renderDepth,glm::vec3(0.0f,0.0f,0.0f)); // generate command buffer
//         //
//         // commandBuffer.Record(meshBuffer,pipeline); // record command buffer
//         //
//         // commandBuffer.Submit();
//         //
//         // // INFO: UI
//         ui::NewFrame();
//         {
//         //     editor::MenuBar::Render();
//         //
//         //
//         //
//         //     editor::Hierarchy::Render();
//         //     editor::Inspector::Render();
//         //     editor::Asset::Render();
//         //
//         //     editor::Scene::Render(renderColor);
//         //
//         //
//         //
//          }
//         ui::EndFrame();
//         //
//         //
//         //
//         // // INFO: Window final render
//         render::Swapchain::Present();
//     }
//
//     // render::Release();  // Release render resources
//
//     return 0;
// }
