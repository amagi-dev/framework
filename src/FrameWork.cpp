#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

#include <SDL3_shadercross/SDL_shadercross.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>


#include <iostream>
#include <vector>
#include <system_error>

#include "FrameWork.hpp"

static SDL_Window* window = nullptr;
static SDL_GPUDevice* device = nullptr;
static SDL_Renderer* renderer = nullptr;


class Resource
{

private:
    struct Shader
    {
        const std::string path;
        const ShaderInfo::Stage type;
        SDL_GPUShader* const program;
    };
    
    struct Mesh
    {
        const std::string path;
        const int id;
    };

    static std::vector<Shader> shaders;
    static std::vector<SDL_GPUGraphicsPipeline*> pipelines;

public:
    
    static int SetShader(const std::string& path,ShaderInfo::Stage stage,SDL_GPUShader* program)
    {
        shaders.push_back({path,stage,program});

        return (int)shaders.size();
    }

    static int SetPipeline(SDL_GPUGraphicsPipeline* pipeline)
    {
        pipelines.push_back(pipeline);

        return pipelines.size();
    }

    static SDL_GPUShader* GetShader(int id)
    {

        return shaders.at(id - 1).program;
    }
    

    static void DeleteShader()
    {
        for (const auto& shader : shaders)
        {
            SDL_ReleaseGPUShader(device,shader.program);
        }

        shaders.clear();
    }

    static SDL_GPUGraphicsPipeline* GetPipeline(int id)
    {
        return pipelines.at(id - 1);
    }

};

std::vector<Resource::Shader> Resource::shaders;
std::vector<SDL_GPUGraphicsPipeline*> Resource::pipelines;


MeshFile LoadMesh(const std::string& path)
{
    /*
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cerr << "Assimp error: " << importer.GetErrorString() << std::endl;
        return MeshFile{path, -1};
    }

    aiMesh* assimpMesh = scene->mMeshes[0];

    
    uint32_t vertexDataSize = assimpMesh->mNumVertices * sizeof(aiVector3D);
    uint32_t indexCount = assimpMesh->mNumFaces * 3;
    uint32_t indexDataSize = indexCount * sizeof(uint32_t);
    
    */



    typedef struct Vertex 
    {
        float x, y;
    } Vertex;

    // std::cout<<sizeof(Vertex)<<std::endl;
    // std::cout<<sizeof(float)<<std::endl;

    Vertex triangleVertices[3] = {
        {  0.0f,  0.5f,  }, 
        { -0.5f, -0.5f,  }, 
        {  0.5f, -0.5f,  }  
    };

    //upload vertex data to GPU buffer
    SDL_GPUBufferCreateInfo buffer_info;
    SDL_zero(buffer_info);

    buffer_info.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    buffer_info.size = sizeof(triangleVertices);

    SDL_GPUBuffer* vertex_buffer = SDL_CreateGPUBuffer(device,&buffer_info);

    SDL_GPUTransferBufferCreateInfo transfer_info;
    SDL_zero(transfer_info);
    
    transfer_info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    transfer_info.size = sizeof(triangleVertices);

    SDL_GPUTransferBuffer* transfer_buffer = SDL_CreateGPUTransferBuffer(device,&transfer_info);
    void* data_ptr = SDL_MapGPUTransferBuffer(device,transfer_buffer,false);

    SDL_memcpy(data_ptr,triangleVertices,sizeof(triangleVertices));
    SDL_UnmapGPUTransferBuffer(device,transfer_buffer);
    SDL_GPUCommandBuffer* upload_cmd = SDL_AcquireGPUCommandBuffer(device);
    SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(upload_cmd);

    SDL_GPUTransferBufferLocation src_location = {};
    src_location.transfer_buffer = transfer_buffer;
    src_location.offset = 0;

    SDL_GPUBufferRegion dst_region = {};
    dst_region.buffer = vertex_buffer;
    dst_region.offset = 0;
    dst_region.size = sizeof(triangleVertices);

    SDL_UploadToGPUBuffer(copy_pass,&src_location,&dst_region,false);
    SDL_EndGPUCopyPass(copy_pass);
    if(SDL_SubmitGPUCommandBuffer(upload_cmd) == false) 
    {
        SDL_Log("Failed to submit command buffer: %s", SDL_GetError());
        SDL_Quit();
    }

    SDL_ReleaseGPUTransferBuffer(device,transfer_buffer);


    return MeshFile{vertex_buffer};
}

void RegisterCommandBuffer(const std::vector<MeshFile> &meshes,int pipeline)
{
    
    SDL_GPUCommandBuffer* cmd_buffer = SDL_AcquireGPUCommandBuffer(device);
    if (!cmd_buffer) 
    {
        SDL_Log("Failed to acquire command buffer: %s", SDL_GetError());

        SDL_Quit();
    }

    SDL_GPUTexture* swapchain_texture;
    if (!SDL_AcquireGPUSwapchainTexture(cmd_buffer, window, &swapchain_texture, NULL, NULL)) 
    {
        SDL_Log("Failed to acquire swapchain texture: %s", SDL_GetError());
        SDL_SubmitGPUCommandBuffer(cmd_buffer); 

        SDL_Quit();
    }

    if (swapchain_texture != NULL) 
    {
        SDL_GPUColorTargetInfo color_target_info = {0};
        color_target_info.texture = swapchain_texture;
        color_target_info.clear_color.r = 0.2f; 
        color_target_info.clear_color.g = 0.4f; 
        color_target_info.clear_color.b = 0.6f; 
        color_target_info.clear_color.a = 1.0f; 
        color_target_info.load_op = SDL_GPU_LOADOP_CLEAR;
        color_target_info.store_op = SDL_GPU_STOREOP_STORE;

        SDL_GPURenderPass* render_pass = SDL_BeginGPURenderPass(cmd_buffer,&color_target_info,1,NULL);
        SDL_GPUCommandBuffer* cmd_buffer = SDL_AcquireGPUCommandBuffer(device);

        SDL_BindGPUGraphicsPipeline(render_pass,Resource::GetPipeline(pipeline));

        //std::cout<<Resource::GetPipeline(pipeline)<<std::endl;
        
        for (const auto& mesh : meshes)
        {
            SDL_GPUBufferBinding vertex_binding;
            vertex_binding.buffer = mesh.vertexBuffer;
            vertex_binding.offset = 0;
            SDL_BindGPUVertexBuffers(render_pass,0,&vertex_binding,1);    
            SDL_DrawGPUPrimitives(render_pass, 3, 1, 0, 0); 


        }

        SDL_EndGPURenderPass(render_pass);        
    }

    SDL_SubmitGPUCommandBuffer(cmd_buffer);



}

// SDL_GPUVertexAttribute attribute_desc[1];
// SDL_GPUVertexBufferDescription buffer_desc[1];


int GenPipeline(ShaderFile vertex,ShaderFile fragment)
{
    SDL_GPUVertexAttribute attribute_desc[1];
    SDL_GPUVertexBufferDescription buffer_desc[1];


    buffer_desc[0].slot = 0;
    buffer_desc[0].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    buffer_desc[0].instance_step_rate = 0;
    buffer_desc[0].pitch = sizeof(float) * 2;

    attribute_desc[0].location = 0;
    attribute_desc[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
    attribute_desc[0].offset = 0;

    SDL_GPUVertexInputState vertex_input_state;
    vertex_input_state.vertex_buffer_descriptions = buffer_desc;
    vertex_input_state.num_vertex_buffers = 1;
    vertex_input_state.vertex_attributes = attribute_desc;
    vertex_input_state.num_vertex_attributes = 1;

    

    SDL_GPUGraphicsPipelineCreateInfo pipeline_info;
    SDL_zero(pipeline_info);
    
    pipeline_info.vertex_shader = Resource::GetShader(vertex.id);
    pipeline_info.fragment_shader = Resource::GetShader(fragment.id);

    SDL_GPUColorTargetDescription color_target_desc;
    SDL_zero(color_target_desc);

    color_target_desc.format = SDL_GetGPUSwapchainTextureFormat(device,window);


    pipeline_info.target_info.color_target_descriptions = &color_target_desc;
    pipeline_info.target_info.num_color_targets = 1;
    pipeline_info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pipeline_info.vertex_input_state = vertex_input_state;

    SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device,&pipeline_info);
    

        //SDL_Log("%s", SDL_GetError());


    return Resource::SetPipeline(pipeline);

}

void Init(glm::ivec2 windowSize,const char* windowTitle)
{

    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
    //SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland,x11");
    SDL_SetHint(SDL_HINT_RENDER_GPU_DEBUG, "1"); // "0" で無効
                                              //
    if(SDL_Init(SDL_INIT_VIDEO) == false) 
    {
        std::cerr << "SDL3 init faild: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
    window = SDL_CreateWindow(windowTitle,windowSize.x,windowSize.y,flags);

    if (window == nullptr)
    {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
    }

    SDL_SetWindowBordered(window,true);


    // SDL_PropertiesID props = SDL_CreateProperties();
    // SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, true);
    // device = SDL_CreateGPUDeviceWithProperties(props);
    
    device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXBC,true,NULL);

    if (device == nullptr)
    {
        std::cerr << "GPU Device creation failed: " << SDL_GetError() << std::endl;
        SDL_Log("GPU Device creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
    
    if(SDL_ClaimWindowForGPUDevice(device,window) == false) 
    {
        std::cerr <<"Claim window creation failed: " << SDL_GetError() << std::endl;
        SDL_Log("Claim window failed: %s", SDL_GetError());
        SDL_DestroyGPUDevice(device);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
}


ShaderFile LoadShader(ShaderInfo &info)
{
    size_t size;
    char* source = nullptr;
    source = (char*)SDL_LoadFile(info.path.c_str(),&size);
    if (source == nullptr) 
    {
        SDL_Log("Failed to open HLSL file: %s",info.path.c_str());
    }

    SDL_ShaderCross_HLSL_Info hlsl;
    
    SDL_zero(hlsl);

    hlsl.source = source;
    hlsl.entrypoint = "main";

    if(info.stage == ShaderInfo::Stage::Vertex)
    {
        hlsl.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX;
    } 
    else if (info.stage == ShaderInfo::Stage::Fragment)
    {
        hlsl.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT;
    } 
    else 
    {
        SDL_Quit();
    }

    void* spirv = SDL_ShaderCross_CompileSPIRVFromHLSL(&hlsl,&size);
    
    SDL_GPUShaderCreateInfo shaderInfo; 
    SDL_zero(shaderInfo);

    shaderInfo.format = SDL_GPU_SHADERFORMAT_SPIRV; 

    if(hlsl.shader_stage == SDL_SHADERCROSS_SHADERSTAGE_VERTEX) 
    {
        shaderInfo.stage = SDL_GPU_SHADERSTAGE_VERTEX; 
    } 
    else if(hlsl.shader_stage == SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT) 
    {
        shaderInfo.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
    }
    else 
    {
        SDL_Log("Unsupported shader stage");
        SDL_Quit();
    
    }
    
    shaderInfo.code = (const Uint8*)spirv;           
    shaderInfo.code_size = size;                  
    shaderInfo.entrypoint = "main";
    shaderInfo.num_samplers = info.samplerCount;
    shaderInfo.num_storage_textures = info.storageTextureCount;
    shaderInfo.num_storage_buffers = info.storageBufferCount;
    shaderInfo.num_uniform_buffers = info.uniformBufferCount;

    SDL_GPUShader* shader = nullptr;
    shader = SDL_CreateGPUShader(device,&shaderInfo);
    
    if(shader == nullptr) 
    {
        SDL_Log("Failed to create GPU shader: %s",SDL_GetError());
        SDL_Quit();
    }
    
    int id = Resource::SetShader(info.path,info.stage,shader);

    return ShaderFile{info.path.c_str(),info.stage,id};
}

//閉じるべきか？
bool ShouldClose()
{
    SDL_Event event;

    while(SDL_PollEvent(&event)) 
    {
        if(event.key.scancode == SDL_SCANCODE_ESCAPE)
        {
            return true;
        }
    }

    return false;
}


void Close()
{
    Resource::DeleteShader();
    SDL_ReleaseWindowFromGPUDevice(device,window);
    SDL_DestroyGPUDevice(device);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
