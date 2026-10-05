#ifndef ___SCENE_HPP___
#define ___SCENE_HPP___

#include "0_core/core.hpp"
#include "2_render/render.hpp"
#include "2_physics/physics.hpp"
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

    struct Entity
    {
        Transform transform;
        core::Handle<core::Model> model;
        core::Material material;
        core::Handle<core::PhysicsData> physics;
    };


    class Scene
    {
    public:

        // Editor resrouces
        Scene()
        {





        };

        inline static glm::vec3 position = glm::vec3(0.0f,0.0f,0.0f);
        inline static glm::vec3 target = glm::vec3(0.0f,0.0f,-1.0f);
        inline static glm::vec2 size = glm::vec2(core::windowWidth,core::windowHeight);

        static glm::mat4 GetViewProjection()
        {
            std::cout<<"GetViewProjection():    "<<size.x<<","<<size.y<<std::endl;

            return core::GetViewProjectionMatrix(core::GetProjectionMatrix(90.0f,size.x / size.y),core::GetViewMatrix(position,target));
        }

        static void AddCube(const glm::vec3 &position,const glm::vec3 color)
        {
            Entity data;

            data.material.shader = resource::LoadShader("assets/shaders/3d/fragment.hlsl");
            data.material.pipeline = resource::CreatePipeline(data.material.shader);

            data.material.uniformVertex.modelMatrix = core::GetModelMatrix(position,glm::vec3(0.0f,0.0f,0.0f),glm::vec3(1.0f,1.0f,1.0f));
            data.material.uniformVertex.viewProjection = GetViewProjection();


            data.material.uniformFragment.color = glm::vec4(color.x,color.y,color.z,1.0f);

            data.model = resource::LoadModel("assets/models/cube.gltf");

            data.transform = {position,glm::vec3(0.0f,0.0f,0.0f),glm::vec3(1.0f,1.0f,1.0f)};
            data.physics = physics::Add_Box(position,1.0f);

            objects.emplace_back(data);
        }

        static void Update()
        {

            for(Entity &data : objects)
            {
                data.material.uniformVertex.viewProjection = GetViewProjection();
            }

        }

        static void Render(render::CommandBuffer &command)
        {
            for(const Entity &data : objects)
            {
                command.Record(data.model,data.material);
            }

        }


    private:
        inline static std::vector<Entity> objects;
    };



}

#endif


