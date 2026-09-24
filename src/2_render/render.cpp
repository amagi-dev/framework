#include "2_render/render.hpp"


namespace render
{
    void CreatePass_Color()
    {
        SDL_GPUColorTargetInfo colorTargetInfo = { 0 };
        SDL_zero(colorTargetInfo);

    // colorTargetInfo.texture = swapchainTexture;                             // カラーターゲットテクスチャを指定
        colorTargetInfo.clear_color = (SDL_FColor){ 0.0f, 0.0f, 0.0f, 1.0f };   // 黒背景
        colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;                         // 開始時にクリア
        colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;                       // 終了時に結果を保存

    }

    void CreatePass_Depth()
    {

        SDL_GPUDepthStencilTargetInfo depthInfo = {};
        SDL_zero(depthInfo);

        // depthInfo.texture = resource::GetRenderTexture().texture; // depth texture
        depthInfo.clear_depth = 1.0f;                   // clear depth value
        depthInfo.load_op = SDL_GPU_LOADOP_CLEAR;
        depthInfo.store_op = SDL_GPU_STOREOP_DONT_CARE;


    }

    size_t CreateShader(const std::string &source)
    {
        SDL_ShaderCross_GraphicsShaderMetadata vertexMetadata = { };
        SDL_ShaderCross_GraphicsShaderMetadata fragmentMetadata = { };

        SDL_GPUShader *const vertexShader = render::CompileShader(&vertexMetadata,source,render::ShaderStage::Vertex);
        SDL_GPUShader *const fragmentShader = render::CompileShader(&fragmentMetadata,source,render::ShaderStage::Fragment);

        render::shaders.emplace_back(render::Shader{vertexShader,fragmentShader});

        return render::shaders.size() - 1;
    }

    size_t CreatePipeline(const Shader &shader,const PipelineInfo &info)
    {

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
        colorDescription.format = SDL_GetGPUSwapchainTextureFormat(device,platform::window);

        SDL_GPUGraphicsPipelineCreateInfo pipelineInfo;
        SDL_zero(pipelineInfo);

        // Shader program set
        pipelineInfo.vertex_shader = (SDL_GPUShader*)shader.vertex;
        pipelineInfo.fragment_shader = (SDL_GPUShader*)shader.fragment;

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


        pipelines.emplace_back(Pipeline{pipeline,info});

        return pipelines.size() - 1;
    }

    inline void Initialize()
    {

        device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXBC,true,NULL);

        if (device == NULL)
        {
            SDL_Log("GPU Device creation failed: %s", SDL_GetError());
            SDL_DestroyWindow(platform::window);
            SDL_Quit();
        }

        if(SDL_ClaimWindowForGPUDevice(device,platform::window) == false)
        {
            SDL_Log("Claim window failed: %s", SDL_GetError());

            SDL_DestroyGPUDevice(device);
            SDL_DestroyWindow(platform::window);
            SDL_Quit();
        }

        if (SDL_WindowSupportsGPUSwapchainComposition(device,platform::window,SDL_GPU_SWAPCHAINCOMPOSITION_HDR10_ST2084) == true)
        {
            SDL_SetGPUSwapchainParameters(device,platform::window,SDL_GPU_SWAPCHAINCOMPOSITION_HDR10_ST2084,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_IMMEDIATE);
        }
        else if(SDL_WindowSupportsGPUSwapchainComposition(device,platform::window,SDL_GPU_SWAPCHAINCOMPOSITION_SDR) == true)
        {
            SDL_SetGPUSwapchainParameters(device,platform::window,SDL_GPU_SWAPCHAINCOMPOSITION_SDR,SDL_GPUPresentMode::SDL_GPU_PRESENTMODE_IMMEDIATE);
        }
        else
        {
            SDL_Log("Swapchain composition not supported: %s", SDL_GetError());
            SDL_DestroyGPUDevice(device);
            SDL_DestroyWindow(platform::window);
            SDL_Quit();
        }

    }


}
