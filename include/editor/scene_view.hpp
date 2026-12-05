#ifndef ___SCENE_VIEW_HPP___
#define ___SCENE_VIEW_HPP___

#include "3_resource/resource.hpp"
#include "5_scene/scene.hpp"

namespace editor
{
    class SceneView
    {
    public:
        SceneView() = default;




        // void Render(core::Handle<core::RenderTexture_Color> offColor)
        // {
        //
        //     if(ImGui::Begin("Scene View") == true)
        //     {
        //         // // resize case
        //         // ImVec2 size;
        //         // size = ImGui::GetContentRegionAvail();
        //         // scene::Scene::size = glm::vec2(size.x,size.y);
        //         // resource::Resize_RenderTexture_Color(offColor,glm::ivec2(size.x,size.y));
        //         //
        //         // ImTextureID textureID = (ImTextureID)resource::GetRenderTexture_Color(offColor);
        //         // ImGui::Image(textureID,size);
        //     }
        //     ImGui::End();
        //
        // }
        //
    private:
    };
}
#endif
