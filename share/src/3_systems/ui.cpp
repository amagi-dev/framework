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
    static ImGuiIO *io = NULL;
    static ImFont *japaneseFont = NULL;
    static ImFont *iconFont = NULL;
    static int fontSize = 30;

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

        io = &ImGui::GetIO();   // get ImGUI IO pointer

        // font
        io->FontGlobalScale = 1.0f;                         // global scale
        io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;  // docking enable
        ImGui::GetStyle().Alpha = 1.0f;                     // not transparent

        ImFontConfig config = ImFontConfig();   // init
        config.FontDataOwnedByAtlas = false;    // IMGUI will do not free the memory

        // jaapanese font
        japaneseFont = io->Fonts->AddFontFromMemoryTTF(
            (void*)_binary_japanese_otf_start,
            ((size_t)_binary_japanese_otf_end - (size_t)_binary_japanese_otf_start),
            fontSize,
            &config,
            io->Fonts->GetGlyphRangesJapanese() // added Japanese
        );

        // icon font
        iconFont = io->Fonts->AddFontFromMemoryTTF(
            (void*)_binary_nerdfont_ttf_start,
            ((size_t)_binary_nerdfont_ttf_end - (size_t)_binary_nerdfont_ttf_start),
            fontSize,
            &config,
            NULL    // beacouse the font is icons font.
        );




        // ImGUI asserts
        IM_ASSERT(iconFont != NULL);
        IM_ASSERT(japaneseFont != NULL);
    }

    void IntegrateWithRenderer()
    {
        assert(io != NULL && "Not initialized ImGUI context. Call ui::Initialize() first.");


        // connect SDL3_GPU with ImGUI
        ImGui_ImplSDLGPU3_InitInfo info = { 0 };
        info.Device = (SDL_GPUDevice*)render::GetDevice();
        info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat((SDL_GPUDevice*)render::GetDevice(),platform::GetWindow()); // NOTE: get only the swap chain format.

        // integrating SDL3_GPU with ImGUI
        ImGui_ImplSDL3_InitForSDLGPU(platform::GetWindow());
        ImGui_ImplSDLGPU3_Init(&info);
    }

    void NewFrame()
    {
        // both are necessary.
        ImGui_ImplSDLGPU3_NewFrame();
        ImGui_ImplSDL3_NewFrame();


        // new frame
        ImGui::NewFrame();
        ImGui::DockSpaceOverViewport(0,ImGui::GetMainViewport());
    }

    void EndFrame()
    {
        // end frame and render swap chain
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
