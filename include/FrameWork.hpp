#define GLM_FORCE_DEPTH_ZERO_TO_ONE

#include <SDL3_shadercross/SDL_shadercross.h>
#include <glm/matrix.hpp>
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
    glm::vec3 position = glm::vec3(0.0f, 0.0f,0.0f);
    float aspectRatio = 16.0f / 9.0f; // width / height
    float fov = glm::radians(45.0f);
    
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 1.0f);
    enum class Type
    {
        Perspective,
        Orthographic
    };

    Type type = Type::Perspective;
    
    glm::mat4 GetViewMatrix() const
    {

       
        glm::mat4 projection;
        if(type == Camera::Type::Perspective)
        {
        } 
        else 
        { 
            // not use
//            projection = glm::ortho(-2560 / 2.0f,2560 / 2.0f,-2560 / 2.0f,2560 / 2.0f,0.1f,100.0f);
            //projection = glm::ortho(glm::radians(45.0f),aspectRatio,0.1f,100.0f);
        }
        

        
        glm::mat4 view = glm::lookAt(position,target,glm::vec3(0.0f, 1.0f, 0.0f));
        //projection = glm::perspective(glm::radians(45.0f),aspectRatio,0.1f,100.0f);

        projection = glm::ortho(-2560 / 2.0f,2560 / 2.0f,-1440 / 2.0f,1440 / 2.0f,0.1f,100.0f);

        return projection * view;

    }
};




glm::mat4 GetModelMatrix(const glm::vec3 position,const float eulerAngle,const glm::vec3 scale);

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

struct Texture
{
    const SDL_GPUTexture* texture;
    const int width;
    const int height;
};

struct RenderData
{
    Texture texture;

    struct Matrix
    {
        glm::mat4 modelMatrix;
        glm::mat4 cameraMatrix;
    };

    Matrix matrix;
};


void RegisterCommandBuffer(const std::vector<RenderData> &renderDatas,int pipeline);
int GenPipeline(ShaderFile vertex,ShaderFile fragment);
MeshFile LoadMesh(const std::string& path);
ShaderFile LoadShader(ShaderInfo &info);
bool ShouldClose();

