#include "4_systems/ui.hpp"
#include "4_systems/render.hpp"

namespace ui
{
    void Initialize()
    {

        IMGUI_CHECKVERSION();
        ImGuiContext *context = ImGui::CreateContext();
        ImGui::SetCurrentContext(context);

        ImGuiIO& io = ImGui::GetIO();
        ImGui_ImplSDL3_InitForSDLGPU(platform::GetWindow());

        io.FontGlobalScale = 2.0f;
        const float fontSize = 22.0f;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

        ImGui::GetStyle().Alpha = 1.0f;
        io.Fonts->AddFontFromFileTTF("assets/fonts/nerdfont.ttf",fontSize);

        ImGui_ImplSDLGPU3_InitInfo info = { 0 };
        info.Device = (SDL_GPUDevice*)render::GetDevice();
        info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat((SDL_GPUDevice*)render::GetDevice(),platform::GetWindow());

        ImGui_ImplSDLGPU3_Init(&info);
    }



    void NewFrame()
    {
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
