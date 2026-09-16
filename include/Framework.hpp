#include <SDL3/SDL_error.h>
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <SDL3/SDL.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_shadercross/SDL_shadercross.h>
#include <spirv_cross/spirv_hlsl.hpp>

#include <assimp/Importer.hpp>
#include <assimp/light.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/matrix.hpp>

#include <iostream>
#include <filesystem>
#include <vector>
#include <system_error>
#include <assert.h>
#include <strings.h>
#include <string>
#include <vector>



class Camera
{
private:
    glm::mat4 projection = glm::mat4(0.0f); // Projection matrix
    glm::mat4 view = glm::mat4(0.0f);       // View matrix
    glm::vec3 position = glm::vec3(0.0f, 0.0f,0.0f);
    float aspectRatio = 16.0f / 9.0f; // width / height
    float fov = glm::radians(90.0f);
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 1.0f);


public:

    enum class Type
    {
        Perspective,
        Orthographic
    };

    const Type type = Type::Perspective;

    Camera(glm::vec3 position,glm::vec3 target)
    {
        this->position = position;
        this->target = target;

        projection = glm::perspective(glm::radians(90.0f),aspectRatio,0.1f,1000.0f);
        projection[1][1] *= -1; // Flip Y for SDL3 gpu

        view = glm::lookAt(position,target,glm::vec3(0.0f, 1.0f, 0.0f));
    }


    const glm::mat4 getViewProjection() const
    {
        return projection * view;
    }

    const glm::mat4 getView() const
    {
        return view;
    }

    const glm::mat4 getProjection() const
    {
        return projection;
    }
};


enum class ShaderStage
{
    Vertex,
    Fragment

};

struct Shader;

template <typename type>
struct Handle
{
    explicit Handle(uint32_t handle) : id(handle) { }

    const uint32_t id;
};




Handle<Shader> LoadShader(const char* path);



void Init(const glm::ivec2 windowSize,const char* windowTitle);
bool ShouldClose();
void Close();


