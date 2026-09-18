#include "Framework.hpp"

//#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_gpu.h>

#include <SDL3_image/SDL_image.h>
#include <SDL3_shadercross/SDL_shadercross.h>
#include <spirv_cross/spirv_hlsl.hpp>

#include "imgui.h"
#include "backends/imgui_impl_sdlgpu3.h"
#include "imgui_internal.h"

#include "backends/imgui_impl_sdl3.h"

#include <assimp/Importer.hpp>
#include <assimp/light.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <iostream>
#include <filesystem>
#include <vector>
#include <system_error>
#include <assert.h>
#include <strings.h>
#include <string>
#include <vector>

//Mesh
struct MeshFile
{
    SDL_GPUBuffer* vertexBuffer = nullptr;
    SDL_GPUBuffer* indexBuffer = nullptr;
    uint32_t indexID = 0;
    uint32_t vertexID = 0;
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

struct TextureHandle
{
    uint32_t id = 0;
    const int width = 0;
    const int height = 0;
    const int channels = 0;
};



// SDL_GPUにそのまま渡すための頂点構造体
struct VertexAttribute
{
    float position[3] = {0.0f, 0.0f, 0.0f};
    float normal[3] = {0.0f, 0.0f, 0.0f};
    float texcoord[2] = {0.0f, 0.0f};
};



struct Mesh
{
    std::vector<VertexAttribute> vertices;
    std::vector<uint32_t> indices = {};
    unsigned int drawIndexCount = 0;
    SDL_GPUBuffer* vertexBuffer = nullptr;
    SDL_GPUBuffer* indexBuffer = nullptr;
};



namespace fs = std::filesystem;

static SDL_Window* window = nullptr;
static SDL_GPUDevice* device = nullptr;


/*#########################################################
 * INFO: Internal:    resource handle
 *
###########################################################*/
using ShaderMetadata = SDL_ShaderCross_GraphicsShaderMetadata;

struct Pipeline
{
    SDL_GPUGraphicsPipeline *program = NULL;
};

struct TextureFile
{
    SDL_GPUTextureSamplerBinding textureBind = { };
    const std::string path = "";
    const int width = 0;
    const int height = 0;
    const int channels = 0;
};

struct ShaderFile
{
    SDL_GPUShader* const vertexProgram = nullptr;
    ShaderMetadata const vertexMeta = { };

    SDL_GPUShader* const fragmentProgram = nullptr;
    ShaderMetadata const fragmentMeta = { };

    const std::string path = { };
};

struct ModelFile
{
    std::string path = "";
    Mesh mesh = {};
    bool isUploaded = false; // push to GPU
    std::vector<TextureHandle> textureHandles = {};
};


static std::vector<Pipeline> pipelineStates;
static std::vector<ShaderFile> shaders;




inline static std::vector<Pipeline> pipelines;
inline static std::vector<TextureFile> textures;
inline static std::vector<ModelFile> modelFiles;

static uint32_t SetTextureFile(SDL_GPUTexture* texture,SDL_GPUSampler* sampler,const std::string& path,int width,int height,int channels)
{
    SDL_GPUTextureSamplerBinding bind = { };
    bind.texture = texture;
    bind.sampler = sampler;

    TextureFile textureFile = {bind,path,width,height,channels};
    textures.push_back(textureFile);

    return textures.size();
}

// static uint32_t SetShaderFile(SDL_GPUShader* shader,const std::string& path,ShaderInfo::Stage stage)
// {
//     ShaderFile shaderFile = {shader,path,stage};
//     shaders.push_back(shaderFile);
//
//     return shaders.size();
// }
//
/*
static uint32_t SetPipelineFile(SDL_GPUGraphicsPipeline* pipeline)
{
    //SDL_Log("SetPipelineFile id: %d",pipelines.size() + 1);

    PipelineFile pipelineFile = {pipeline};
    pipelines.push_back(pipelineFile);

    return pipelines.size();
}
*/

static uint32_t SetModelFile(const std::string& path,std::vector<Mesh> &meshes)
{
    // ModelFile modelFile = {path,meshes,false};
    // models.push_back(modelFile);
    //
    // return models.size();
    return 0;
}



////Pipeline
//static PipelineFile GetPipeline(PipelineHandle handle)
//{
//    if((handle.id == 0) || (handle.id > pipelines.size()))
//    {
//        SDL_Log("Error: PipelineHandle id: %d",handle.id);
//        SDL_Quit();
//    }
//    return pipelines.at(handle.id - 1);
//}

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
static ModelFile& GetModel(ModelHandle handle)
{
    if((handle.id == 0) || (handle.id > modelFiles.size()))
    {
        SDL_Log("Error: ModelHandle id: %d",handle.id);
        SDL_Quit();
    }


    return modelFiles.at(handle.id - 1);

}


void FreeShader()
{
    for (const auto& shader : shaders)
    {
//         SDL_ReleaseGPUShader(device,shader.program);
    }

    shaders.clear();


    //SDL_SetGPUSwapchainParameters(device,window,SDL_GPUSwapchainComposition::SDL_GPU_SWAPCHAINCOMPOSITION_HDR_EXTENDED_LINEAR,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_MAILBOX);
}

std::vector<TextureHandle> LoadTextureFromMaterial(aiMaterial* material,const aiScene* scene,const fs::path& filePath)
{
    // 拡散反射/ベースカラーテクスチャの数を取得
    unsigned int textureCount = material->GetTextureCount(aiTextureType_DIFFUSE);

    textureCount = material->GetTextureCount(aiTextureType_BASE_COLOR);
    //SDL_Log("Base color texture count: %d",textureCount);

    if (textureCount == 0)
    {
        SDL_Log("Base color texture count: %d",textureCount);
    }


    std::vector<TextureHandle> textures;
    for(unsigned int i = 0; i < textureCount; i++)
    {
        aiString str;
        if (material->GetTexture(aiTextureType_BASE_COLOR,i,&str) == AI_SUCCESS)
        {
            std::string path = str.C_Str();

            auto* embeddedTexture = scene->GetEmbeddedTexture(path.c_str());

            if(embeddedTexture)
            {
                SDL_Log("Embedded texture found: %s",path.c_str());
            }
            else
            {
                std::cout << "-> 外部ファイル参照です: " << str.C_Str() << std::endl;

                fs::path texturePath = filePath.parent_path() / str.C_Str();

                if(!fs::exists(texturePath))
                {
                    SDL_Log("Texture file does not exist: %s",texturePath.string().c_str());
                    SDL_Quit();
                }

                //TextureHandle textureHandle = LoadTexture(texturePath.string().c_str());
                return textures;

            }
        }
    }

    return textures;
}

// Vertex
void BuildMesh(Mesh *const mesh_out,const aiMesh& mesh)
{
    assert(mesh_out && "BuildMesh(): mesh is null");

    // vertices.vertices.reserve(mesh->mNumVertices);

    // Vertices

    // Indices
    for(unsigned int i = 0; i < mesh.mNumFaces; i++)
    {
        const aiFace face = mesh.mFaces[i];
        for(unsigned int j = 0; j < face.mNumIndices; j++)
        {
            if(mesh_out->vertices.size() > 0)
            {
                mesh_out->indices.emplace_back( mesh_out->vertices.size() + face.mIndices[j]);
            }
            else
            {
                mesh_out->indices.emplace_back(face.mIndices[j]);
            }
        }
    }

    for(unsigned int i = 0; i < mesh.mNumVertices; i++)
    {
        VertexAttribute vertex = {};

        // Positions
        vertex.position[0] = mesh.mVertices[i].x;
        vertex.position[1] = mesh.mVertices[i].y;
        vertex.position[2] = mesh.mVertices[i].z;

        // Normals
        if(mesh.HasNormals())
        {
            vertex.normal[0] = mesh.mNormals[i].x;
            vertex.normal[1] = mesh.mNormals[i].y;
            vertex.normal[2] = mesh.mNormals[i].z;
        }
        else
        {
            vertex.normal[0] = 1.0f;
            vertex.normal[1] = 0.0f;
            vertex.normal[2] = 0.0f;
        }

        // UVs
        if(mesh.mTextureCoords[0])
        {
            vertex.texcoord[0] = mesh.mTextureCoords[0][i].x;
            vertex.texcoord[1] = mesh.mTextureCoords[0][i].y;
        }
        else
        {
            vertex.texcoord[0] = 1.0f;
            vertex.texcoord[1] = 0.0f;
        }

        mesh_out->vertices.emplace_back(vertex);
    }


}

// Mesh
void LoadMeshFromNode_Recursive(Mesh *const mesh_out,const aiScene &scene,const aiNode &node)
{
    for(unsigned int i = 0; i < node.mNumMeshes; i++)
    {
        BuildMesh(mesh_out,*scene.mMeshes[node.mMeshes[i]]);
    }

    for(unsigned int i = 0; i < node.mNumChildren; i++)
    {
        LoadMeshFromNode_Recursive(mesh_out,scene,*node.mChildren[i]);
    }
}


/*
 * [User Side]
 * Load Model
 * */


Handle<Model> LoadModel(const char* path)
{
    Assimp::Importer importer;

    // ロードオプション (フラグ) の指定
    const unsigned int flags =
    aiProcess_Triangulate |             // ポリゴンをすべて三角形に変換
    // aiProcess_GenNormals |              // 法線がない場合、自動生成
    aiProcess_CalcTangentSpace |        // 接線（Tangent/Bitangent）を計算
    aiProcess_FlipUVs |                 // 画像の上下反転（必要に応じて）
    aiProcess_GenSmoothNormals;        // 法線がない場合、滑らかな法線を自動生成する
//    aiProcess_JoinIdenticalVertices;    // 重複頂点を結合して法線を共有させる// 画像の上下反転（必要に応じて）

    const aiScene* scene = importer.ReadFile(path,flags);
    assert( (scene != NULL) && importer.GetErrorString());

    // Error check
    if ( (!scene) || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || (!scene->mRootNode) )
    {
        SDL_Log("Assimp Error:  %s",importer.GetErrorString());
        SDL_Quit();
    }

    modelFiles.emplace_back();
    modelFiles.back().path = path;

    LoadMeshFromNode_Recursive(&modelFiles.back().mesh,*scene,*scene->mRootNode);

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

    return Handle<Model>(modelFiles.size() - 1);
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



void UploadVertex(const Handle<Model> &handle)
{
    ModelFile *const model = &modelFiles.at(handle.id);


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

    // model->mesh.indices.clear();
    // model->mesh.vertices.clear();


    model->isUploaded = true;
}




void UploadModel(const Handle<Model> &handle)
{
    ModelFile *const model = &modelFiles.at(handle.id);

    if(model->isUploaded == false)
    {
        UploadVertex(handle);
    }



}

// eulerAngles is degrees
glm::mat4 GetModelMatrix(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale)
{
    glm::vec3 rad = glm::radians(anglesDegrees);

    // 2. 各軸の個別のクォータニオンを作成
    glm::quat qX = glm::angleAxis(rad.x,glm::vec3(1.0f,0.0f,0.0f));
    glm::quat qY = glm::angleAxis(rad.y,glm::vec3(0.0f,1.0f,0.0f));
    glm::quat qZ = glm::angleAxis(rad.z,glm::vec3(0.0f,0.0f,1.0f));

    glm::quat rotation{1.0f,0.0f,0.0f,0.0f};

    // glmのクォータニオンは左手系で、回転の順序はZ->Y->Xです。UnityのようにY->X->Zの順序で回転させたい場合は、以下のように掛け合わせます。
    rotation = qY * qX * qZ;    // Unity style

    glm::mat4 positionMatrix = glm::translate(glm::mat4(1.0f),position);
    glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
    glm::mat4 scaleMatrix    = glm::scale(glm::mat4(1.0f),scale);

    // model matrix = position * rotation * scale
    glm::mat4 model = positionMatrix * rotationMatrix * scaleMatrix;

    return model;
}

glm::mat4 GetModelMatrix_Normal(const glm::vec3 position,const glm::vec3 anglesDegrees,const glm::vec3 scale)
{
    glm::vec3 rad = glm::radians(anglesDegrees);

    // 2. 各軸の個別のクォータニオンを作成
    glm::quat qX = glm::angleAxis(rad.x,glm::vec3(1.0f,0.0f,0.0f));
    glm::quat qY = glm::angleAxis(rad.y,glm::vec3(0.0f,1.0f,0.0f));
    glm::quat qZ = glm::angleAxis(rad.z,glm::vec3(0.0f,0.0f,1.0f));

    glm::quat rotation{1.0f,0.0f,0.0f,0.0f};

    // glmのクォータニオンは左手系で、回転の順序はZ->Y->Xです。UnityのようにY->X->Zの順序で回転させたい場合は、以下のように掛け合わせます。
    rotation = qY * qX * qZ;    // Unity style

    // glm::mat4 positionMatrix = glm::translate(glm::mat4(1.0f),position);
    glm::mat4 rotationMatrix = glm::mat4_cast(rotation);
    glm::mat4 scaleMatrix    = glm::scale(glm::mat4(1.0f),scale);

    glm::mat4 RS = rotationMatrix * scaleMatrix;

    // 逆行列の転置（※スケールに0が含まれないよう注意）
    glm::mat3 normalMatrix3x3 = glm::transpose(glm::inverse(glm::mat3(RS)));

    return glm::mat4(normalMatrix3x3);
}


CommandBuffer::CommandBuffer(const PipelineHandle &handle,const RenderType &type) : type(type)
{
    int width = 0;
    int height = 0;
    bool b = SDL_GetWindowSizeInPixels(window,&width,&height);
    if(b == false)
    {
        SDL_Log("Failed to get window size: %s", SDL_GetError());
        SDL_Quit();
    }
    pipeline = pipelines.at(handle.id).program;

    SDL_zero(depthStencilState);
    depthStencilState.enable_depth_test = true;               // 深度テストを有効化
    depthStencilState.enable_depth_write = true;              // 深度バッファへの書き込みを許可
    depthStencilState.compare_op = SDL_GPU_COMPAREOP_LESS;    // 手前（値が小さい）を優先

    SDL_GPUTextureCreateInfo depth_texture_info = { };
    SDL_zero(depth_texture_info);

    depth_texture_info.type = SDL_GPU_TEXTURETYPE_2D;
    depth_texture_info.format = SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT; // 一般的な24bit深度/8bitステンシル
    depth_texture_info.width = width;
    depth_texture_info.height = height;
    depth_texture_info.layer_count_or_depth = 1;
    depth_texture_info.num_levels = 1;
    depth_texture_info.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;

    depthTexture = SDL_CreateGPUTexture(device,&depth_texture_info);
    assert((depthTexture != NULL) && SDL_GetError());

    SDL_zero(renderPass);
    SDL_zero(commandList);
    SDL_zero(swapchainTexture);
}

void CommandBuffer::Clear()
{

    commandList = SDL_AcquireGPUCommandBuffer(device);
    assert((commandList != NULL) && SDL_GetError());

    //Rendering skip
    if(SDL_WaitAndAcquireGPUSwapchainTexture(commandList,window,&swapchainTexture,NULL,NULL) == false)
    {
        SDL_Log("Failed to acquire swapchain texture: %s", SDL_GetError());
        return;
    }

    // Rendering skip
    if(swapchainTexture == NULL)
    {
        SDL_Log("Swapchain texture is NULL.");
        return;
    }
}

void CommandBuffer::Begin()
{
    SDL_GPUColorTargetInfo colorTargetInfo = {0};
    SDL_zero(colorTargetInfo);

    colorTargetInfo.texture = swapchainTexture;
    colorTargetInfo.clear_color.r = 0.0f;
    colorTargetInfo.clear_color.g = 0.0f;
    colorTargetInfo.clear_color.b = 0.0f;
    colorTargetInfo.clear_color.a = 1.0f;
    colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
    colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;

    SDL_GPUDepthStencilTargetInfo depth_target_info = {};
    SDL_zero(depth_target_info);
    depth_target_info.texture = depthTexture;
    depth_target_info.clear_depth = 1.0f;                   // 一番奥（1.0）で初期化
    depth_target_info.load_op = SDL_GPU_LOADOP_CLEAR;
    depth_target_info.store_op = SDL_GPU_STOREOP_DONT_CARE; // 描画結果を次回フレームに持ち越さない場合

    ImGui_ImplSDLGPU3_PrepareDrawData(ImGui::GetDrawData(),commandList);

    renderPass = SDL_BeginGPURenderPass(commandList,&colorTargetInfo,1,&depth_target_info);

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

void CommandBuffer::Record(const ModelHandle &model,const UniformBuffer &vertexBuffer,const UniformBuffer &fragmentBuffer)
{
    ModelFile &modelFile = modelFiles.at(model.id);

    // Index
    SDL_GPUBufferBinding indexBinding = {};
    SDL_zero(indexBinding);
    indexBinding.buffer = modelFile.mesh.indexBuffer;
    indexBinding.offset = 0;
    SDL_BindGPUIndexBuffer(renderPass,&indexBinding,SDL_GPU_INDEXELEMENTSIZE_32BIT);

    // Vertex
    SDL_GPUBufferBinding vertexBinding = {};
    SDL_zero(vertexBinding);
    vertexBinding.buffer = modelFile.mesh.vertexBuffer;
    vertexBinding.offset = 0;
    SDL_BindGPUVertexBuffers(renderPass,0,&vertexBinding,1);

    // Uniform
    SDL_PushGPUVertexUniformData(commandList,0,vertexBuffer.data,vertexBuffer.size); //worldviewprojection matrix
    SDL_PushGPUFragmentUniformData(commandList,0,fragmentBuffer.data,fragmentBuffer.size); //color



    // Image
    //             for(const auto& textureHandle : data.textureBinds)
    //             {
    //                 size_t counter = (&textureHandle - &data.textureBinds[0]);
    //                 const auto& textureFile = Resource::GetTexture(textureHandle);
    //                 SDL_GPUTextureSamplerBinding textureBinding = textureFile.textureBind;
    //                 SDL_BindGPUFragmentSamplers(renderPass,counter,&textureBinding,counter + 1); //0から順に１個バインドする
    //                 //SDL_BindGPUFragmentSamplers(renderPass,i,&textureBinding,i + 1); //0から順に１個バインドする
    //             }


    SDL_DrawGPUIndexedPrimitives(renderPass,modelFile.mesh.drawIndexCount,1,0,0,0);
}


void CommandBuffer::Submit()
{
    SDL_SubmitGPUCommandBuffer(commandList);
}

// HACK: invalid return value
int GetShaderVertexInput(const ShaderHandle &handle)
{
    const ShaderFile &shaderFile = shaders.at(handle.id);

    for(int i = 0; i < shaderFile.vertexMeta.num_inputs; i++)
    {
        const SDL_ShaderCross_IOVarMetadata *input = &shaderFile.vertexMeta.inputs[i];

        std::cout<<"Input " << i << ": name = " << input->name << ", size = " << input->vector_size << std::endl;
    }

    return 0;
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

Handle<Pipeline> CreatePipeline(const Handle<Shader> &handle,const uint32_t &state)
{
    ShaderFile &shader = shaders.at(handle.id);

    SDL_GPUVertexAttribute attribute_desc[3];
    SDL_GPUVertexBufferDescription buffer_desc[1];

    // Vertex attribute descriptions
    SDL_zero(buffer_desc[0]);
    buffer_desc[0].slot = 0;
    buffer_desc[0].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    buffer_desc[0].instance_step_rate = 0;
    buffer_desc[0].pitch = sizeof(float) * 8; // one vertex consists of 8 floats (X, Y, Z, U, V, NormalX, NormalY, NormalZ)

    // position attribute
    SDL_zero(attribute_desc[0]);
    attribute_desc[0].location = 0;
    attribute_desc[0].buffer_slot = 0;
    attribute_desc[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute_desc[0].offset = 0;

    // normalize attribute
    SDL_zero(attribute_desc[1]);
    attribute_desc[1].location = 1;
    attribute_desc[1].buffer_slot = 0;
    attribute_desc[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attribute_desc[1].offset = sizeof(float) * 3;

    // uv attribute
    SDL_zero(attribute_desc[2]);
    attribute_desc[2].location = 2;
    attribute_desc[2].buffer_slot = 0;
    attribute_desc[2].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
    attribute_desc[2].offset = sizeof(float) * 6;

    // Vertex input state from the descriptions
    SDL_GPUVertexInputState vertex_input_state;
    SDL_zero(vertex_input_state);
    vertex_input_state.vertex_buffer_descriptions = buffer_desc;
    vertex_input_state.num_vertex_buffers = 1;
    vertex_input_state.vertex_attributes = attribute_desc;
    vertex_input_state.num_vertex_attributes = 3;   // attribute type count : position and uv and normal

    SDL_GPUGraphicsPipelineCreateInfo pipeline_info;
    SDL_zero(pipeline_info);

    // Shader program set
    pipeline_info.vertex_shader = (SDL_GPUShader*)shader.vertexProgram;
    pipeline_info.fragment_shader = (SDL_GPUShader*)shader.fragmentProgram;

    SDL_GPUColorTargetDescription color_target_desc;
    SDL_zero(color_target_desc);

    color_target_desc.blend_state.enable_blend = false; // Alpha blend
    color_target_desc.format = SDL_GetGPUSwapchainTextureFormat(device,window);

    SDL_GPUDepthStencilState depth_stencil_state = { };
    depth_stencil_state.enable_depth_test = true;               // 深度テストを有効化
    depth_stencil_state.enable_depth_write = true;              // 深度バッファへの書き込みを許可
    depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;    // 手前（値が小さい）を優先

    pipeline_info.depth_stencil_state = depth_stencil_state;
    pipeline_info.target_info.color_target_descriptions = &color_target_desc;
    pipeline_info.target_info.num_color_targets = 1;
    pipeline_info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pipeline_info.vertex_input_state = vertex_input_state;
    pipeline_info.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT;
    pipeline_info.target_info.has_depth_stencil_target = true;
    pipeline_info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_BACK;
    // pipeline_info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;

    pipeline_info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE; // 必要に応じて CLOCKWISE と入れ替え
    SDL_GPUGraphicsPipeline *const pipeline = SDL_CreateGPUGraphicsPipeline(device,&pipeline_info);

    assert( (pipeline != NULL) && SDL_GetError());

    pipelines.emplace_back(Pipeline{pipeline});

    return Handle<Pipeline>((uint32_t)(pipelines.size() - 1));
}



Handle<Shader> LoadShader(const char* path)
{
    std::string fileData;
    LoadFile(&fileData,path);

    ShaderMetadata vertexMetadata = { };
    ShaderMetadata fragmentMetadata = { };
    SDL_GPUShader *const vertexShader = CreateShader(&vertexMetadata,fileData,ShaderStage::Vertex);
    SDL_GPUShader *const fragmentShader = CreateShader(&fragmentMetadata,fileData,ShaderStage::Fragment);

    shaders.emplace_back(ShaderFile{vertexShader,vertexMetadata,fragmentShader,fragmentMetadata,std::string(path)});

    return Handle<Shader>((uint32_t)(shaders.size() - 1));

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



    // 1. バージョンチェック & コンテキストの作成（必ず一番最初！）
    IMGUI_CHECKVERSION();
    ImGuiContext *context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context); // ※CreateContext内で自動設定されるため本来は省略可能

    // 2. IOの取得（CreateContext の後なら安全に呼び出せる）
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui_ImplSDL3_InitForSDLGPU(window);

    // 3. SDLGPU3 InitInfo に必要なポインタやフォーマットを設定
    ImGui_ImplSDLGPU3_InitInfo info = {};
    info.Device = device; // 事前に作成した SDL_GPUDevice*
    info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(device, window);

    // 4. プラットフォームとレンダラーの初期化
    // ImGui_ImplSDL3_InitForSDLGPU(window);
    ImGui_ImplSDLGPU3_Init(&info);




}


//閉じるべきか？
bool ShouldClose()
{
    SDL_Event event;

    while(SDL_PollEvent(&event))
    {
        ImGui_ImplSDL3_ProcessEvent(&event);
        if(event.key.scancode == SDL_SCANCODE_ESCAPE)
        {
            return true;
        }
    }

    return false;
}

void Close()
{
    // Resource::FreeShader();
    SDL_ReleaseWindowFromGPUDevice(device,window);
    SDL_DestroyGPUDevice(device);
    SDL_DestroyWindow(window);
    SDL_Quit();
}


