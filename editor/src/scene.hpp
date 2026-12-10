#ifndef ___SCENE_VIEW_HPP___
#define ___SCENE_VIEW_HPP___

#include "2_resources/resource.hpp"
#include "6_scenes/scene.hpp"


namespace editor
{
    class Scene
    {
    public:
        Scene() = default;

        //
        // static void Render(resource::RenderTexture_Handle renderTexture)
        // {
        //
        //     if(ImGui::Begin("Scene") == true)
        //     {
        //         ImVec2 size;
        //         size = ImGui::GetContentRegionAvail();
        //         ImTextureRef ref = ImTextureRef((ImTextureID)resource::GetRenderTexture(renderTexture)->pointer);
        //         ImGui::Image(ref,size);
        //     }
        //     ImGui::End();
        //
        // }

    private:
    };
}
#endif
