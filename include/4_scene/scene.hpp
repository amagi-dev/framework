#ifndef ___SCENE_HPP___
#define ___SCENE_HPP___

#include "3_resource/resource.hpp"
#include "ImVectorEditor.h"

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

    struct Camera
    {
        float fov = 90.0f;
        float near = 0.1f;
        float far = 300.0f;
    };

    struct Mesh_Render
    {
        // MeshHandle handle;
        int handleTest = 0;
    };

    struct Actor
    {
        Transform transform;
        Mesh_Render meshRender;
    };

    struct MainCamera
    {
        Transform transform;
        Mesh_Render meshRender;
        Camera camera;
    };

}

#endif


