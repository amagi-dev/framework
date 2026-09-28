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
#include <SDL3_image/SDL_image.h>


#include <SDL3_shadercross/SDL_shadercross.h>

#include <imgui.h>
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

    struct Pipeline{};
    struct Model{};
    struct Shader{};
    struct RenderTexture_Color{};
    struct RenderTexture_Depth{};
    struct RenderTexture_Shadow{};

    template<typename T>
    class Handle
    {
    public:
        Handle(handle h) : id(h)
        {

        }

        handle getId() const
        {
            return id;
        }
    private:
        const handle id;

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

    struct Material
    {
        handle shaderHandle = 0;
        handle textureHandle = 0;

        void* vertexUniformData = NULL;
        void* fragmentUniformData = NULL;

        size_t vertexUniformSize = 0;
        size_t fragmentUniformSize = 0;
    };

    struct RenderData
    {
        handle meshHandle = 0;
        handle shaderHandle = 0;

        Material material;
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
        return glm::perspective(glm::radians(90.0f),16.0f / 9.0f,0.1f,1000.0f);
    }

    inline glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale)
    {
        glm::vec3 rad = glm::radians(anglesDegrees);

        glm::quat qX = glm::angleAxis(rad.x,glm::vec3(1.0f,0.0f,0.0f));
        glm::quat qY = glm::angleAxis(rad.y,glm::vec3(0.0f,1.0f,0.0f));
        glm::quat qZ = glm::angleAxis(rad.z,glm::vec3(0.0f,0.0f,1.0f));

        glm::quat rotation{1.0f,0.0f,0.0f,0.0f};

        // glmのクォータニオンは左手系で、回転の順序はZ->Y->Xです。UnityのようにY->X->Zの順序で回転させたい場合は、以下のように掛け合わせます。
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
