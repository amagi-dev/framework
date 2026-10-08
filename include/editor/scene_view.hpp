#ifndef ___SCENE_VIEW_HPP___
#define ___SCENE_VIEW_HPP___

#include "3_resource/resource.hpp"
#include "4_scene/scene.hpp"

namespace editor
{
    class SceneView
    {
    public:
        SceneView() = default;




        void Render(core::Handle<core::RenderTexture_Color> offColor)
        {


            if(ImGui::Begin("Scene View") == true)
            {
                ImVec2 size;
                size = ImGui::GetContentRegionAvail();
                scene::Scene::size = glm::vec2(size.x,size.y);

                // std::cout<<"Size:    "<<size.x<<","<<size.y<<std::endl;

                resource::Resize_RenderTexture_Color(offColor,glm::ivec2(size.x,size.y));

                ImTextureID textureID = (ImTextureID)resource::GetRenderTexture_Color(offColor);
                ImGui::Image(textureID,size);
            }
            ImGui::End();

        }

    private:
    };
}
#endif
