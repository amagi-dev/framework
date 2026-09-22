#include "Framework.hpp"

#include "Share.hpp"
#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_log.h>
#include <spirv_cross/spirv_common.hpp>


#include <assert.h>

#include "Math.hpp"
#include "Resource.hpp"

// namespace fs = std::filesystem;
//#define GLM_FORCE_DEPTH_ZERO_TO_ONE

// DeltaTime
static float prevTime = 0.0f;
static float deltaTime = 0.0f;
static float currentTime = 0.0f;

using ShaderMetadata = SDL_ShaderCross_GraphicsShaderMetadata;

static SDL_Window* window = nullptr;
static SDL_GPUDevice* device = nullptr;

void SetVertexUniform(const Model &handle,const void* data,const size_t &size)
{
    assert(handle.getValid() && "SetVertexUniform(): ModelHandle is invalid");

    resource::Model *const model = &resource::models.at(handle.getId());
    model->mesh.vertexData.data = (void*)data;
    model->mesh.vertexData.size = size;
}

void SetFragmentUniform(const Model &handle,const void* data,const size_t &size)
{
    assert(handle.getValid() && "SetFragmentUniform(): ModelHandle is invalid");

    resource::Model *const model = &resource::models.at(handle.getId());
    model->mesh.vertexData.data = (void*)data;
    model->mesh.vertexData.size = size;
}


//
// std::vector<TextureFile> LoadTextureFromMaterial(aiMaterial* material,const aiScene* scene,const fs::path& filePath)
// {
//     // 拡散反射/ベースカラーテクスチャの数を取得
//     unsigned int textureCount = material->GetTextureCount(aiTextureType_DIFFUSE);
//
//     textureCount = material->GetTextureCount(aiTextureType_BASE_COLOR);
//     //SDL_Log("Base color texture count: %d",textureCount);
//
//     if (textureCount == 0)
//     {
//         SDL_Log("Base color texture count: %d",textureCount);
//     }
//
//
//     std::vector<TextureFiles> textures;
//     for(unsigned int i = 0; i < textureCount; i++)
//     {
//         aiString str;
//         if (material->GetTexture(aiTextureType_BASE_COLOR,i,&str) == AI_SUCCESS)
//         {
//             std::string path = str.C_Str();
//
//             auto* embeddedTexture = scene->GetEmbeddedTexture(path.c_str());
//
//             if(embeddedTexture)
//             {
//                 SDL_Log("Embedded texture found: %s",path.c_str());
//             }
//             else
//             {
//                 std::cout << "-> 外部ファイル参照です: " << str.C_Str() << std::endl;
//
//                 fs::path texturePath = filePath.parent_path() / str.C_Str();
//
//                 if(!fs::exists(texturePath))
//                 {
//                     SDL_Log("Texture file does not exist: %s",texturePath.string().c_str());
//                     SDL_Quit();
//                 }
//
//                 //TextureHandle textureHandle = LoadTexture(texturePath.string().c_str());
//                 return textures;
//
//             }
//         }
//     }
//
//     return textures;
// }



// Mesh



/*
 * [User Side]
 * Load Model
 * */


SDL_GPUSampler* CreateSampler()
{
    SDL_GPUSamplerCreateInfo samplerInfo =
    {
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
    assert((sampler != NULL) && SDL_GetError());

    return sampler;
}

/*
TextureHandle LoadTexture(const char* filePath)
{
    // 1. 画像ファイルをCPUメモリ(Surface)にロード
    SDL_Surface* surface = IMG_Load(filePath);
    if (!surface)
    {
        SDL_Log("画像のロードに失敗: %s", SDL_GetError());
        SDL_Quit();
    }

    // RGBA8888フォーマットに変換（GPUで扱いやすくするため）
    SDL_Surface* convertedSurface = SDL_ConvertSurface(surface,SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(surface); // 元のSurfaceは不要なので解放

    if (!convertedSurface)
    {
        SDL_Log("Surface変換に失敗: %s", SDL_GetError());
        SDL_Quit();
    }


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


//    TextureHandle t = { Resource::SetTextureFile(gpuTexture,CreateSampler(),filePath,convertedSurface->w,convertedSurface->h,4),convertedSurface->w,convertedSurface->h,4 };

    return t;
}
*/




Model LoadModel(const char* path)
{
    Assimp::Importer importer;

    // ロードオプション (フラグ) の指定
    const unsigned int flags =
    aiProcess_Triangulate |             // ポリゴンをすべて三角形に変換
    // aiProcess_GenNormals |           // 法線がない場合、自動生成
    aiProcess_CalcTangentSpace |        // 接線（Tangent/Bitangent）を計算
    aiProcess_FlipUVs |                 // 画像の上下反転（必要に応じて）
    aiProcess_GenSmoothNormals;         // 法線がない場合、滑らかな法線を自動生成する
//    aiProcess_JoinIdenticalVertices;  // 重複頂点を結合して法線を共有させる// 画像の上下反転（必要に応じて）

    const aiScene* scene = importer.ReadFile(path,flags);
    if(scene == NULL)
    {
        SDL_Log("Assimp Error:  %s",importer.GetErrorString());
        SDL_Quit();
    }

    // Error check
    if ( (!scene) || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || (!scene->mRootNode) )
    {
        SDL_Log("Assimp Error:  %s",importer.GetErrorString());
        SDL_Quit();
    }

    resource::models.emplace_back();


    resource::models.back().path = path;
    LoadMeshFromNode_Recursive(&resource::models.back().mesh,*scene,*scene->mRootNode);

    // Material

    /*
    std::vector<TextureHandle> textureHandles;
    for(unsigned int i = 0; i < scene->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[i];
        unsigned int materialIndex = mesh->mMaterialIndex;

        if(materialIndex < scene->mNumMaterials)
        {
            //aiMaterial* material = scene->mMaterials[materialIndex];
        }
    }
    */

    return Model(resource::models.size() - 1);
}

void UploadVertex(const Model &handle)
{
    resource::Model *const model = &resource::models.at(handle.getId());

    { // index buffer

        // 2. インデックスバッファの作成
        SDL_GPUBufferCreateInfo bufferInfo = { };
        SDL_zero(bufferInfo);
        bufferInfo.size = sizeof(model->mesh.indices.at(0)) * model->mesh.indices.size();
        bufferInfo.usage = SDL_GPU_BUFFERUSAGE_INDEX;

        model->mesh.indexBuffer = SDL_CreateGPUBuffer(device,&bufferInfo);
        assert((model->mesh.indexBuffer != NULL) && SDL_GetError());

        SDL_GPUTransferBufferCreateInfo transferInfo;
        SDL_zero(transferInfo);
        transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        transferInfo.size = sizeof(model->mesh.indices.at(0)) * model->mesh.indices.size();

        SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device,&transferInfo);
        assert((transferBuffer != NULL) && SDL_GetError());

        // データを転送バッファにマップしてコピー
        void* dataPointer = SDL_MapGPUTransferBuffer(device,transferBuffer,false);
        assert((dataPointer != NULL) && SDL_GetError());

        SDL_memcpy(dataPointer,model->mesh.indices.data(),sizeof(model->mesh.indices.at(0)) * model->mesh.indices.size());
        SDL_UnmapGPUTransferBuffer(device,transferBuffer);

        // コマンドバッファを介してアップロードを実行
        SDL_GPUCommandBuffer* command = SDL_AcquireGPUCommandBuffer(device);
        assert((command != NULL) && SDL_GetError());

        SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(command);

        assert((copyPass != NULL) && SDL_GetError());

        SDL_GPUTransferBufferLocation location = { };
        SDL_zero(location);
        location.transfer_buffer = transferBuffer;
        location.offset = 0;

        SDL_GPUBufferRegion indexCopyDescription = { };
        SDL_zero(indexCopyDescription);
        indexCopyDescription.size = sizeof(model->mesh.indices.at(0)) * model->mesh.indices.size();
        indexCopyDescription.offset = 0;
        indexCopyDescription.buffer = model->mesh.indexBuffer;

        SDL_UploadToGPUBuffer(copyPass,&location,&indexCopyDescription,false);

        SDL_EndGPUCopyPass(copyPass);

        if(SDL_SubmitGPUCommandBuffer(command) == false)
        {
            SDL_Log("Failed to submit command buffer: %s", SDL_GetError());
            SDL_Quit();
        }

        SDL_WaitForGPUIdle(device);

        SDL_ReleaseGPUTransferBuffer(device,transferBuffer);
    }

    { // vertex buffer

        SDL_GPUBufferCreateInfo bufferInfo;
        SDL_zero(bufferInfo);

        SDL_GPUTransferBufferCreateInfo transferInfo;
        SDL_zero(transferInfo);

        bufferInfo.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        bufferInfo.size = sizeof(model->mesh.vertices.at(0)) * model->mesh.vertices.size();

        model->mesh.vertexBuffer = SDL_CreateGPUBuffer(device,&bufferInfo);

        transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        transferInfo.size = sizeof(model->mesh.vertices.at(0)) * model->mesh.vertices.size();

        SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device,&transferInfo);
        void* dataPointer = SDL_MapGPUTransferBuffer(device,transferBuffer,false);

        SDL_memcpy(dataPointer,model->mesh.vertices.data(),sizeof(model->mesh.vertices.at(0)) * model->mesh.vertices.size());
        SDL_UnmapGPUTransferBuffer(device,transferBuffer);
        SDL_GPUCommandBuffer* command = SDL_AcquireGPUCommandBuffer(device);
        SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(command);

        SDL_GPUTransferBufferLocation locationBuffer = { };
        SDL_zero(locationBuffer);
        locationBuffer.transfer_buffer = transferBuffer;
        locationBuffer.offset = 0;

        SDL_GPUBufferRegion regionBuffer = { };
        SDL_zero(regionBuffer);
        regionBuffer.buffer = model->mesh.vertexBuffer;
        regionBuffer.offset = 0;
        regionBuffer.size = sizeof(model->mesh.vertices.at(0)) * model->mesh.vertices.size();

        SDL_UploadToGPUBuffer(copyPass,&locationBuffer,&regionBuffer,false);
        SDL_EndGPUCopyPass(copyPass);

        bool flag = SDL_SubmitGPUCommandBuffer(command);
        assert(flag && SDL_GetError());


        flag = SDL_WaitForGPUIdle(device);
        assert(flag && SDL_GetError());

        SDL_ReleaseGPUTransferBuffer(device,transferBuffer);
    }


    model->mesh.drawIndexCount = model->mesh.indices.size();
    model->isUploaded = true;
}




void UploadModel(const Model &handle)
{
    resource::Model *const model = &resource::models.at(handle.getId());

    if(model->isUploaded == false)
    {
        UploadVertex(handle);
    }
}


SDL_GPUTexture *const CreateRenderTexture_Depth(const glm::vec2 &size)
{
    SDL_GPUTexture* texture = NULL;
    SDL_GPUTextureCreateInfo info = { };
    SDL_zero(info);

    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;  // 32 bit float
    info.width = size.x;                              // size width
    info.height = size.y;                             // size height
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;

    texture = SDL_CreateGPUTexture(device,&info);
    if(texture == NULL)
    {
        SDL_Log("CreateRenderTexture_Depth(): %s",SDL_GetError());
        SDL_Quit();
    }

    return texture;
}

SDL_GPUTexture *const CreateRenderTexture_Shadow(const float size)
{
    SDL_GPUTexture* texture = NULL;
    SDL_GPUTextureCreateInfo info = { };
    SDL_zero(info);

    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;          // 32 bit float
    info.width = size;                                      // size width
    info.height = size;                                     // size height
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;

    texture = SDL_CreateGPUTexture(device,&info);
    if(texture == NULL)
    {
        SDL_Log("CreateRenderTexture_Shadow(): %s",SDL_GetError());
        SDL_Quit();
    }

    return texture;
}

SDL_GPUTexture *const CreateRenderTexture_Color(const glm::vec2 &size)
{
    SDL_GPUTexture* texture = NULL;
    SDL_GPUTextureCreateInfo info = { };
    SDL_zero(info);

    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT; // 16 bit float RGBA
    info.width = size.x;                                      // size width
    info.height = size.y;                                     // size height
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;

    texture = SDL_CreateGPUTexture(device,&info);
    if(texture == NULL)
    {
        SDL_Log("CreateRenderTexture_Color(): %s",SDL_GetError());
        SDL_Quit();
    }

    return texture;
}

void CreateRenderPass(const resource_tag::RenderPass &handle,SDL_GPUTexture *const swapchainTexture)
{
    SDL_GPUColorTargetInfo colorTargetInfo = { 0 };
    colorTargetInfo.texture = swapchainTexture; // カラーターゲットテクスチャを指定
    colorTargetInfo.clear_color = (SDL_FColor){ 0.0f, 0.0f, 0.0f, 1.0f }; // 黒背景
    colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR; // 開始時にクリア
    colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE; // 終了時に結果を保存
}

CommandBuffer::CommandBuffer(const Pipeline &pipelineHandle,const RenderTexture &renderHandle)
{
    int width = 0;
    int height = 0;
    bool flag = SDL_GetWindowSizeInPixels(window,&width,&height);

    if(flag == false)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_GetWindowSizeInPixels(): %s", SDL_GetError());
        SDL_Quit();
    }

    SDL_zero(renderPass);
    SDL_zero(commandList);
    SDL_zero(swapchainTexture);
}


SDL_GPUDevice *const GetDevice()
{
    return device;
}

SDL_Window *const GetWindow()
{
    return window;
}


void CommandBuffer::Clear()
{

    commandList = SDL_AcquireGPUCommandBuffer(device);
    if(commandList == NULL)
    {
        SDL_Log("SDL_AcquireGPUCommandBuffer(): %s",SDL_GetError());
        SDL_Quit();
    }

    //Rendering skip
    if(SDL_WaitAndAcquireGPUSwapchainTexture(commandList,window,&swapchainTexture,NULL,NULL) == false)
    {
        SDL_SubmitGPUCommandBuffer(commandList);
        //SDL_Log("SDL_WaitAndAcquireGPUSwapchainTexture(): %s",SDL_GetError());
        return;
    }

    // Rendering skip
    if(swapchainTexture == NULL)
    {
        return;
    }

    SDL_GPUDepthStencilTargetInfo depthInfo = {};
    SDL_zero(depthInfo);

    // depthInfo.texture = resource::GetRenderTexture().texture; // depth texture
    depthInfo.clear_depth = 1.0f;                   // clear depth value
    depthInfo.load_op = SDL_GPU_LOADOP_CLEAR;
    depthInfo.store_op = SDL_GPU_STOREOP_DONT_CARE;

    ImGui_ImplSDLGPU3_PrepareDrawData(ImGui::GetDrawData(),commandList);

    renderPass = SDL_BeginGPURenderPass(commandList,NULL,0,&depthInfo);

    if(renderPass == NULL)
    {
        SDL_Log("Failed to begin render pass: %s", SDL_GetError());
        return;
    }

    SDL_BindGPUGraphicsPipeline(renderPass,pipeline);
}



void CommandBuffer::End()
{
    ImGui_ImplSDLGPU3_RenderDrawData(ImGui::GetDrawData(),commandList,renderPass);
    SDL_EndGPURenderPass(renderPass);
}

void CommandBuffer::Record(const Model &handle)
{
    resource::Model *model = resource::GetModel(handle);

    // Index
    SDL_GPUBufferBinding indexBinding = {};
    SDL_zero(indexBinding);
    indexBinding.buffer = model->mesh.indexBuffer;
    indexBinding.offset = 0;
    SDL_BindGPUIndexBuffer(renderPass,&indexBinding,SDL_GPU_INDEXELEMENTSIZE_32BIT);

    // Vertex
    SDL_GPUBufferBinding vertexBinding = {};
    SDL_zero(vertexBinding);
    vertexBinding.buffer = model->mesh.vertexBuffer;
    vertexBinding.offset = 0;
    SDL_BindGPUVertexBuffers(renderPass,0,&vertexBinding,1);

    // Uniform
    SDL_PushGPUVertexUniformData(commandList,0,model->mesh.vertexData.data,model->mesh.vertexData.size); //worldviewprojection matrix
    SDL_PushGPUFragmentUniformData(commandList,0,model->mesh.fragmentData.data,model->mesh.fragmentData.size); //color



    // Image
    //             for(const auto& textureHandle : data.textureBinds)
    //             {
    //                 size_t counter = (&textureHandle - &data.textureBinds[0]);
    //                 const auto& textureFile = Resource::GetTexture(textureHandle);
    //                 SDL_GPUTextureSamplerBinding textureBinding = textureFile.textureBind;
    //                 SDL_BindGPUFragmentSamplers(renderPass,counter,&textureBinding,counter + 1); //0から順に１個バインドする
    //                 //SDL_BindGPUFragmentSamplers(renderPass,i,&textureBinding,i + 1); //0から順に１個バインドする
    //             }


    SDL_DrawGPUIndexedPrimitives(renderPass,model->mesh.drawIndexCount,1,0,0,0);
}


void CommandBuffer::Submit()
{
    SDL_SubmitGPUCommandBuffer(commandList);
}

//
// void RecordCommand(const std::vector<RenderData> &renderDatas,const PipelineStateHandle &pipeline)
// {
//     SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(device);
//     if(commandBuffer == NULL)
//     {
//         SDL_Log("Failed to acquire command buffer: %s", SDL_GetError());
//         SDL_Quit();
//     }
//
//     SDL_GPUTexture* swapchainTexture;
//     if(!SDL_AcquireGPUSwapchainTexture(commandBuffer,window,&swapchainTexture,NULL,NULL))
//     {
//         SDL_Log("Failed to acquire swapchain texture: %s", SDL_GetError());
//         SDL_SubmitGPUCommandBuffer(commandBuffer);
//         SDL_Quit();
//     }
//
//     if(swapchainTexture != NULL)
//     {
//         SDL_GPUColorTargetInfo colorTargetInfo = {0};
//         colorTargetInfo.texture = swapchainTexture;
//         colorTargetInfo.clear_color.r = 0.2f;
//         colorTargetInfo.clear_color.g = 0.4f;
//         colorTargetInfo.clear_color.b = 0.6f;
//         colorTargetInfo.clear_color.a = 1.0f;
//         colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
//         colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;
//
//
//         SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(commandBuffer,&colorTargetInfo,1,NULL);
//         SDL_BindGPUGraphicsPipeline(renderPass,Resource::GetPipeline(pipeline).program);
//
//         for(const auto& data : renderDatas)
//         {
//             unsigned int indexCount = Resource::GetModel(data.modelHandle).mesh.drawIndexCount; // Use the first mesh's index count
//
//             SDL_GPUBufferBinding indexBinding = {};
//             indexBinding.buffer = Resource::GetModel(data.modelHandle).mesh.indexBuffer; // Use the first mesh's index buffer
//             indexBinding.offset = 0;
//
//             if(indexBinding.buffer == nullptr)
//             {
//                 SDL_Log("Error: Index buffer is null.");
//                 SDL_Log("Error: modelHandle id: %d", data.modelHandle.id);
//                 SDL_Quit();
//             }
//
//             SDL_BindGPUIndexBuffer(renderPass,&indexBinding,SDL_GPU_INDEXELEMENTSIZE_32BIT);
//
//             // Bind vertex and index buffers
//             SDL_GPUBufferBinding vertexBinding = {};
//             vertexBinding.buffer = Resource::GetModel(data.modelHandle).mesh.vertexBuffer;
//             vertexBinding.offset = 0;
//
//             if(vertexBinding.buffer == nullptr)
//             {
//                 SDL_Log("Error: vertex buffer is null.");
//                 SDL_Log("Error: modelHandle id: %d",data.modelHandle.id);
//                 SDL_Quit();
//             }
//
//             SDL_BindGPUVertexBuffers(renderPass,0,&vertexBinding,1);
//
//
//             // glm::vec4 color = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f); // White color
//             // SDL_PushGPUFragmentUniformData(commandBuffer,0,&color,sizeof(float) * 4); //worldviewprojection matrix
//
//             // Render Matrices
//             SDL_PushGPUVertexUniformData(commandBuffer,0,&data.matrix,sizeof(data.matrix)); //worldviewprojection matrix
//
//
//             // struct Light
//             // {
//             //     glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
//             //     float padding = 0.0f; // Padding to align to 16 bytes
//             //
//             //     glm::vec3 color = glm::vec3(0.8f,0.8f,0.8f);
//             //     float padding2 = 0.0f; // Padding to align to 16 bytes
//             //
//             //     float c = 0.0f;
//             //     glm::vec3 ambientColor = glm::vec3(c,c,c);    // ambient color
//             //     float padding3 = 0.0f;
//             //
//             // };
//             //
//             // Light light;
//             //
// //            SDL_PushGPUVertexUniformData(commandBuffer,1,&light,sizeof(Light)); //worldviewprojection matrix
//
//             glm::vec4 color = glm::vec4(1.0f,1.0f,1.0f,1.0f);
//
//             SDL_PushGPUFragmentUniformData(commandBuffer,0,&color,sizeof(float) * 4); //color
//
//
//             for(const auto& textureHandle : data.textureBinds)
//             {
//                 size_t counter = (&textureHandle - &data.textureBinds[0]);
//                 const auto& textureFile = Resource::GetTexture(textureHandle);
//                 SDL_GPUTextureSamplerBinding textureBinding = textureFile.textureBind;
//                 SDL_BindGPUFragmentSamplers(renderPass,counter,&textureBinding,counter + 1); //0から順に１個バインドする
//                 //SDL_BindGPUFragmentSamplers(renderPass,i,&textureBinding,i + 1); //0から順に１個バインドする
//             }
//             SDL_DrawGPUIndexedPrimitives(renderPass,indexCount,1,0,0,0);
//
//             //SDL_DrawGPUPrimitives(renderPass,4, 1, 0, 0);
//
//         }
//
//         SDL_EndGPURenderPass(renderPass);
//     }
//
//     SDL_SubmitGPUCommandBuffer(commandBuffer);
//
//
//
// }


void LoadFile(std::string *source_out,const char* path)
{
    size_t size = 0;
    *source_out = std::string((const char*)SDL_LoadFile(path,&size));

    assert(source_out->empty() == false && SDL_GetError());

}


SDL_GPUShader *const CreateShader(SDL_ShaderCross_GraphicsShaderMetadata *const metadata_out,const std::string &source,const ShaderStage stage)
{
    SDL_GPUShader* program = NULL;

    size_t size = source.size();
    SDL_ShaderCross_HLSL_Info hlsl ={ };

    SDL_zero(hlsl);

    hlsl.source = source.c_str();
    hlsl.props = SDL_CreateProperties();

    if(stage == ShaderStage::Vertex)
    {
        hlsl.entrypoint = "Vertex_Main";
        hlsl.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX;
    }
    else if(stage == ShaderStage::Fragment)
    {
        hlsl.entrypoint = "Fragment_Main";
        hlsl.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT;
    }

    assert(hlsl.entrypoint != NULL && SDL_GetError());


    void* spirv = SDL_ShaderCross_CompileSPIRVFromHLSL(&hlsl,&size);
    assert(spirv != NULL && SDL_GetError());

    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_ShaderCross_GraphicsShaderMetadata *metadata = SDL_ShaderCross_ReflectGraphicsSPIRV((Uint8*)spirv,size,props);

    assert(metadata_out != NULL && SDL_GetError());


    SDL_GPUShaderCreateInfo shaderInfo;
    SDL_zero(shaderInfo);

    shaderInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;

    if(stage == ShaderStage::Vertex)
    {
        shaderInfo.entrypoint = "Vertex_Main";
        shaderInfo.stage = SDL_GPU_SHADERSTAGE_VERTEX;
    }
    else if(stage == ShaderStage::Fragment)
    {
        shaderInfo.entrypoint = "Fragment_Main";
        shaderInfo.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
    }

    assert(shaderInfo.entrypoint != NULL && SDL_GetError());

    shaderInfo.code = (const Uint8*)spirv;
    shaderInfo.code_size = size;
    shaderInfo.num_samplers = metadata->resource_info.num_samplers;
    shaderInfo.num_storage_textures = metadata->resource_info.num_storage_textures;
    shaderInfo.num_storage_buffers = metadata->resource_info.num_storage_buffers;
    shaderInfo.num_uniform_buffers = metadata->resource_info.num_uniform_buffers;

    program = SDL_CreateGPUShader(device,&shaderInfo);
    assert(program != NULL && SDL_GetError());

    *metadata_out = *metadata;
    return program;
}

Handle<Pipeline> CreatePipeline(const Handle<resource_tag::Shader> &handle,const PipelineInfo &info)
{
    resource::Shader *const shader = resource::GetShader(handle);

    SDL_GPUVertexAttribute attribute[3];
    SDL_GPUVertexBufferDescription description;

    // Descriptions
    SDL_zero(description);
    description.slot = 0;
    description.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    description.instance_step_rate = 0;
    description.pitch = sizeof(float) * 8; // one vertex consists of 8 floats (X, Y, Z, U, V, NormalX, NormalY, NormalZ)

    // Position
    SDL_zero(attribute[0]);
    attribute[0].location = 0;
    attribute[0].buffer_slot = 0;
    attribute[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute[0].offset = 0;

    // Normalize
    SDL_zero(attribute[1]);
    attribute[1].location = 1;
    attribute[1].buffer_slot = 0;
    attribute[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute[1].offset = sizeof(float) * 3;

    // UV
    SDL_zero(attribute[2]);
    attribute[2].location = 2;
    attribute[2].buffer_slot = 0;
    attribute[2].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
    attribute[2].offset = sizeof(float) * 6;

    // Vertex input state from the descriptions
    SDL_GPUVertexInputState input;
    SDL_zero(input);
    input.vertex_buffer_descriptions = &description;
    input.num_vertex_buffers = 1;
    input.vertex_attributes = attribute;
    input.num_vertex_attributes = 3;   // attribute type count : position and uv and normal


    // Color target description
    SDL_GPUColorTargetDescription colorDescription;
    SDL_zero(colorDescription);
    colorDescription.blend_state.enable_blend = false; // Alpha blend
    colorDescription.format = SDL_GetGPUSwapchainTextureFormat(device,window);

    SDL_GPUGraphicsPipelineCreateInfo pipelineInfo;
    SDL_zero(pipelineInfo);

    // Shader program set
    pipelineInfo.vertex_shader = (SDL_GPUShader*)shader->vertexProgram;
    pipelineInfo.fragment_shader = (SDL_GPUShader*)shader->fragmentProgram;

    pipelineInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pipelineInfo.vertex_input_state = input;
    pipelineInfo.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;


    // Write color target
    if(info.canWriteColor == true)
    {
        pipelineInfo.target_info.color_target_descriptions = &colorDescription; // Color target description
        pipelineInfo.target_info.num_color_targets = 1;
    }
    else
    {
        pipelineInfo.target_info.color_target_descriptions = NULL;  // No color target description
        pipelineInfo.target_info.num_color_targets = 0;
    }

    // Write depth target
    if(info.canWriteDepth == true)
    {
        pipelineInfo.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;    // Depth format

        pipelineInfo.rasterizer_state.enable_depth_bias = true;
        pipelineInfo.rasterizer_state.depth_bias_constant_factor = 1.0f;
        pipelineInfo.rasterizer_state.depth_bias_slope_factor = 1.0f;

        pipelineInfo.target_info.has_depth_stencil_target = true;
        pipelineInfo.depth_stencil_state.enable_depth_test = true;
        pipelineInfo.depth_stencil_state.enable_depth_write = true;
    }
    else
    {
        pipelineInfo.target_info.has_depth_stencil_target = false;
    }

    if(info.cull == Culling::Back)
    {
        pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_BACK;
    }
    else if(info.cull == Culling::Front)
    {
        pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_FRONT;
    }
    else if(info.cull == Culling::None)
    {
        pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    }


    pipelineInfo.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;     // Counter-clockwise
    pipelineInfo.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;                    // Solid fill
    pipelineInfo.depth_stencil_state.enable_stencil_test = false;                       // Disable stencil test
    pipelineInfo.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;               // Depth comparison operation

    SDL_GPUGraphicsPipeline *const pipeline = SDL_CreateGPUGraphicsPipeline(device,&pipelineInfo);
    if(pipeline == NULL)
    {
        SDL_Log("CreatePipeline(): %s", SDL_GetError());
        SDL_Quit();
    }

    resource::pipelines.emplace_back(resource::Pipeline{pipeline});
    return Handle<Pipeline>((uint32_t)(resource::pipelines.size() - 1));
}


// RenderPassHandle CreateRenderPass(const RenderPassHandle &handle)
// {
//
// }

Handle<Shader> LoadShader(const char* path)
{
    std::string fileData;
    LoadFile(&fileData,path);

    ShaderMetadata vertexMetadata = { };
    ShaderMetadata fragmentMetadata = { };
    SDL_GPUShader *const vertexShader = CreateShader(&vertexMetadata,fileData,ShaderStage::Vertex);
    SDL_GPUShader *const fragmentShader = CreateShader(&fragmentMetadata,fileData,ShaderStage::Fragment);

    resource::shaders.emplace_back(resource::Shader{vertexShader,vertexMetadata,fragmentShader,fragmentMetadata,std::string(path)});
    return Handle<Shader>((uint32_t)(resource::shaders.size() - 1));

}

void Init(const glm::ivec2 windowSize,const char* windowTitle)
{

    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
    //SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland,x11");

    SDL_SetHint(SDL_HINT_RENDER_GPU_DEBUG, "1"); // "0" で無効
    if(SDL_Init(SDL_INIT_VIDEO) == false)
    {
        std::cerr << "SDL3 init faild: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    SDL_WindowFlags flags = 0;
    //SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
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



    // HACK:
    if (SDL_WindowSupportsGPUSwapchainComposition(device, window,SDL_GPU_SWAPCHAINCOMPOSITION_HDR10_ST2084) == true)
    {
        SDL_SetGPUSwapchainParameters(device,window,SDL_GPU_SWAPCHAINCOMPOSITION_HDR10_ST2084,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_IMMEDIATE);
    }
    else if (SDL_WindowSupportsGPUSwapchainComposition(device, window,SDL_GPU_SWAPCHAINCOMPOSITION_SDR) == true)
    {
        SDL_SetGPUSwapchainParameters(device,window,SDL_GPU_SWAPCHAINCOMPOSITION_SDR,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_IMMEDIATE);
    }


    // if (SDL_WindowSupportsGPUPresentMode(device, window, SDL_GPU_PRESENTMODE_IMMEDIATE)){ }  // check vsync support


}

//閉じるべきか？
bool ShouldClose()
{
    deltaTime = currentTime - prevTime;
    prevTime = currentTime;

    SDL_Event event;

    while(SDL_PollEvent(&event))
    {
        ImGui_ImplSDL3_ProcessEvent(&event);
        if(event.key.scancode == SDL_SCANCODE_ESCAPE)
        {
            return true;
        }
    }

    currentTime = SDL_GetTicks() * 0.001f;

    return false;
}


float GetDeltaTime()
{
    return deltaTime;
}


void Close()
{
    // Resource::FreeShader();
    SDL_ReleaseWindowFromGPUDevice(device,window);
    SDL_DestroyGPUDevice(device);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
