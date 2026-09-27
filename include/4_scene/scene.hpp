#ifndef ___SCENE_HPP___
#define ___SCENE_HPP___

#include "2_render/render.hpp"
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
        resource::Shader_Handle shader;
        resource::Model_Handle model;

        core::RenderData  renderData;
        core::Material material;
        Transform transform;
    };


    class Render : public render::Scene
    {
    public:
        Render()
        {
            objects.push_back(Object{});
            objects.end().shader = resource::LoadShader("assets/shaders/3d/fragment.hlsl");



        };

        virtual void Add(core::RenderData &data) override
        {
            renderDatas.push_back(data);


        }
    private:
        std::vector<Object> objects;
    };



}

#endif


