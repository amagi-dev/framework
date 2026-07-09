#include <SDL3_shadercross/SDL_shadercross.h>

#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>


void Init(glm::ivec2 windowSize,const char* windowTitle);
void Close();

struct ShaderInfo
{
    enum class Stage
    {
        Vertex,
        Fragment,
        Compute
    };
    
    Stage stage;
    
    std::string path;
    int samplerCount;
    int storageTextureCount;
    int storageBufferCount;
    int uniformBufferCount;
};


struct Camera
{
    glm::vec3 position = glm::vec3(0.0f, 0.0f,-5.0f);
    glm::vec2 aspectRatio = glm::vec2(16.0f, 9.0f);
    float fov = glm::radians(45.0f);
    
    glm::vec3 target = glm::vec3(0.0f, 0.0f, -1.0f);
    enum class Type
    {
        Perspective,
        Orthographic
    };

    Type type = Type::Perspective;
    
    glm::mat4 GetViewMatrix() const
    {
        glm::mat4 view = glm::lookAt(
                position,
                target,
                glm::vec3(0.0f, 1.0f, 0.0f)
        );

        float aspect = aspectRatio.x / aspectRatio.y;
       
        glm::mat4 projection;
        if(type == Camera::Type::Perspective)
        {
            projection = glm::perspective(glm::radians(45.0f),aspect,0.1f,100.0f);
        } 
        else 
        { 
            projection = glm::ortho(glm::radians(45.0f),aspect,0.1f,100.0f);
        }
        
        glm::mat4 model = glm::translate(glm::mat4(1.0f),position);
        glm::mat4 wvp = projection * view * model;

        return glm::transpose(wvp); // row major
    }
};

struct ShaderFile
{
    const std::string path;
    const ShaderInfo::Stage stage;
    const int id;
};


struct MeshFile
{
    SDL_GPUBuffer* vertexBuffer;
    SDL_GPUBuffer* indexBuffer;
    const size_t vertexSize = sizeof(float) * 5 * 4;
};

struct VertexDesc
{
    int slot;
    int inputRate;
    int step_rate;
    size_t pitch;
};

struct VertexAttributeDesc
{
    int localtion;
    int format = 2;
    size_t offset;
};

struct CommandBuffer
{
    int vertexBuffer;

};

void RegisterCommandBuffer(const std::vector<MeshFile> &meshes,int pipeline);
int GenPipeline(ShaderFile vertex,ShaderFile fragment);
MeshFile LoadMesh(const std::string& path);
ShaderFile LoadShader(ShaderInfo &info);
bool ShouldClose();

