#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3_image/SDL_image.h>

#include <SDL3_shadercross/SDL_shadercross.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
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


// test code
static SDL_GPUTexture* texture = nullptr;
static SDL_GPUSampler* gpuSampler = nullptr;

struct ShaderFile
{
    const std::string path;
    const ShaderInfo::Stage stage;
    const int id;
};


class Resource
{


public:
    

    static uint32_t SetTextureFile(SDL_GPUTexture* texture,SDL_GPUSampler* sampler,const std::string& path,int width,int height,int channels)
    {
        SDL_GPUTextureSamplerBinding bind = { };
        bind.texture = texture;
        bind.sampler = sampler;

        TextureFile textureFile = {bind,path,width,height,channels};
        textures.push_back(textureFile);

        return textures.size();
    }

    static uint32_t SetShaderFile(SDL_GPUShader* shader,const std::string& path,ShaderInfo::Stage stage)
    {
        ShaderFile shaderFile = {shader,path,stage};
        shaders.push_back(shaderFile);

        return shaders.size();
    }

    static uint32_t SetPipelineFile(SDL_GPUGraphicsPipeline* pipeline)
    {
        //SDL_Log("SetPipelineFile id: %d",pipelines.size() + 1);

        PipelineFile pipelineFile = {pipeline};
        pipelines.push_back(pipelineFile);

        return pipelines.size();
    }
 
    static uint32_t SetModelFile(const std::string& path,std::vector<MeshData> &meshes)
    {
        ModelFile modelFile = {path,meshes,false};
        models.push_back(modelFile);

        return models.size();
    }

    struct TextureFile
    {
        SDL_GPUTextureSamplerBinding textureBind = { };
        const std::string path;
        const int width;
        const int height;
        const int channels;
    };

    struct ShaderFile
    {
        SDL_GPUShader* const program;
        const std::string path;
        const ShaderInfo::Stage type;
    };
    
    struct MeshFile
    {
        uint32_t vertexID;
        uint32_t indexID;
    };


    struct ModelFile
    {
        const std::string path;
        std::vector<MeshData> meshes;
        bool isUploaded = false; // push to GPU
    };

    struct PipelineFile
    {
        SDL_GPUGraphicsPipeline* const program;
    };

    
    static std::vector<ShaderFile> shaders;
    static std::vector<PipelineFile> pipelines;
    static std::vector<TextureFile> textures;
    static std::vector<ModelFile> models;
    
    //Shader
    static ShaderFile GetShader(ShaderHandle handle)
    {
        if((handle.id == 0) || (handle.id > shaders.size()))
        {
            SDL_Log("Error: ShaderHandle id: %d",handle.id);
            SDL_Quit();
        }
        return shaders.at(handle.id - 1);
    }
    
    //Pipeline
    static PipelineFile GetPipeline(PipelineHandle handle)
    {
        if((handle.id == 0) || (handle.id > pipelines.size()))
        {
            SDL_Log("Error: PipelineHandle id: %d",handle.id);
            SDL_Quit();
        }
        return pipelines.at(handle.id - 1);
    }

    //Texture
    static TextureFile GetTexture(TextureHandle handle)
    {
        if((handle.id == 0) || (handle.id > textures.size()))
        {
            SDL_Log("Error: extureHandle id: %d",handle.id);
            SDL_Quit();
        }
        return textures.at(handle.id - 1);
    }
    
    //Model
    static ModelFile* GetModel(ModelHandle handle)
    {
        if((handle.id == 0) || (handle.id > models.size()))
        {
            SDL_Log("Error: ModelHandle id: %d",handle.id);
            SDL_Quit();
        }
        return &models.at(handle.id - 1);
    }


    static void FreeShader()
    {
        for (const auto& shader : shaders)
        {
            SDL_ReleaseGPUShader(device,shader.program);
        }

        shaders.clear();
    }

};

std::vector<Resource::TextureFile> Resource::textures;
std::vector<Resource::ShaderFile> Resource::shaders;
std::vector<Resource::PipelineFile> Resource::pipelines;
std::vector<Resource::ModelFile> Resource::models;



//static SDL_GPUBuffer* vertexBuffer = nullptr;
//static SDL_GPUBuffer* indexBuffer = nullptr;



// 1つのaiMesh（サブメッシュ）を抽出する関数
MeshData ProcessMesh(aiMesh* mesh, const aiScene* scene) 
{
    MeshData result;

    // 1. 頂点データの読み込み
    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;

        // 位置
        vertex.position[0] = mesh->mVertices[i].x;
        vertex.position[1] = mesh->mVertices[i].y;
        vertex.position[2] = mesh->mVertices[i].z;

        // 法線 (aiProcess_GenNormals などを指定していれば入っている)
        if (mesh->HasNormals()) {
            vertex.normal[0] = mesh->mNormals[i].x;
            vertex.normal[1] = mesh->mNormals[i].y;
            vertex.normal[2] = mesh->mNormals[i].z;
        } else {
            vertex.normal[0] = vertex.normal[1] = vertex.normal[2] = 0.0f;
        }

        // UV座標 (第1セットのみ取得)
        if (mesh->mTextureCoords[0]) {
            vertex.texcoord[0] = mesh->mTextureCoords[0][i].x;
            vertex.texcoord[1] = mesh->mTextureCoords[0][i].y;
        } else {
            vertex.texcoord[0] = vertex.texcoord[1] = 0.0f;
        }

        result.vertices.push_back(vertex);
    }

    // 2. インデックスデータの読み込み (aiProcess_Triangulateを指定しているためすべて三角形)
    for (unsigned int i = 0; i < mesh->mNumFaces; i++) 
    {
        aiFace face = mesh->mFaces[i];
        
        for (unsigned int j = 0; j < face.mNumIndices; j++) 
        {
            result.indices.push_back(face.mIndices[j]);
        }
    }

    return result;
}

// ノードを再帰的に走査する関数
void ProcessNode(aiNode* node,const aiScene* scene,std::vector<MeshData>& outMeshes) 
{
    // 現在のノードに紐づくメッシュを処理
    for (unsigned int i = 0; i < node->mNumMeshes; i++) 
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        outMeshes.push_back(ProcessMesh(mesh,scene));
    }

    // 子ノードを再帰的に巡回
    for (unsigned int i = 0; i < node->mNumChildren; i++) 
    {
        ProcessNode(node->mChildren[i],scene,outMeshes);
    }
}

ModelHandle LoadModel(const std::string& path)
{

    Assimp::Importer importer;

    // ロードオプション (フラグ) の指定
    unsigned int flags = 
        aiProcess_Triangulate |           // ポリゴンをすべて三角形に変換
        aiProcess_GenNormals |             // 法線がない場合、自動生成
        aiProcess_CalcTangentSpace |       // 接線（Tangent/Bitangent）を計算
        aiProcess_FlipUVs;                 // 画像の上下反転（必要に応じて）

    const aiScene* scene = importer.ReadFile(path,flags);

    // エラーチェック
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) 
    {
        std::cerr << "Assimp Error: " << importer.GetErrorString() << std::endl;
        SDL_Quit();
    }

    
    // ルートノードから処理を開始
    std::vector<MeshData> outMeshes;
    ProcessNode(scene->mRootNode,scene,outMeshes);

    uint32_t id = Resource::SetModelFile(path,outMeshes);
    SDL_Log("Loaded model: %u",(uint)outMeshes.at(0).indices.size());

    return ModelHandle{ id };
}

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

    if(!sampler) 
    {
        SDL_Log("サンプラーの作成に失敗: %s", SDL_GetError());
    }

    return sampler;
}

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


    TextureHandle t = { Resource::SetTextureFile(gpuTexture,CreateSampler(),filePath,convertedSurface->w,convertedSurface->h,4),convertedSurface->w,convertedSurface->h,4 };

    return t;
}


void UploadVertex(ModelHandle modelHandle)
{
    Resource::ModelFile *model = Resource::GetModel(modelHandle);

    if(model->isUploaded)
    {
        SDL_Log("Model already uploaded: %s",model->path.c_str());
        return;
    }

    for(auto& mesh : model->meshes)
    {

        { // index buffer

            // 2. インデックスバッファの作成
            SDL_GPUBufferCreateInfo bufferInfo = { };

            bufferInfo.size = sizeof(mesh.indices.at(0)) * mesh.indices.size(); // 2バイト × インデックス数
            bufferInfo.usage = SDL_GPU_BUFFERUSAGE_INDEX;

            mesh.indexBuffer = SDL_CreateGPUBuffer(device,&bufferInfo);

            SDL_GPUTransferBufferCreateInfo transferInfo;
            SDL_zero(transferInfo); 
            transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
            transferInfo.size = sizeof(mesh.indices.at(0)) * mesh.indices.size();

            SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device,&transferInfo);

            // データを転送バッファにマップしてコピー
            void* dataPointer = SDL_MapGPUTransferBuffer(device,transferBuffer,false);
            SDL_memcpy(dataPointer,mesh.indices.data(),sizeof(mesh.indices.at(0)) * mesh.indices.size());
            SDL_UnmapGPUTransferBuffer(device,transferBuffer);

            // コマンドバッファを介してアップロードを実行
            SDL_GPUCommandBuffer* command = SDL_AcquireGPUCommandBuffer(device);
            SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(command);

            SDL_GPUTransferBufferLocation location = { };
            location.transfer_buffer = transferBuffer;
            location.offset = 0;

            SDL_GPUBufferRegion indexCopyDescription = { };
            indexCopyDescription.size = sizeof(mesh.indices.at(0)) * mesh.indices.size();
            indexCopyDescription.offset = 0;
            indexCopyDescription.buffer = mesh.indexBuffer;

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
            bufferInfo.size = sizeof(mesh.vertices.at(0)) * mesh.vertices.size();

            mesh.vertexBuffer = SDL_CreateGPUBuffer(device,&bufferInfo);

            transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
            transferInfo.size = sizeof(mesh.vertices.at(0)) * mesh.vertices.size();

            SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device,&transferInfo);
            void* dataPointer = SDL_MapGPUTransferBuffer(device,transferBuffer,false);

            SDL_memcpy(dataPointer,mesh.vertices.data(),sizeof(mesh.vertices.at(0)) * mesh.vertices.size());
            SDL_UnmapGPUTransferBuffer(device,transferBuffer);
            SDL_GPUCommandBuffer* command = SDL_AcquireGPUCommandBuffer(device);
            SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(command);

            SDL_GPUTransferBufferLocation locationBuffer = { };
            locationBuffer.transfer_buffer = transferBuffer;
            locationBuffer.offset = 0;

            SDL_GPUBufferRegion regionBuffer = { };
            regionBuffer.buffer = mesh.vertexBuffer;
            regionBuffer.offset = 0;
            regionBuffer.size = sizeof(mesh.vertices.at(0)) * mesh.vertices.size();

            SDL_UploadToGPUBuffer(copyPass,&locationBuffer,&regionBuffer,false);
            SDL_EndGPUCopyPass(copyPass);

            if(SDL_SubmitGPUCommandBuffer(command) == false) 
            {
                SDL_Log("Failed to submit command buffer: %s",SDL_GetError());
                SDL_Quit();
            }

            SDL_WaitForGPUIdle(device); 
            SDL_ReleaseGPUTransferBuffer(device,transferBuffer);
        }

        SDL_Log("Uploading mesh with %zu vertices and %zu indices",mesh.vertices.size(),mesh.indices.size());
        
        mesh.indices.clear();
        mesh.vertices.clear();
    }
 
    model->isUploaded = true;

    if((Resource::GetModel(modelHandle)->meshes.at(0).indexBuffer == nullptr) || (Resource::GetModel(modelHandle)->meshes.at(0).vertexBuffer == nullptr))
    {
        SDL_Log("   Uploading error");
        SDL_Quit();
    }
}

bool UploadModel(ModelHandle modelHandle)
{
    Resource::ModelFile *model = Resource::GetModel(modelHandle);

    if(model->isUploaded)
    {
        return true;
    }

    SDL_Log("Uploading model: %s",model->path.c_str());

    UploadVertex(modelHandle);

    return true;
}

/*
void InitSprite()
{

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
*/



// eulerAngles is degrees
glm::mat4 GetModelMatrix(const glm::vec3 position,const float eulerAngle,const glm::vec3 scale)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f),position);
    model = glm::rotate(model,glm::radians(eulerAngle),glm::vec3(0.0f,0.0f,1.0f));
    model = glm::scale(model,scale);

    return model;
}


void RecordCommand(const std::vector<RenderData> &renderDatas,PipelineHandle pipeline)
{
    

    SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(device);
    if(!commandBuffer) 
    {
        SDL_Log("Failed to acquire command buffer: %s", SDL_GetError());
        SDL_Quit();
    }

    SDL_GPUTexture* swapchainTexture;
    if(!SDL_AcquireGPUSwapchainTexture(commandBuffer,window,&swapchainTexture,NULL,NULL)) 
    {
        SDL_Log("Failed to acquire swapchain texture: %s", SDL_GetError());
        SDL_SubmitGPUCommandBuffer(commandBuffer); 
        SDL_Quit();
    }

    if(swapchainTexture != NULL) 
    {
        SDL_GPUColorTargetInfo colorTargetInfo = {0};
        colorTargetInfo.texture = swapchainTexture;
        colorTargetInfo.clear_color.r = 0.2f; 
        colorTargetInfo.clear_color.g = 0.4f; 
        colorTargetInfo.clear_color.b = 0.6f; 
        colorTargetInfo.clear_color.a = 1.0f; 
        colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
        colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;


        SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(commandBuffer,&colorTargetInfo,1,NULL);
        SDL_BindGPUGraphicsPipeline(renderPass,Resource::GetPipeline(pipeline).program);

        for(const auto& data : renderDatas)
        {

    
          
            SDL_GPUBufferBinding indexBinding = {}; 
            indexBinding.buffer = Resource::GetModel(data.modelHandle)->meshes.at(0).indexBuffer; // Use the first mesh's index buffer
            indexBinding.offset = 0;
        
            if(indexBinding.buffer == nullptr) 
            {
                SDL_Log("Error: Index buffer is null.");
                SDL_Log("Error: modelHandle id: %d", data.modelHandle.id);
                SDL_Quit();
            }

            SDL_BindGPUIndexBuffer(renderPass,&indexBinding,SDL_GPU_INDEXELEMENTSIZE_32BIT);   

            // Bind vertex and index buffers
            SDL_GPUBufferBinding vertexBinding = {};
            vertexBinding.buffer = Resource::GetModel(data.modelHandle)->meshes.at(0).vertexBuffer;
            vertexBinding.offset = 0;

            if(vertexBinding.buffer == nullptr) 
            {
                SDL_Log("Error: vertex buffer is null.");
                SDL_Log("Error: modelHandle id: %d",data.modelHandle.id);
                SDL_Quit();
            }

            SDL_BindGPUVertexBuffers(renderPass,0,&vertexBinding,1);    
           
            glm::vec4 color = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f); // White color

            SDL_PushGPUFragmentUniformData(commandBuffer,0,&color,sizeof(float) * 4); //worldviewprojection matrix

            // vertex uniform data
            SDL_PushGPUVertexUniformData(commandBuffer,0,&data.matrix,sizeof(data.matrix)); //worldviewprojection matrix
                                                                                            //
/*
            int i = 0;
            for(const auto& textureHandle : data.textureBinds)
            {
                const auto& textureFile = Resource::GetTexture(textureHandle);
                SDL_GPUTextureSamplerBinding textureBinding = textureFile.textureBind;
                SDL_BindGPUFragmentSamplers(renderPass,i,&textureBinding,i + 1); //0から順に１個バインドする
            }
*/
            //SDL_PushGPUFragmentUniformData(commandBuffer,0,&uvOffset,sizeof(UVOffset)); //color
            SDL_DrawGPUIndexedPrimitives(renderPass,132,1,0,0,0);
            //SDL_DrawGPUPrimitives(renderPass,4, 1, 0, 0); 

        }

        SDL_EndGPURenderPass(renderPass);        
    }

    SDL_SubmitGPUCommandBuffer(commandBuffer);



}

// SDL_GPUVertexAttribute attribute_desc[1];
// SDL_GPUVertexBufferDescription buffer_desc[1];
PipelineHandle CreatePipeline(ShaderHandle vertex,ShaderHandle fragment)
{
    // ★修正点1: 属性（位置とUV）が2つあるので、配列のサイズを [2] に増やします
    SDL_GPUVertexAttribute attribute_desc[3]; 
    SDL_GPUVertexBufferDescription buffer_desc[1];

    buffer_desc[0].slot = 0;
    buffer_desc[0].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    buffer_desc[0].instance_step_rate = 0;
    buffer_desc[0].pitch = sizeof(float) * 8; // one vertex consists of 5 floats (X, Y, Z, U, V)
    //buffer_desc[0].pitch = sizeof(float) * 5; // one vertex consists of 5 floats (X, Y, Z, U, V)
    
    // position attribute
    attribute_desc[0].location = 0;
    attribute_desc[0].buffer_slot = 0;
    attribute_desc[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute_desc[0].offset = 0;
    
    // normalize attribute
    attribute_desc[1].location = 1;
    attribute_desc[1].buffer_slot = 0;
    attribute_desc[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute_desc[1].offset = sizeof(float) * 3;

    // uv attribute
    attribute_desc[2].location = 2;
    attribute_desc[2].buffer_slot = 0;
    attribute_desc[2].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
    attribute_desc[2].offset = sizeof(float) * 6;

    SDL_GPUVertexInputState vertex_input_state;
    vertex_input_state.vertex_buffer_descriptions = buffer_desc;
    vertex_input_state.num_vertex_buffers = 1;
    vertex_input_state.vertex_attributes = attribute_desc;
    vertex_input_state.num_vertex_attributes = 3;

    SDL_GPUGraphicsPipelineCreateInfo pipeline_info;
    SDL_zero(pipeline_info);
    
    pipeline_info.vertex_shader = Resource::GetShader(vertex).program;
    pipeline_info.fragment_shader = Resource::GetShader(fragment).program;

    SDL_GPUColorTargetDescription color_target_desc;
    SDL_zero(color_target_desc);

    color_target_desc.blend_state.enable_blend = false;
    color_target_desc.format = SDL_GetGPUSwapchainTextureFormat(device,window);

    pipeline_info.target_info.color_target_descriptions = &color_target_desc;
    pipeline_info.target_info.num_color_targets = 1;
    pipeline_info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pipeline_info.vertex_input_state = vertex_input_state;
    pipeline_info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE; 


    SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device,&pipeline_info);


    PipelineHandle p = PipelineHandle{Resource::SetPipelineFile(pipeline)};
    return p;
}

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

   // InitSprite();
}


ShaderHandle LoadShader(ShaderInfo &info)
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
    
    uint32_t id = Resource::SetShaderFile(shader,info.path,info.stage);
    
    return ShaderHandle{id,info.path,info.stage};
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
    Resource::FreeShader();
    SDL_ReleaseWindowFromGPUDevice(device,window);
    SDL_DestroyGPUDevice(device);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
