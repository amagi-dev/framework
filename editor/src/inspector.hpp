#ifndef ___INSPECTOR_HPP___
#define ___INSPECTOR_HPP___

#include "6_scenes/scene.hpp"

#include "imgui.h"
namespace editor
{
    class Inspector
    {
    public:
        Inspector() = default;


        static void Render()
        {
            ImGui::Begin("Inspector");
            {

            }
            ImGui::End();
            }

    private:
    };
}



#endif

