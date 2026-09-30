#ifndef ___SCENE_HPP___
#define ___SCENE_HPP___

#include "0_core/core.hpp"
#include "2_render/render.hpp"
#include "2_render/ui.hpp"
#include "3_resource/resource.hpp"
#include "ImVectorEditor.h"
#include "imgui_internal.h"

#include <vector>
#include <string>

namespace scene
{
    struct Transform
    {
        glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 rotation = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);
    };

    struct Object
    {
        core::Handle<core::Shader> shader;
        core::Handle<core::Model> model;

        core::RenderData  renderData;
        core::Material material;
        Transform transform;
    };


    class Scene
    {
    public:

        // Editor resrouces
        Scene()
        {

        };


        void AddCube(glm::vec3 position)
        {

        }


    private:
        std::vector<Object> objects;
    };



}

#endif


