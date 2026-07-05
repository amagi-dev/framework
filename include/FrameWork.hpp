#include <SDL3_shadercross/SDL_shadercross.h>
#include <glm/glm.hpp>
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

struct ShaderFile
{
    const std::string path;
    const ShaderInfo::Stage stage;
    const int id;
};


struct MeshFile
{
    SDL_GPUBuffer* vertexBuffer;
    const size_t vertexSize = sizeof(float) * 2;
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

