#include "0_core/core.hpp"
#include "2_render/render.hpp"
#include "3_resource/resource.hpp"
#include "4_scene/scene.hpp"

struct RenderBuffer
{
    glm::mat4 model;
    glm::mat4 viewProjection;
};

struct ColorBuffer
{
    glm::vec4 color;
    float padding;
};

int main()
{
    platform::Initialize(glm::ivec2(2560,1440),"SDL3 GPU Test");
    render::Initialize();

    resource::Shader_Handle shader = resource::LoadShader("assets/shaders/3d/fragment.hlsl");
    resource::Model_Handle model = resource::LoadModel("assets/models/cube.gltf");
    resource::Upload_VRAM(model);

    glm::mat4 cubeModelMatrix = core::GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));

    glm::mat4 view = core::GetViewMatrix(glm::vec3(0,0,-5),glm::vec3(0,0,0));
    glm::mat4 projection = core::GetProjectionMatrix(90.0f,16.0f / 9.0f);

    // pipeline
    resource::PipelineInfo pipelineInfo;
    pipelineInfo.canWriteColor = true;
    pipelineInfo.canWriteDepth = false;
    pipelineInfo.cull = core::Culling::Back;

    resource::Pipeline_Handle pipeline = resource::CreatePipeline(shader,pipelineInfo);
    resource::RenderTexture_Handle renderTexture = resource::CreateRenderTexture(glm::ivec2(2560,1440),resource::RenderTextureType::Color);

    RenderBuffer cubeBuffer;
    cubeBuffer.model = core::GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(1,1,1));
    cubeBuffer.viewProjection = projection * view;

    ColorBuffer colorBuffer;
    colorBuffer.color = glm::vec4(1.0f,0.0f,0.0f,1.0f);
    colorBuffer.padding = 0.0f; //padding

    core::UniformBuffer cubeUniform;

    cubeUniform.vertexData = &cubeBuffer;
    cubeUniform.vertexSize = sizeof(cubeBuffer);

    cubeUniform.fragmentData = &colorBuffer;
    cubeUniform.fragmentSize = sizeof(colorBuffer);








    while(platform::ShouldClose() == false)
    {
        render::Clear(renderTexture.id,pipeline.id);

        render::Submit();
    }

    // std::cout<<"Hello World!"<<std::endl;


    return 0;
}
