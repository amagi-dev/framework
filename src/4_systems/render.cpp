#include "0_core/core.hpp"
#include "1_platform/platform.hpp"
#include "3_resource/resource.hpp"
#include "4_systems/render.hpp"

#include "imgui.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_image/SDL_image.h>
// #include "0_core/core.hpp"


namespace render
{
    // data
////
//    static std::vector<core::Handle<Texture>> modeltextures;
//    static std::vector<Shader> shaders;
//    static std::vector<Pipeline> pipelines;
//    static std::vector<Mesh> meshBuffers;
//
//    static std::vector<CommandBuffer> commandBuffers;
//
    static SDL_GPUDevice* device = NULL;

    const SDL_GPUDevice* GetDevice()
    {
        return device;
    }


    //
    // void Release_RenderTexture(const core::Handle<core::RenderTexture_Color> &handle)
    // {
    //     SDL_ReleaseGPUTexture(device,renderTextureColors.at(handle.getId()).texture);
    //     renderTextureColors.at(handle.getId()).texture = NULL;
    // }
    //
    // glm::ivec2 GetRenderTexture_ColorSize(const core::Handle<core::RenderTexture_Color> &handle)
    // {
    //     return renderTextureColors.at(handle.getId()).size;
    // }
//
//     static std::vector<core::Handle<Texture>> renderTextures;   // handle list


    void Release_RenderTexture(resource::RenderTexture_Handle &handle)
    {
        SDL_ReleaseGPUTexture(device,resource::GetRenderTexture(handle)->pointer);
        ((resource::RenderTexture*)resource::GetRenderTexture(handle))->pointer = NULL;
    }

    resource::RenderTexture_Handle CreateRenderTexture_Color(const glm::vec2 &size,const glm::vec4 &color)
    {
        SDL_GPUTexture* texture = NULL;
        SDL_GPUTextureCreateInfo info = {};
        SDL_GPUColorTargetInfo colorTargetInfo = {};
        SDL_zero(colorTargetInfo);
        SDL_zero(info);

        info.type = SDL_GPU_TEXTURETYPE_2D;
        info.format = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;     // 16 bit float RGBA
        info.width = size.x;                                        // size width
        info.height = size.y;                                       // size height
        info.layer_count_or_depth = 1;
        info.num_levels = 1;
        info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;

        texture = SDL_CreateGPUTexture(device,&info);
        if(texture == NULL)
        {
            SDL_Log("CreateRenderTexture_Color(): %s",SDL_GetError());
            SDL_Quit();
        }

        colorTargetInfo.texture = texture;                                          // target is color texture
        colorTargetInfo.clear_color = (SDL_FColor){ color.x,color.y,color.z,1.0f }; // clear color
        colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;                             // begin clear
        colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;                           // save result at end

        resource::RenderTexture renderTexture = {texture,resource::RenderTexture::Format::Color,size,4};
        return resource::SetRenderTexture(renderTexture);
    }



    resource::RenderTexture_Handle CreateRenderTexture_Depth(const glm::vec2 &size)
    {
        SDL_GPUTexture* texture = NULL;
        SDL_GPUTextureCreateInfo info = {};
        SDL_GPUDepthStencilTargetInfo depthInfo = {};
        SDL_zero(depthInfo);
        SDL_zero(info);

        info.type = SDL_GPU_TEXTURETYPE_2D;
        info.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;  // 32 bit float
        info.width = size.x;                            // size width
        info.height = size.y;                           // size height
        info.layer_count_or_depth = 1;
        info.num_levels = 1;
        info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;

        texture = SDL_CreateGPUTexture(device,&info);
        if(texture == NULL)
        {
            SDL_Log("CreateRenderTexture_Depth(): %s",SDL_GetError());
            SDL_Quit();
        }

        depthInfo.texture = texture;                    // depth texture
        depthInfo.clear_depth = 1.0f;                   // clear depth value
        depthInfo.load_op = SDL_GPU_LOADOP_CLEAR;
        depthInfo.store_op = SDL_GPU_STOREOP_DONT_CARE;

        resource::RenderTexture renderTexture = {texture,resource::RenderTexture::Format::Depth,size,1};
        return resource::SetRenderTexture(renderTexture);
    }

    // laod
    resource::Image_Handle LoadImage(const char* const path)
    {
        resource::Image image;
        image.pointer = IMG_Load(path);
        if (image.pointer == NULL)
        {
            SDL_Log("IMG_Load failed: %s", SDL_GetError());
            SDL_Quit();
        }

        SDL_Surface *rgba = SDL_ConvertSurface(image.pointer,SDL_PIXELFORMAT_RGBA8888);

        SDL_DestroySurface(image.pointer);
        image.pointer = rgba;

        if (rgba == NULL)
        {
            SDL_Log("SDL_ConvertSurface failed: %s", SDL_GetError());
            SDL_Quit();
        }

        return resource::SetImage(image);
    }

    // release image
    void Release_Image(resource::Image_Handle &handle)
    {
        resource::Image img = { };
        resource::Image* image = (resource::Image*)resource::GetImage(handle);
        SDL_DestroySurface(image->pointer);
        image->pointer = NULL;
        *image = img;
    }

    resource::Texture2D_Handle LoadTexture2D(const char* const path)
    {
        resource::Texture2D data;

        SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
        SDL_GPUCopyPass *copyPass = SDL_BeginGPUCopyPass(command);

        if (copyPass == NULL)
        {
            SDL_CancelGPUCommandBuffer(command);
        }

        data.pointer = IMG_LoadGPUTexture(device,copyPass,path,&data.size.x,&data.size.y);

        SDL_EndGPUCopyPass(copyPass);
        if (data.pointer == NULL)
        {
            SDL_CancelGPUCommandBuffer(command);
        }

        if(SDL_SubmitGPUCommandBuffer(command) == false)
        {
            SDL_Log("SDL_SubmitGPUCommandBuffer failed: %s", SDL_GetError());
            SDL_Quit();
        }

        return resource::SetTexture2D(data);
    }

    void Release_Texture2D(resource::Texture2D_Handle &handle)
    {
        resource::Texture2D *tex = (resource::Texture2D*)resource::GetTexture2D(handle);
        SDL_ReleaseGPUTexture(device,tex->pointer);
        tex->pointer = NULL;
    }


/*
    core::Handle<core::RenderTexture_Shadow> CreateRenderTexture_Shadow(const float size)
    {
        SDL_GPUTexture* texture = NULL;
        SDL_GPUTextureCreateInfo info = {};
        SDL_GPUDepthStencilTargetInfo depthInfo = {};
        SDL_zero(depthInfo);
        SDL_zero(info);

        info.type = SDL_GPU_TEXTURETYPE_2D;
        info.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;  // 32 bit float
        info.width = size;                              // size width
        info.height = size;                             // size height
        info.layer_count_or_depth = 1;
        info.num_levels = 1;
        info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;

        texture = SDL_CreateGPUTexture(device,&info);
        if(texture == NULL)
        {
            SDL_Log("CreateRenderTexture_Depth(): %s",SDL_GetError());
            SDL_Quit();
        }

        depthInfo.texture = texture;                    // depth texture
        depthInfo.clear_depth = 1.0f;                   // clear depth value
        depthInfo.load_op = SDL_GPU_LOADOP_CLEAR;
        depthInfo.store_op = SDL_GPU_STOREOP_DONT_CARE;

        renderTextureShadows.emplace_back(RenderTexture_Shadow{texture,size});
        return core::Handle<core::RenderTexture_Shadow>(renderTextureShadows.size() - 1);
    }

*/
//
//
//
//
//
//     SDL_GPUShader *const CompileShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const core::ShaderStage stage)
//     {
//         SDL_GPUShader* program = NULL;
//
//         size_t size = source.size();
//         SDL_ShaderCross_HLSL_Info hlsl = { };
//         SDL_zero(hlsl);
//
//         hlsl.source = source.c_str();
//         hlsl.props = SDL_CreateProperties();
//
//         if(stage == core::ShaderStage::Vertex)
//         {
//             hlsl.entrypoint = "Vertex_Main";
//             hlsl.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX;
//         }
//         else if(stage == core::ShaderStage::Fragment)
//         {
//             hlsl.entrypoint = "Fragment_Main";
//             hlsl.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT;
//         }
//
//         if(hlsl.entrypoint == NULL)
//         {
//             SDL_Log("CompileShader(): %s",SDL_GetError());
//             SDL_Quit();
//         }
//
//         void* spirv = SDL_ShaderCross_CompileSPIRVFromHLSL(&hlsl,&size);
//         if(spirv == NULL)
//         {
//             SDL_Log("CompileShader(): %s",SDL_GetError());
//             SDL_Quit();
//         }
//
//         SDL_PropertiesID props = SDL_CreateProperties();
//         SDL_ShaderCross_GraphicsShaderMetadata *metadata = SDL_ShaderCross_ReflectGraphicsSPIRV((Uint8*)spirv,size,props);
//
//         if(metadata == NULL)
//         {
//             SDL_Log("CompileShader(): %s",SDL_GetError());
//             SDL_Quit();
//         }
//
//         SDL_GPUShaderCreateInfo shaderInfo;
//         SDL_zero(shaderInfo);
//
//         shaderInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;
//
//         if(stage == core::ShaderStage::Vertex)
//         {
//             shaderInfo.entrypoint = "Vertex_Main";
//             shaderInfo.stage = SDL_GPU_SHADERSTAGE_VERTEX;
//         }
//         else if(stage == core::ShaderStage::Fragment)
//         {
//             shaderInfo.entrypoint = "Fragment_Main";
//             shaderInfo.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
//         }
//
//         if(shaderInfo.entrypoint == NULL)
//         {
//             SDL_Log("CompileShader(): %s",SDL_GetError());
//             SDL_Quit();
//         }
//
//         shaderInfo.code = (const Uint8*)spirv;
//         shaderInfo.code_size = size;
//         shaderInfo.num_samplers = metadata->resource_info.num_samplers;
//         shaderInfo.num_storage_textures = metadata->resource_info.num_storage_textures;
//         shaderInfo.num_storage_buffers = metadata->resource_info.num_storage_buffers;
//         shaderInfo.num_uniform_buffers = metadata->resource_info.num_uniform_buffers;
//
//         // std::cout<< metadata->inputs[0].vector_type <<" " <<metadata->inputs[0].vector_size<<std::endl;
//
//         program = SDL_CreateGPUShader(device,&shaderInfo);
//         if(program == NULL)
//         {
//             SDL_Log("CompileShader(): %s",SDL_GetError());
//             SDL_Quit();
//         }
//         *metadata_out = *metadata;
//         return program;
//     }
//
//     core::Handle<core::Shader> CreateShader(const std::string &source)
//     {
//         SDL_ShaderCross_GraphicsShaderMetadata vertexMetadata = { };
//         SDL_ShaderCross_GraphicsShaderMetadata fragmentMetadata = { };
//
//         SDL_GPUShader *const vertexShader = CompileShader(&vertexMetadata,source,core::ShaderStage::Vertex);
//         SDL_GPUShader *const fragmentShader = CompileShader(&fragmentMetadata,source,core::ShaderStage::Fragment);
//
//         render::shaders.emplace_back(render::Shader{vertexShader,fragmentShader});
//         return core::Handle<core::Shader>(render::shaders.size() - 1);
//     }
//
//
//     core::Handle<core::Pipeline> CreatePipelineState(const core::Handle<core::Shader> &shader,const bool isWriteColor,const bool isWriteDepth,const core::Culling cull)
//     {
//         SDL_GPUVertexAttribute attribute[3];
//         SDL_GPUVertexBufferDescription description;
//
//         // Descriptions
//         SDL_zero(description);
//         description.slot = 0;
//         description.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
//         description.instance_step_rate = 0;
//         description.pitch = sizeof(float) * 8; // one vertex consists of 8 floats (X, Y, Z, U, V, NormalX, NormalY, NormalZ)
//
//         // Position
//         SDL_zero(attribute[0]);
//         attribute[0].location = 0;
//         attribute[0].buffer_slot = 0;
//         attribute[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
//         attribute[0].offset = 0;
//
//         // Normalize
//         SDL_zero(attribute[1]);
//         attribute[1].location = 1;
//         attribute[1].buffer_slot = 0;
//         attribute[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
//         attribute[1].offset = sizeof(float) * 3;
//
//         // UV
//         SDL_zero(attribute[2]);
//         attribute[2].location = 2;
//         attribute[2].buffer_slot = 0;
//         attribute[2].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
//         attribute[2].offset = sizeof(float) * 6;
//
//         // Vertex input state from the descriptions
//         SDL_GPUVertexInputState input;
//         SDL_zero(input);
//         input.vertex_buffer_descriptions = &description;
//         input.num_vertex_buffers = 1;
//         input.vertex_attributes = attribute;
//         input.num_vertex_attributes = 3;   // attribute type count : position and uv and normal
//
//
//         // Color target description
//         SDL_GPUColorTargetDescription colorDescription;
//         SDL_zero(colorDescription);
//         colorDescription.blend_state.enable_blend = false; // Alpha blend
//         colorDescription.format = SDL_GetGPUSwapchainTextureFormat(device,platform::GetWindow());
//
//         SDL_GPUGraphicsPipelineCreateInfo pipelineInfo;
//         SDL_zero(pipelineInfo);
//
//         // Shader program set
//         pipelineInfo.vertex_shader = (SDL_GPUShader*)shaders.at(shader.getId()).vertex;
//         pipelineInfo.fragment_shader = (SDL_GPUShader*)shaders.at(shader.getId()).fragment;
//
//         pipelineInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
//         pipelineInfo.vertex_input_state = input;
//         pipelineInfo.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
//
//
//         // This function:
//         // core::Handle<core::Pipeline> CreatePipelineState(const core::Handle<core::Shader> &shader,const bool isWriteColor,const bool isWriteDepth,const core::Culling cull)
//
//         // Write color target
//         if(isWriteColor == true)
//         {
//             pipelineInfo.target_info.color_target_descriptions = &colorDescription; // Color target description
//             pipelineInfo.target_info.num_color_targets = 1;
//         }
//         else
//         {
//             pipelineInfo.target_info.color_target_descriptions = NULL;  // No color target description
//             pipelineInfo.target_info.num_color_targets = 0;
//         }
//
//         // Write depth target
//         if(isWriteDepth == true)
//         {
//             pipelineInfo.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;    // Depth format
//
//             pipelineInfo.rasterizer_state.enable_depth_bias = true;
//             pipelineInfo.rasterizer_state.depth_bias_constant_factor = 1.0f;
//             pipelineInfo.rasterizer_state.depth_bias_slope_factor = 1.0f;
//
//             pipelineInfo.target_info.has_depth_stencil_target = true;
//             pipelineInfo.depth_stencil_state.enable_depth_test = true;
//             pipelineInfo.depth_stencil_state.enable_depth_write = true;
//         }
//         else
//         {
//             pipelineInfo.target_info.has_depth_stencil_target = false;
//         }
//
//         if(cull == core::Culling::Back)
//         {
//             pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_BACK;
//         }
//         else if(cull == core::Culling::Front)
//         {
//             pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_FRONT;
//         }
//         else if(cull == core::Culling::None)
//         {
//             pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
//         }
//
//         pipelineInfo.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;     // Counter-clockwise
//         pipelineInfo.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;                    // Solid fill
//         pipelineInfo.depth_stencil_state.enable_stencil_test = false;                       // Disable stencil test
//         pipelineInfo.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;               // Depth comparison operation
//
//         SDL_GPUGraphicsPipeline *const pipeline = SDL_CreateGPUGraphicsPipeline(device,&pipelineInfo);
//         if(pipeline == NULL)
//         {
//             SDL_Log("CreatePipeline(): %s", SDL_GetError());
//             SDL_Quit();
//         }
//
//
//         pipelines.emplace_back(Pipeline{pipeline});
//
//         return pipelines.size() - 1;
//     }
//
//     core::Handle<core::Pipeline> CreatePipeline(const core::Handle<core::Shader> &shader)
//     {
//         return CreatePipelineState(shader,true,true,core::Culling::Back);
//     }
//
//     void Upload(const std::vector<core::Mesh> &meshs)
//     {
//         //for(const core::Mesh &mesh : meshs)
//         core::Mesh mesh = meshs.at(0);
//         {
//
//             Mesh buffer;
//             buffer.indexCount = mesh.indices.size();    // Store index count for rendering
//
//             {
//                 // Index buffer
//
//                 SDL_GPUBufferCreateInfo createInfo = { };
//                 SDL_zero(createInfo);
//
//
//                 SDL_GPUTransferBufferCreateInfo transferInfo = { };
//                 SDL_zero(transferInfo);
//
//                 SDL_GPUBufferRegion region = { };
//                 SDL_zero(region);
//
//                 SDL_GPUTransferBufferLocation location = { };
//                 SDL_zero(location);
//
//                 createInfo.size = sizeof(mesh.indices.at(0)) * mesh.indices.size();
//                 createInfo.usage = SDL_GPU_BUFFERUSAGE_INDEX;
//
//                 buffer.index = SDL_CreateGPUBuffer(device,&createInfo);
//                 if(buffer.index == NULL)
//                 {
//                     SDL_Log("Failed to create index buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
//                 transferInfo.size = sizeof(mesh.indices.at(0)) * mesh.indices.size();
//
//                 SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device,&transferInfo);
//                 if(transferBuffer == NULL)
//                 {
//                     SDL_Log("Failed to create transfer buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 // Transfer
//                 void* dataPointer = SDL_MapGPUTransferBuffer(device,transferBuffer,false);
//                 if(dataPointer == NULL)
//                 {
//                     SDL_Log("Failed to map transfer buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 SDL_memcpy(dataPointer,mesh.indices.data(),sizeof(mesh.indices.at(0)) * mesh.indices.size());
//                 SDL_UnmapGPUTransferBuffer(device,transferBuffer);
//
//
//                 SDL_GPUCommandBuffer* command = SDL_AcquireGPUCommandBuffer(device);
//                 if(command == NULL)
//                 {
//                     SDL_Log("Failed to acquire command buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(command);
//                 if(copyPass == NULL)
//                 {
//                     SDL_Log("Failed to begin copy pass: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 location.transfer_buffer = transferBuffer;
//                 location.offset = 0;
//
//                 region.size = sizeof(mesh.indices.at(0)) * mesh.indices.size();
//                 region.offset = 0;
//                 region.buffer = buffer.index;
//
//                 SDL_UploadToGPUBuffer(copyPass,&location,&region,false);
//
//                 SDL_EndGPUCopyPass(copyPass);
//
//                 if(SDL_SubmitGPUCommandBuffer(command) == false)
//                 {
//                     SDL_Log("Failed to submit command buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 if(SDL_WaitForGPUIdle(device) == false)
//                 {
//                     SDL_Log("Failed to wait for GPU idle: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 SDL_ReleaseGPUTransferBuffer(device,transferBuffer);
//             }
//
//
//             // vertex buffer
//             {
//                 SDL_GPUBufferCreateInfo createInfo = { };
//                 SDL_zero(createInfo);
//
//                 SDL_GPUTransferBufferCreateInfo transferInfo = { };
//                 SDL_zero(transferInfo);
//
//                 SDL_GPUBufferRegion region = { };
//                 SDL_zero(region);
//
//                 SDL_GPUTransferBufferLocation location = { };
//                 SDL_zero(location);
//
//
//                 createInfo.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
//                 createInfo.size = sizeof(mesh.vertices.at(0)) * mesh.vertices.size();
//
//                 buffer.vertex = SDL_CreateGPUBuffer(device,&createInfo);
//                 if(buffer.vertex == NULL)
//                 {
//                     SDL_Log("Failed to create vertex buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
//                 transferInfo.size = sizeof(mesh.vertices.at(0)) * mesh.vertices.size();
//
//                 SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device,&transferInfo);
//                 if(transferBuffer == NULL)
//                 {
//                     SDL_Log("Failed to create transfer buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 void* dataPointer = SDL_MapGPUTransferBuffer(device,transferBuffer,false);
//                 if(dataPointer == NULL)
//                 {
//                     SDL_Log("Failed to map transfer buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 SDL_memcpy(dataPointer,mesh.vertices.data(),sizeof(mesh.vertices.at(0)) * mesh.vertices.size());
//                 SDL_UnmapGPUTransferBuffer(device,transferBuffer);
//
//                 SDL_GPUCommandBuffer* command = SDL_AcquireGPUCommandBuffer(device);
//                 if(command == NULL)
//                 {
//                     SDL_Log("Failed to acquire command buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(command);
//                 if(copyPass == NULL)
//                 {
//                     SDL_Log("Failed to begin copy pass: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 location.transfer_buffer = transferBuffer;
//                 location.offset = 0;
//
//                 region.buffer = buffer.vertex;
//                 region.offset = 0;
//                 region.size = sizeof(mesh.vertices.at(0)) * mesh.vertices.size();
//
//                 SDL_UploadToGPUBuffer(copyPass,&location,&region,false);
//
//                 SDL_EndGPUCopyPass(copyPass);
//
//                 if(SDL_SubmitGPUCommandBuffer(command) == false)
//                 {
//                     SDL_Log("Failed to submit command buffer: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 if(SDL_WaitForGPUIdle(device) == false)
//                 {
//                     SDL_Log("Failed to wait for GPU idle: %s", SDL_GetError());
//                     SDL_Quit();
//                 }
//
//                 SDL_ReleaseGPUTransferBuffer(device,transferBuffer);
//             }
//
//             meshBuffers.push_back(buffer);  //add data
//         }
//
//     }
//
//
//     SDL_GPUTexture const* GetRenderTexture_Color(const core::Handle<core::RenderTexture_Color> &handle)
//     {
//         return renderTextureColors.at(handle.getId()).texture;
//     }
//
//
//
//

// front buffer swap
void Swapchain::Present()
{

    SDL_GPURenderPass* renderPass;
    SDL_GPUCommandBuffer *buffer;


    buffer = SDL_AcquireGPUCommandBuffer(device);

    Uint32 w = 0;
    Uint32 h = 0;
    SDL_GPUTexture *swapchainTexture = nullptr;

    if(SDL_WaitAndAcquireGPUSwapchainTexture(buffer,platform::GetWindow(),&swapchainTexture,&w,&h) == false)
    {
        SDL_SubmitGPUCommandBuffer(buffer);
        return;
    }

    int width;
    int height;
    SDL_GetWindowSizeInPixels(platform::GetWindow(),&width,&height);

    // std::cout<<"Swapchain size: "<<w<<"x"<<h<<std::endl;    // NOTE:
    // std::cout<<"Swapchain size: "<<width<<"x"<<height<<std::endl;

    SDL_GPUColorTargetInfo targetInfo = {};
    SDL_zero(targetInfo);
    targetInfo.texture = swapchainTexture;
    targetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
    targetInfo.store_op = SDL_GPU_STOREOP_STORE;
    targetInfo.clear_color = (SDL_FColor){ 0.0f, 0.0f, 0.0f, 1.0f };

    if (ImGui::GetDrawData()->DisplaySize.x > (float)w) ImGui::GetDrawData()->DisplaySize.x = (float)w;
    if (ImGui::GetDrawData()->DisplaySize.y > (float)h) ImGui::GetDrawData()->DisplaySize.y = (float)h;

    /*  NOTE: IMGUI */
    ImGui_ImplSDLGPU3_PrepareDrawData(ImGui::GetDrawData(),buffer);
    renderPass = SDL_BeginGPURenderPass(buffer,&targetInfo,1,nullptr);
    ImGui_ImplSDLGPU3_RenderDrawData(ImGui::GetDrawData(),buffer,renderPass);


    SDL_EndGPURenderPass(renderPass);
    if(SDL_SubmitGPUCommandBuffer(buffer) == false)
    {
        SDL_Log("Failed to submit command buffer: %s",SDL_GetError());
        SDL_Quit();
    }
}
//
//
//     void CommandBuffer::Clear(const core::Handle<core::RenderTexture_Color> &renderColor,const core::Handle<core::RenderTexture_Depth> &renderDepth,const core::Handle<core::Pipeline> &pipeline)
//     {
//         SDL_GPUColorTargetInfo colorInfo = {};
//         SDL_zero(colorInfo);
//
//         glm::vec4 clearColor = renderTextureColors.at(renderColor.getId()).clearColor;
//         colorInfo.texture = renderTextureColors.at(renderColor.getId()).texture;        // カラーターゲットテクスチャを指定
//         colorInfo.clear_color.r = clearColor.r;
//         colorInfo.clear_color.g = clearColor.g;
//         colorInfo.clear_color.b = clearColor.b;
//         colorInfo.clear_color.a = clearColor.a;
//
//         // std::cout<<colorInfo.clear_color.r<<","<<colorInfo.clear_color.g<<","<<colorInfo.clear_color.b<<","<<colorInfo.clear_color.a<<std::endl;
//
//
//         colorInfo.load_op = SDL_GPU_LOADOP_CLEAR;                                   // 開始時にクリア
//         colorInfo.store_op = SDL_GPU_STOREOP_STORE;                                 // 終了時に結果を保存
//
//         SDL_GPUDepthStencilTargetInfo depthInfo = {};
//         SDL_zero(depthInfo);
//
//         depthInfo.texture = renderTextureDepths.at(renderDepth.getId()).texture;    // depth texture
//         depthInfo.clear_depth = 1.0f;
//         depthInfo.load_op = SDL_GPU_LOADOP_CLEAR;
//         depthInfo.store_op = SDL_GPU_STOREOP_DONT_CARE;
//
//
//         renderPass = SDL_BeginGPURenderPass(buffer,&colorInfo,1,&depthInfo);
//         if(renderPass == NULL)
//         {
//             SDL_Log("Failed to begin render pass: %s",SDL_GetError());
//             return;
//         }
//
//         SDL_BindGPUGraphicsPipeline(renderPass,pipelines.at(pipeline.getId()).program); // bind pipeline
//     }
//
//     void CommandBuffer::Submit()
//     {
//         SDL_EndGPURenderPass(renderPass);
//         if(SDL_SubmitGPUCommandBuffer(buffer) == false)
//         {
//             SDL_Log("Failed to submit command buffer: %s",SDL_GetError());
//             SDL_Quit();
//         }
//     }
//
//
//
//     void CommandBuffer::Begin()
//     {
//         buffer = SDL_AcquireGPUCommandBuffer(device);
//
//         if(buffer == NULL)
//         {
//             SDL_Log("SDL_AcquireGPUCommandBuffer(): %s",SDL_GetError());
//             SDL_Quit();
//         }
//     }
//
//     void CommandBuffer::Begin_UI()
//     {
//         ImGui_ImplSDLGPU3_PrepareDrawData(ImGui::GetDrawData(),buffer);
//     }
//
//     void CommandBuffer::Record_UI()
//     {
//         ImGui_ImplSDLGPU3_RenderDrawData(ImGui::GetDrawData(),buffer,renderPass);
//     }
//
    void Initialize()
    {
        device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXBC,true,NULL);

        if (device == NULL)
        {
            SDL_Log("GPU Device creation failed: %s",SDL_GetError());
            SDL_DestroyWindow(platform::GetWindow());
            SDL_Quit();
        }

        if(SDL_ClaimWindowForGPUDevice(device,platform::GetWindow()) == false)
        {
            SDL_Log("Claim window failed: %s",SDL_GetError());

            SDL_DestroyGPUDevice(device);
            SDL_DestroyWindow(platform::GetWindow());
            SDL_Quit();
        }

        if (SDL_WindowSupportsGPUSwapchainComposition(device,platform::GetWindow(),SDL_GPU_SWAPCHAINCOMPOSITION_HDR10_ST2084) == true)
        {
            SDL_SetGPUSwapchainParameters(device,platform::GetWindow(),SDL_GPU_SWAPCHAINCOMPOSITION_HDR10_ST2084,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_IMMEDIATE);
        }
        else if(SDL_WindowSupportsGPUSwapchainComposition(device,platform::GetWindow(),SDL_GPU_SWAPCHAINCOMPOSITION_SDR) == true)
        {
            SDL_SetGPUSwapchainParameters(device,platform::GetWindow(),SDL_GPU_SWAPCHAINCOMPOSITION_SDR,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_IMMEDIATE);
        }
        else
        {
            SDL_Log("Swapchain composition not supported: %s",SDL_GetError());
            SDL_DestroyGPUDevice(device);
            SDL_DestroyWindow(platform::GetWindow());
            SDL_Quit();
        }
    }
//
//     /*
//      * # Record Command
//      * */
//     void CommandBuffer::Record(const core::Handle<core::Model> &model,const core::Material &material)
//     {
//         Mesh &mesh = meshBuffers.at(model.getId());
//
//         // Index
//         SDL_GPUBufferBinding indexBinding = {};
//         SDL_zero(indexBinding);
//         indexBinding.buffer = mesh.index;
//         indexBinding.offset = 0;
//         SDL_BindGPUIndexBuffer(renderPass,&indexBinding,SDL_GPU_INDEXELEMENTSIZE_32BIT);
//
//         // Vertex
//         SDL_GPUBufferBinding vertexBinding = {};
//         SDL_zero(vertexBinding);
//         vertexBinding.buffer = mesh.vertex;
//         vertexBinding.offset = 0;
//         SDL_BindGPUVertexBuffers(renderPass,0,&vertexBinding,1);
//
//         // Uniform
//         SDL_PushGPUVertexUniformData(buffer,0,&material.uniformVertex,sizeof(material.uniformVertex));       // Vertex
//         SDL_PushGPUFragmentUniformData(buffer,0,&material.uniformFragment,sizeof(material.uniformFragment)); // Fragment
//
//         SDL_DrawGPUIndexedPrimitives(renderPass,mesh.indexCount,1,0,0,0);   // draw
//     }
//
//     SDL_GPUGraphicsPipeline const* GetPipeline(const core::Handle<core::Pipeline> &handle)
//     {
//         return pipelines.at(handle.getId()).program;
//     }
//
// /*
//     static std::vector<Shader> shaders;
//     static std::vector<Pipeline> pipelines;
//     static std::vector<Mesh> meshBuffers;
//     static std::vector<CommandBuffer> comma;
// */
//
//     void Release()
//     {
//         for(auto tex : renderTextureColors)
//         {
//             SDL_ReleaseGPUTexture(device,tex.texture);
//         }
//
//         for(auto tex : renderTextureDepths)
//         {
//             SDL_ReleaseGPUTexture(device,tex.texture);
//         }
//
//         for(auto tex : renderTextureShadows)
//         {
//             SDL_ReleaseGPUTexture(device,tex.texture);
//         }
//
//         for(auto sh : shaders)
//         {
//
//         }
//
//
//
//
//
//     }
//
}
