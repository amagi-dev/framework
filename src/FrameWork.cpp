#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3_image/SDL_image.h>


#include <SDL3_shadercross/SDL_shadercross.h>
//#include <assimp/Importer.hpp>
//#include <assimp/scene.h>
//#include <assimp/postprocess.h>
#include <glm/ext/matrix_clip_space.hpp>

#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>
#include <system_error>

#include "FrameWork.hpp"

static SDL_Window* window = nullptr;
static SDL_GPUDevice* device = nullptr;
static SDL_Renderer* renderer = nullptr;

static SDL_GPUTexture* texture = nullptr;

static SDL_GPUSampler* gpuSampler = nullptr;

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
static SDL_GPUBuffer* vertexBuffer = nullptr;
static SDL_GPUBuffer* indexBuffer = nullptr;




SDL_GPUTexture* LoadTextureToGPU(const char* filePath)
{
    // 1. 画像ファイルをCPUメモリ(Surface)にロード
    SDL_Surface* surface = IMG_Load(filePath);
    if (!surface) 
    {
        SDL_Log("画像のロードに失敗: %s", SDL_GetError());
        return NULL;
    }

    // RGBA8888フォーマットに変換（GPUで扱いやすくするため）
    SDL_Surface* convertedSurface = SDL_ConvertSurface(surface,SDL_PIXELFORMAT_RGBA32);
   // SDL_Surface* convertedSurface = SDL_ConvertSurface(surface,SDL_PIXELFORMAT_RGBA8888);
    SDL_DestroySurface(surface); // 元のSurfaceは不要なので解放

    if (!convertedSurface) {
        SDL_Log("Surface変換に失敗: %s", SDL_GetError());
        return NULL;
    }
    
    SDL_Log("画像のロードに成功: %d",(SDL_PixelFormat)convertedSurface->format);

    //SDL_Log("画像のロードに成功: %s (幅: %d, 高さ: %d)", filePath, convertedSurface->w, convertedSurface->h);

    // 2. GPU上にテクスチャ（VulkanでいうVkImage）を作成
    SDL_GPUTextureCreateInfo textureInfo = {
        .type = SDL_GPU_TEXTURETYPE_2D,
        .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, // RGBA 8bit
        .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,         // シェーダーでサンプリング（Sample）する用途
        .width = (Uint32)convertedSurface->w,
        .height = (Uint32)convertedSurface->h,
        .layer_count_or_depth = 1,
        .num_levels = 1
    };
    SDL_GPUTexture* gpuTexture = SDL_CreateGPUTexture(device, &textureInfo);

    // 3. CPUからGPUへデータを転送するためのバッファを作成
    Uint32 imageSize = convertedSurface->w * convertedSurface->h * 4; // RGBA = 4 bytes/pixel
    SDL_GPUTransferBufferCreateInfo transferInfo = {
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
        .size = imageSize
    };
    SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device, &transferInfo);

    // 転送バッファのメモリ領域をマップ（書き込み可能化）して画像データをコピー
    void* mapPtr = SDL_MapGPUTransferBuffer(device, transferBuffer, false);
    SDL_memcpy(mapPtr, convertedSurface->pixels, imageSize);
    SDL_UnmapGPUTransferBuffer(device, transferBuffer);

    // 4. コマンドバッファを使って転送バッファからGPUテクスチャへデータ転送を実行
    SDL_GPUCommandBuffer* cmdBuffer = SDL_AcquireGPUCommandBuffer(device);
    SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(cmdBuffer);

    SDL_GPUTextureTransferInfo source = {
        .transfer_buffer = transferBuffer,
        .offset = 0
    };
    SDL_GPUTextureRegion destination = {
        .texture = gpuTexture,
        .w = (Uint32)convertedSurface->w,
        .h = (Uint32)convertedSurface->h,
        .d = 1
    };

    // 転送コマンド発行
    SDL_UploadToGPUTexture(copyPass, &source, &destination, false);

    SDL_EndGPUCopyPass(copyPass);
    SDL_SubmitGPUCommandBuffer(cmdBuffer); // 転送処理を確定・実行

    // 5. 後片付け（CPU側メモリと転送バッファの解放）
    SDL_DestroySurface(convertedSurface);
    SDL_ReleaseGPUTransferBuffer(device, transferBuffer);


    return gpuTexture; // これをシェーダーバインド時に使う
}


SDL_GPUSampler* CreateGpuSampler()
{
    SDL_GPUSamplerCreateInfo samplerInfo = {
        // 1. フィルタリング設定（拡大・縮小時の補間）
        .min_filter = SDL_GPU_FILTER_NEAREST, // 縮小時：滑らかに補間（バイリニア）
        .mag_filter = SDL_GPU_FILTER_NEAREST, // 拡大時：滑らかに補間（バイリニア）
        .mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR, // ミップマップの補間

        // 2. アドレスモード（UV座標が 0.0~1.0 を超えた時の挙動）
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE, // 横方向：端の色を伸ばす
        .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE, // 縦方向：端の色を伸ばす
        .address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,

        // 3. その他（必要に応じて）
        .mip_lod_bias = 0.0f,
        .max_anisotropy = 1.0f,
        .enable_anisotropy = false,
        .enable_compare = false
    };

    SDL_GPUSampler* sampler = SDL_CreateGPUSampler(device, &samplerInfo);
    if (!sampler) {
        SDL_Log("サンプラーの作成に失敗: %s", SDL_GetError());
    }

    return sampler;
}


void InitSprite()
{
    texture = LoadTextureToGPU("../assets/textures/tank.png");
    gpuSampler = CreateGpuSampler();

    typedef struct Vertex 
    {
        float x,y,z;
        float u,v;
    } Vertex;

    Vertex spriteVertices[4] = {
    //   【位置座標: X, Y, Z】      【UV座標: U, V】
    { -0.5f,  0.5f, 0.0f,     0.0f, 0.0f }, // 0: 左上 (テクスチャの左上)
    {  0.5f,  0.5f, 0.0f,     1.0f, 0.0f }, // 1: 右上 (テクスチャの右上)
    { -0.5f, -0.5f, 0.0f,     0.0f, 1.0f }, // 2: 左下 (テクスチャの左下)
    {  0.5f, -0.5f, 0.0f,     1.0f, 1.0f }  // 3: 右下 (テクスチャの右下)
                                            //
    };

    // 四角形を2つの三角形（左上・右上・左下 と 左下・右上・右下）に分ける指示書
    Uint16 spriteIndices[6] = {
    0, 1, 2,  // 1つ目の三角形（左上 -> 右上 -> 左下）
    1, 3, 2   // 2つ目の三角形（左下 -> 右上 -> 右下）
    };

   
    {
        // 2. インデックスバッファの作成
        SDL_GPUBufferCreateInfo indexStorageInfo = {};

        indexStorageInfo.size = sizeof(spriteIndices);           // 2バイト × 6 = 12バイト
        indexStorageInfo.usage = SDL_GPU_BUFFERUSAGE_INDEX;        // ★インデックスバッファ用として指定

        indexBuffer = SDL_CreateGPUBuffer(device, &indexStorageInfo);

        SDL_GPUTransferBufferCreateInfo transfer;
        SDL_zero(transfer); 
        transfer.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        transfer.size = sizeof(spriteIndices);


        SDL_GPUTransferBuffer* indexTransferBuffer = SDL_CreateGPUTransferBuffer(device, &transfer);

        // データを転送バッファにマップしてコピー
        void* indexDataPtr = SDL_MapGPUTransferBuffer(device, indexTransferBuffer, false);
        SDL_memcpy(indexDataPtr, spriteIndices, sizeof(spriteIndices));
        SDL_UnmapGPUTransferBuffer(device, indexTransferBuffer);

        // コマンドバッファを介してアップロードを実行
        SDL_GPUCommandBuffer* uploadCmdBuf = SDL_AcquireGPUCommandBuffer(device);
        SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(uploadCmdBuf);

        SDL_GPUTransferBufferLocation location = {};
        location.transfer_buffer = indexTransferBuffer;
        location.offset = 0;

        SDL_GPUBufferRegion indexCopyDescription = { };
        indexCopyDescription.size = sizeof(spriteIndices);
        indexCopyDescription.offset = 0;
        indexCopyDescription.buffer = indexBuffer;

        SDL_UploadToGPUBuffer(copyPass,&location,&indexCopyDescription,false);

        SDL_EndGPUCopyPass(copyPass);
        SDL_SubmitGPUCommandBuffer(uploadCmdBuf);

        // 不要になった転送バッファは解放してOK
        SDL_ReleaseGPUTransferBuffer(device, indexTransferBuffer);
    } 

    //頂点
    {
        //upload vertex data to GPU buffer
        SDL_GPUBufferCreateInfo buffer_info;
        SDL_zero(buffer_info);

        buffer_info.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        buffer_info.size = sizeof(spriteVertices);

        vertexBuffer = SDL_CreateGPUBuffer(device,&buffer_info);

        SDL_GPUTransferBufferCreateInfo transfer_info;
        SDL_zero(transfer_info);
        
        transfer_info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        transfer_info.size = sizeof(spriteVertices);

        SDL_GPUTransferBuffer* transfer_buffer = SDL_CreateGPUTransferBuffer(device,&transfer_info);
        void* data_ptr = SDL_MapGPUTransferBuffer(device,transfer_buffer,false);

        SDL_memcpy(data_ptr,spriteVertices,sizeof(spriteVertices));
        SDL_UnmapGPUTransferBuffer(device,transfer_buffer);
        SDL_GPUCommandBuffer* upload_cmd = SDL_AcquireGPUCommandBuffer(device);
        SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(upload_cmd);

        SDL_GPUTransferBufferLocation src_location = {};
        src_location.transfer_buffer = transfer_buffer;
        src_location.offset = 0;

        SDL_GPUBufferRegion dst_region = {};
        dst_region.buffer = vertexBuffer;
        dst_region.offset = 0;
        dst_region.size = sizeof(spriteVertices);

        SDL_UploadToGPUBuffer(copy_pass,&src_location,&dst_region,false);
        SDL_EndGPUCopyPass(copy_pass);
        if(SDL_SubmitGPUCommandBuffer(upload_cmd) == false) 
        {
            SDL_Log("Failed to submit command buffer: %s", SDL_GetError());
            SDL_Quit();
        }

        SDL_ReleaseGPUTransferBuffer(device,transfer_buffer);
    }
}


// eulerAngles is degrees
glm::mat4 GetModelMatrix(const glm::vec3 position,const float eulerAngle,const glm::vec3 scale)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f),position);


    model = glm::rotate(model,glm::radians(eulerAngle),glm::vec3(0.0f, 0.0f, 1.0f));


    model = glm::scale(model,scale);

    return model;
}


void RegisterCommandBuffer(const std::vector<RenderData> &renderDatas,int pipeline)
{
    
    SDL_GPUCommandBuffer* cmd_buffer = SDL_AcquireGPUCommandBuffer(device);
    if(!cmd_buffer) 
    {
        SDL_Log("Failed to acquire command buffer: %s", SDL_GetError());

        SDL_Quit();
    }

    SDL_GPUTexture* swapchain_texture;
    if(!SDL_AcquireGPUSwapchainTexture(cmd_buffer,window,&swapchain_texture,NULL,NULL)) 
    {
        SDL_Log("Failed to acquire swapchain texture: %s", SDL_GetError());
        SDL_SubmitGPUCommandBuffer(cmd_buffer); 

        SDL_Quit();
    }

    if(swapchain_texture != NULL) 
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
        SDL_BindGPUGraphicsPipeline(render_pass,Resource::GetPipeline(pipeline));

       
        for(const auto& data : renderDatas)
        {
            // Bind vertex and index buffers
            SDL_GPUBufferBinding vertexBinding = {};
            vertexBinding.buffer = vertexBuffer;
            vertexBinding.offset = 0;
            SDL_BindGPUVertexBuffers(render_pass,0,&vertexBinding,1);    
            
            SDL_GPUBufferBinding indexBinding = {}; 
            indexBinding.buffer = indexBuffer;
            indexBinding.offset = 0;
            SDL_BindGPUIndexBuffer(render_pass,&indexBinding,SDL_GPU_INDEXELEMENTSIZE_16BIT);
           
            // vertex uniform data
            SDL_PushGPUVertexUniformData(cmd_buffer,0,&data.matrix,sizeof(data.matrix)); //worldviewprojection matrix
           


            // fragment uniform data
            
            // texture
            SDL_GPUTextureSamplerBinding textureBinding = { };
            textureBinding.texture = texture;
            textureBinding.sampler = gpuSampler;
            SDL_BindGPUFragmentSamplers(render_pass,0,&textureBinding,1);
            
            struct UVUniform
            {
                glm::vec2 start;
                glm::vec2 end;
            };

            UVUniform uvUniform;
            uvUniform.start = glm::vec2(0.0f, 0.0f);
            uvUniform.end = glm::vec2(1.0f, 1.0f);

            SDL_PushGPUFragmentUniformData(cmd_buffer,0,&uvUniform,sizeof(UVUniform));


            SDL_DrawGPUIndexedPrimitives(render_pass,6,1,0,0,0);
            //SDL_DrawGPUPrimitives(render_pass,4, 1, 0, 0); 

        }

        SDL_EndGPURenderPass(render_pass);        
    }

    SDL_SubmitGPUCommandBuffer(cmd_buffer);



}

// SDL_GPUVertexAttribute attribute_desc[1];
// SDL_GPUVertexBufferDescription buffer_desc[1];
int GenPipeline(ShaderFile vertex,ShaderFile fragment)
{
    // ★修正点1: 属性（位置とUV）が2つあるので、配列のサイズを [2] に増やします
    SDL_GPUVertexAttribute attribute_desc[2]; 
    SDL_GPUVertexBufferDescription buffer_desc[1];

    buffer_desc[0].slot = 0;
    buffer_desc[0].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    buffer_desc[0].instance_step_rate = 0;
    buffer_desc[0].pitch = sizeof(float) * 5; // one vertex consists of 5 floats (X, Y, Z, U, V)
    
    // position attribute
    attribute_desc[0].location = 0;
    attribute_desc[0].buffer_slot = 0;
    attribute_desc[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute_desc[0].offset = 0;
    
    // uv attribute
    attribute_desc[1].location = 1;
    attribute_desc[1].buffer_slot = 0;
    attribute_desc[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
    attribute_desc[1].offset = sizeof(float) * 3; // position size

    SDL_GPUVertexInputState vertex_input_state;
    vertex_input_state.vertex_buffer_descriptions = buffer_desc;
    vertex_input_state.num_vertex_buffers = 1;
    vertex_input_state.vertex_attributes = attribute_desc;
    vertex_input_state.num_vertex_attributes = 2;

    SDL_GPUGraphicsPipelineCreateInfo pipeline_info;
    SDL_zero(pipeline_info);
    
    pipeline_info.vertex_shader = Resource::GetShader(vertex.id);
    pipeline_info.fragment_shader = Resource::GetShader(fragment.id);

    SDL_GPUColorTargetDescription color_target_desc;
    SDL_zero(color_target_desc);


    color_target_desc.blend_state.enable_blend = false;
    color_target_desc.format = SDL_GetGPUSwapchainTextureFormat(device,window);

    pipeline_info.target_info.color_target_descriptions = &color_target_desc;
    pipeline_info.target_info.num_color_targets = 1;
    pipeline_info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pipeline_info.vertex_input_state = vertex_input_state;
    //pipeline_info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE; 

    SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device, &pipeline_info);

    return Resource::SetPipeline(pipeline);
}

//@function.outer
void Init(glm::ivec2 windowSize,const char* windowTitle)
{

    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
    //SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland,x11");

    SDL_SetHint(SDL_HINT_RENDER_GPU_DEBUG, "1"); // "0" で無効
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

    InitSprite();
}


ShaderFile LoadShader(ShaderInfo &info)
{
    size_t size;
    char* source = nullptr;
    source = (char*)SDL_LoadFile(info.path.c_str(),&size);
    if (source == nullptr) 
    {
        SDL_Log("Failed to open HLSL file: %s",info.path.c_str());
        SDL_Log("SDL_LoadFile failed: %s", SDL_GetError());
        SDL_Quit();
    }

    SDL_ShaderCross_HLSL_Info hlsl;
    
    SDL_zero(hlsl);

    hlsl.source = source;
    hlsl.entrypoint = "main";
    hlsl.props = SDL_CreateProperties();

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

    if(spirv == nullptr) 
    {
        SDL_Log("Failed to compile HLSL to SPIR-V file path: %s Log: %s",info.path.c_str(),SDL_GetError());
        SDL_Quit();
    }
    
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_ShaderCross_GraphicsShaderMetadata* metadata = SDL_ShaderCross_ReflectGraphicsSPIRV((Uint8*)spirv,size,props);

    if(metadata == nullptr) 
    {
        SDL_Log("Failed to reflect SPIR-V file path: %s Log: %s",info.path.c_str(),SDL_GetError());
        SDL_Quit();
    }
    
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
    shaderInfo.num_samplers = metadata->resource_info.num_samplers;
    shaderInfo.num_storage_textures = metadata->resource_info.num_storage_textures;
    shaderInfo.num_storage_buffers = metadata->resource_info.num_storage_buffers;
    shaderInfo.num_uniform_buffers = metadata->resource_info.num_uniform_buffers;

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
