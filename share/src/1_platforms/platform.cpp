#include "1_platforms/platform.hpp"
#include "box3d/box3d.h"


#include "imgui.h"
#include "ImVectorEditor.h"
#include "imgui_internal.h"
#include "ImGuizmo.h"
#include "imconfig.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"



namespace platform
{
    static SDL_Window *window = NULL;


    void Initialize(const glm::ivec2 windowSize,const char* windowTitle)
    {
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
        //SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland,x11");

        SDL_SetHint(SDL_HINT_RENDER_GPU_DEBUG, "1"); // "0" で無効
        if(SDL_Init(SDL_INIT_VIDEO) == false)
        {
            std::cerr << "SDL3 init faild: " << SDL_GetError() << std::endl;
            SDL_Quit();
        }

        // SDL_WindowFlags flags = 0;
        SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
        window = SDL_CreateWindow(windowTitle,windowSize.x,windowSize.y,flags);

        if (window == NULL)
        {
            SDL_Log("Window creation failed: %s", SDL_GetError());
            SDL_Quit();
        }

        SDL_SetWindowBordered(window,true);
    // if (SDL_WindowSupportsGPUPresentMode(device, window, SDL_GPU_PRESENTMODE_IMMEDIATE)){ }  // check vsync support
    }

    //
    // core::Ray GetVectorFromScreen(const glm::vec2 &mousePosition,const glm::mat4 &view,const glm::mat4 &projection)
    // {
    //     glm::ivec2 windowSize;
    //     glm::vec2 ndc;
    //     SDL_GetWindowSizeInPixels(GetWindow(),&windowSize.x,&windowSize.y);
    //     ndc.x = (2.0f * mousePosition.x) / windowSize.x  - 1.0f;
    //     ndc.y = 1.0f - (2.0f * mousePosition.y) / windowSize.y;  // Y反転
    //
    //
    //     glm::vec4 viewport(0, 0, windowSize.x, windowSize.y);
    //
    //     // ニアプレーン上の点（winZ = 0.0）
    //     // glm::vec3 nearPoint = glm::unProject(
    //     //     glm::vec3(mousePosition.x, windowSize.y - mousePosition.y, 0.0f),  // Y反転に注意
    //     //     view, projection,viewport
    //     // );
    //
    //     // ファープレーン上の点（winZ = 1.0）
    //     glm::vec3 farPoint = glm::unProject(
    //         glm::vec3(mousePosition.x,windowSize.y - mousePosition.y,1.0f),
    //         view,projection,viewport
    //     );
    //
    //     glm::vec3 origin = glm::vec3(glm::inverse(view)[3]);    // Camera position
    //     glm::vec3 rayDirection = glm::normalize(farPoint - origin);
    //
    //     return core::Ray{origin,rayDirection};
    // }
    //
    bool ShouldClose()
    {
        // deltaTime = currentTime - prevTime;
        // prevTime = currentTime;

        SDL_Event event;

        while(SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if(event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                return true;
            }
        }

        // currentTime = SDL_GetTicks() * 0.001f;

        return false;
    }


    SDL_Window* GetWindow()
    {
        return window;
    }

};
