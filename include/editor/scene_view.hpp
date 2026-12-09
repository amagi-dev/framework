#ifndef ___SCENE_VIEW_HPP___
#define ___SCENE_VIEW_HPP___

#include "3_resource/resource.hpp"
#include "5_scene/scene.hpp"
#include "imgui_internal.h"

namespace editor
{
    class SceneView
    {
    public:
        SceneView() = default;


        static void Render(resource::RenderTexture_Handle renderTexture)
        {

            if(ImGui::Begin("Scene View",NULL,0) == true)
            {
                ImVec2 size;
                size = ImGui::GetContentRegionAvail();
                std::cout<<"Scene View Size: "<<size.x<<","<<size.y<<std::endl;


                ImTextureRef ref = ImTextureRef((ImTextureID)resource::GetRenderTexture(renderTexture)->pointer);
                ImGui::Image(ref,size);

            }
            ImGui::End();

        }

    private:
    };
}
#endif
