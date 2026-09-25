#include "3_resource/resource.hpp"
#include "4_scene/scene.hpp"


int main()
{
    platform::Initialize(glm::ivec2(2560,1440),"SDL3 GPU Test");
    render::Initialize();



    resource::Shader_Handle shader = resource::LoadShader("assets/shaders/3d/fragment.hlsl");

    while(platform::ShouldClose() == false)
    {

    }

    // std::cout<<"Hello World!"<<std::endl;


    return 0;
}
