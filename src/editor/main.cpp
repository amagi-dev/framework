#include "4_scene/scene.hpp"


int main()
{
    platform::Initialize(glm::ivec2(2560,1440),"SDL3 GPU Test");
    render::Initialize();


    while(platform::ShouldClose() == false)
    {

    }

    // std::cout<<"Hello World!"<<std::endl;


    return 0;
}
