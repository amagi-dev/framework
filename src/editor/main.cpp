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
    render::Initialize();
    ui::Initialize();

    resource::Image_Handle image = render::LoadImage("assets/textures/grass.png");
    std::cout<<resource::GetImage(image)->pointer<<std::endl;
    // render::Release_Image(image);
    // std::cout<<resource::GetImage(image)->pointer<<std::endl;


    resource::Texture2D_Handle texture = render::LoadTexture2D("assets/textures/grass.png");





    // resource::RenderTexture_Handle h = render::CreateRenderTexture_Color(glm::vec2(core::windowWidth,core::windowHeight),glm::vec4(0.0f,0.0f,0.0f,1.0f));
    // std::cout<<resource::GetRenderTexture(h)->pointer<<std::endl;
    // render::Release_RenderTexture(h);
    // std::cout<<resource::GetRenderTexture(h)->pointer<<std::endl;

    //
    // resource::Mesh_Handle mesh = render::LoadMesh("assets/models/cube.gltf");
    //
    // for(auto m : resource::GetMesh(mesh)->vertices)
    // {
    //     std::cout<<m.position.x <<" , "<<m.position.y <<" , "<< m.position.z<<std::endl;
    // }
    //

    while(platform::ShouldClose() == false)
    {

        // INFO: UI
        ui::NewFrame();
        {
            editor::MenuBar::Render();
        }
        ui::EndFrame();



        // INFO: Window final render
        render::Swapchain::Present();
    }

    // render::Release();  // Release render resources

    return 0;
}
