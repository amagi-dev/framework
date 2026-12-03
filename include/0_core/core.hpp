#ifndef ___CORE_HPP___
#define ___CORE_HPP___


#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_timer.h>
// #include <SDL3_image/SDL_image.h>

#include <SDL3_shadercross/SDL_shadercross.h>

#include "box3d/box3d.h"

#include "imgui.h"
#include "ImGuizmo.h"
#include "imconfig.h"
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlgpu3.h>

#include <spirv_cross/spirv.hpp>
#include <spirv_cross/spirv_hlsl.hpp>

#include <assimp/Importer.hpp>
#include <assimp/light.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <memory.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <strings.h>

#include <iostream>
#include <filesystem>
#include <vector>
#include <system_error>
#include <string>
#include <vector>


/*NOTE: Math,Error,Log,Memory
 * */

using handle = unsigned long;
namespace core
{
    // window size
    const int windowWidth =  2560; // width
    const int windowHeight =  1440; // height

    // const int windowWidth =  1920 * 2;
    // const int windowHeight =  1080 * 2;


    struct Command;
    struct Pipeline{};
    struct Model{};
    struct Shader{};
    struct RenderTexture_Color{};
    struct RenderTexture_Depth{};
    struct RenderTexture_Shadow{};
    struct Physics{};

    template<typename T>
    class Handle
    {
    public:
        Handle() = default;

        Handle(handle h) : id(h)
        {

        }

        handle getId() const
        {
            return id;
        }
    private:
        handle id;

    };

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;

    };

    struct Mesh
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
    };

    struct UniformBuffer
    {
        void* vertexData = NULL;
        size_t vertexSize = 0;

        void* fragmentData = NULL;
        size_t fragmentSize = 0;

    };

    enum class Culling
    {
        Front,
        Back,
        None,
    };


    enum class ShaderStage
    {
        Vertex,
        Fragment,
    };

    struct UniformVertex
    {
        glm::mat4 modelMatrix;
        glm::mat4 viewProjection;
    };

    struct UniformFragment
    {
        glm::vec4 color;
    };

    struct Material
    {
        core::Handle<core::Shader> shader;

        UniformVertex uniformVertex;
        UniformFragment uniformFragment;

        core::Handle<core::Pipeline> pipeline;
    };

    struct RenderData
    {
        core::Handle<core::Model> model;
        Material material;
    };


    struct Ray
    {
        glm::vec3 origin = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 direction = glm::vec3(0.0f, 0.0f, 0.0f);  // distance vector
    };

    struct PhysicsData
    {
        b3BodyId bodyId = { };
        b3BodyDef bodyDef = { };
        b3ShapeId shapeId = { };

    };


    inline void Error_Assert(const char* message)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"%s",message);
    }

    inline glm::mat4 GetViewMatrix(const glm::vec3 &position,const glm::vec3 &targetPosition)
    {
        return glm::lookAt(position,targetPosition,glm::vec3(0.0f, 1.0f, 0.0f));
    }

    inline glm::mat4 GetProjectionMatrix(const float fovAngle,const float aspectRatio)
    {
        return glm::perspective(glm::radians(190.0f),aspectRatio,0.1f,1000.0f);
    }

    inline glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale)
    {
        glm::vec3 rad = glm::radians(anglesDegrees);

        glm::quat qX = glm::angleAxis(rad.x,glm::vec3(1.0f,0.0f,0.0f));
        glm::quat qY = glm::angleAxis(rad.y,glm::vec3(0.0f,1.0f,0.0f));
        glm::quat qZ = glm::angleAxis(rad.z,glm::vec3(0.0f,0.0f,1.0f));

        glm::quat rotation{1.0f,0.0f,0.0f,0.0f};

        rotation = qY * qX * qZ;    // Unity style

        glm::mat4 positionMatrix = glm::translate(glm::mat4(1.0f),position);
        glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
        glm::mat4 scaleMatrix    = glm::scale(glm::mat4(1.0f),scale);

        glm::mat4 modelMatrix = positionMatrix * rotationMatrix * scaleMatrix;

        return modelMatrix;
    }


    inline glm::mat4 GetViewProjectionMatrix(const glm::mat4 &projection,const glm::mat4 &view)
    {
        return projection * view;
    }


}



#endif
