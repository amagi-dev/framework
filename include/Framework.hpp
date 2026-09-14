#define GLM_FORCE_DEPTH_ZERO_TO_ONE //SDL vulkanで必須

#include <SDL3_shadercross/SDL_shadercross.h>

#include <glm/matrix.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>


struct ShaderInfo
{
    enum class Stage
    {
        Vertex,
        Fragment,
        Compute,
        Invalid
    };

    Stage stage;

    std::string path;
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

    glm::mat4 GetCameraMatrix() const
    {
        glm::mat4 projection;
        if(type == Camera::Type::Perspective)
        {
            projection = glm::perspective(glm::radians(45.0f),aspectRatio,0.1f,100.0f);
        }
        else
        {
            SDL_Log("Orthographic projection is not implemented yet.");
            SDL_Quit();
        }

        glm::mat4 view = glm::lookAt(position,target,glm::vec3(0.0f, 1.0f, 0.0f));

        return projection * view;

    }
};

//Mesh
struct MeshFile
{
    SDL_GPUBuffer* vertexBuffer = nullptr;
    SDL_GPUBuffer* indexBuffer = nullptr;
    const size_t vertexSize = sizeof(float) * 5 * 4;
};

struct VertexDesc
{
    int slot = 0;
    int inputRate = 0;
    int step_rate = 0;
    size_t pitch = (size_t)0;
};

struct VertexAttributeDesc
{
    int localtion = 0;
    int format = 2;
    size_t offset = (size_t)0;
};

struct CommandBuffer
{
    int vertexBuffer = 0;
};

struct TextureHandle
{
    uint32_t id = 0;
    const int width = 0;
    const int height = 0;
    const int channels = 0;
};

struct ShaderHandle
{
    uint32_t id = 0;
    const std::string path = (std::string)"";
    const ShaderInfo::Stage stage = ShaderInfo::Stage::Invalid;
};

struct PipelineHandle
{
    uint32_t id = 0;
};

struct ModelHandle
{
    uint32_t id = 0;
};


struct RenderData
{
    std::vector<TextureHandle> textureBinds = {};

    struct Matrix
    {
        glm::mat4 modelMatrix = glm::mat4(0.0f);
        glm::mat4 cameraMatrix = glm::mat4(0.0f);
    };

    Matrix matrix = {};

    ModelHandle modelHandle = {};
};


// SDL_GPUにそのまま渡すための頂点構造体
struct Vertex
{
    float position[3] = {0.0f, 0.0f, 0.0f};
    float normal[3] = {0.0f, 0.0f, 0.0f};
    float texcoord[2] = {0.0f, 0.0f};
};

struct Mesh
{
    std::vector<Vertex> vertices = {};
    std::vector<uint32_t> indices = {};
    unsigned int drawIndexCount = 0;
    SDL_GPUBuffer* vertexBuffer = nullptr;
    SDL_GPUBuffer* indexBuffer = nullptr;
};

void Init(glm::ivec2 windowSize,const char* windowTitle);
void Close();
bool loadGLTF(const std::string& path,std::vector<Mesh>& outMeshes);
glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale);
void RecordCommand(const std::vector<RenderData> &renderDatas,const PipelineHandle &pipeline);
PipelineHandle CreatePipeline(ShaderHandle vertex,ShaderHandle fragment);
const ShaderHandle LoadShader(ShaderInfo &info);
TextureHandle LoadTexture(const char* filePath);
ModelHandle LoadModel(const std::string& path);
bool UploadModel(ModelHandle modelHandle);
bool ShouldClose();
