#include "3_systems/ui.hpp"
#include "3_systems/render.hpp"

#include "imgui.h"
#include "ImVectorEditor.h"
#include "imgui_internal.h"
#include "ImGuizmo.h"
#include "imconfig.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"
#include <cstdint>
namespace ui
{

    extern "C"
    {
        extern const char _binary_nerdfont_ttf_start[];
        extern const char _binary_nerdfont_ttf_end[];
        extern const char _binary_nerdfont_ttf_size[];

        extern const char _binary_japanese_otf_start[];
        extern const char _binary_japanese_otf_end[];
        extern const char _binary_japanese_otf_size[];
    }

    void Initialize()
    {
        IMGUI_CHECKVERSION();
        ImGuiContext *context = ImGui::CreateContext();
        ImGui::SetCurrentContext(context);

        ImGuiIO& io = ImGui::GetIO();
        // ImGui_ImplSDL3_InitForSDLGPU(platform::GetWindow());


        std::cout<<"ImGui version: "<<IMGUI_VERSION<<std::endl;
        // font
        int fontSize = 30;
        io.FontGlobalScale = 1.0f;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;   // docking enable
        ImGui::GetStyle().Alpha = 1.0f;


        ImFontConfig config;
        config.FontDataOwnedByAtlas = false; // 静的領域を ImGui に free させない

        ImFont* font = io.Fonts->AddFontFromMemoryTTF(
            (void*)_binary_japanese_otf_start,
            ((size_t)_binary_japanese_otf_end - (size_t)_binary_japanese_otf_start),
            fontSize,
            &config,
            // NULL
            io.Fonts->GetGlyphRangesJapanese() // 英語のみなら nullptr でOK
        );
        //
        // ImFont* font = io.Fonts->AddFontFromMemoryTTF(
        //     (void*)_binary_nerdfont_ttf_start,
        //     reinterpret_cast<uintptr_t>(_binary_nerdfont_ttf_size),
        //     fontSize,
        //     &config,
        //     io.Fonts->GetGlyphRangesJapanese() // 英語のみなら nullptr でOK
        // );


        if (font != nullptr)
        {
            io.FontDefault = font;
        }
        else
        {
            std::cerr << "Failed to load font from memory.  "<< font << std::endl;
        }

        // connect ImGui with SDL3 GPU
        ImGui_ImplSDLGPU3_InitInfo info = { 0 };
        info.Device = (SDL_GPUDevice*)render::GetDevice();
        info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat((SDL_GPUDevice*)render::GetDevice(),platform::GetWindow()); // format only

        ImGui_ImplSDL3_InitForSDLGPU(platform::GetWindow());
        ImGui_ImplSDLGPU3_Init(&info);
    }


    void NewFrame()
    {
        // both are necessary.
        ImGui_ImplSDLGPU3_NewFrame();
        ImGui_ImplSDL3_NewFrame();

        ImGui::NewFrame();
        ImGui::DockSpaceOverViewport(0,ImGui::GetMainViewport());
    }

    void EndFrame()
    {
        ImGui::EndFrame();
        ImGui::Render();
    }


/*
 *
 *       ui::NewFrame();
              if(ImGui::Begin("Hello, world!") == true)
              {
                  // ImVec2 availSize = ImGui::GetContentRegionAvail();

  //                ImTextureID textureID = (ImTextureID)resource::GetRenderTexture_Color(offRenderColor);

                  ImGui::Text("This is some useful text.");

   //               ImGui::Image(textureID, availSize);
              }
              ImGui::End();
        ui::EndFrame();

 * */
}
