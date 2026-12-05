#ifndef ___INSPECTOR_HPP___
#define ___INSPECTOR_HPP___

#include "5_scene/scene.hpp"

namespace editor
{
    class Inspector
    {
    public:
        Inspector() = default;




        void Render()
        {
            ImGui::Begin("Inspector");
            {
                ImGui::Text("Inspector");
            }
            ImGui::End();
        }

    private:
    };
}



#endif

