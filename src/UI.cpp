#include "UI.hpp"
#include "Framework.hpp"

#include "imgui.h"
#include "ImGuizmo.h"
#include "imconfig.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"

void UI::Init()
{
    IMGUI_CHECKVERSION();
    ImGuiContext *context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);

    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplSDL3_InitForSDLGPU(GetWindow());


    io.FontGlobalScale = 2.0f;
    const float fontSize = 16.0f;
    // io.Fonts->AddFontDefault();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;


    io.Fonts->AddFontFromFileTTF("assets/fonts/nerdfont.ttf",fontSize);

    //
    // // 1) 本文フォント
    // io.Fonts->AddFontFromFileTTF("assets/fonts/japanese.ttf",fontSize);
    //
    // // 2) Nerd Font を合成
    // ImFontConfig cfg;
    // cfg.MergeMode = true;
    // cfg.PixelSnapH = true;
    // // cfg.GlyphOffset.y = 1.0f;  // アイコンの縦位置がずれる場合に調整
    //
    // io.Fonts->AddFontFromFileTTF("assets/fonts/icon.ttf",fontSize,&cfg);
    //



    ImGui_ImplSDLGPU3_InitInfo info = {0};
    info.Device = GetDevice();
    info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(GetDevice(), GetWindow());


    ImGui_ImplSDLGPU3_Init(&info);
}

void UI::Clear()
{

    ImGui_ImplSDLGPU3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGuizmo::BeginFrame();

    ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_PassthruCentralNode;
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), dockspace_flags);

    ImGuizmo::SetRect(0,0,2560,1440);
}

void UI::End()
{
    ImGui::End();
    ImGui::EndFrame();
    ImGui::Render();
}


// 再帰的にツリーを描画する関数
void UI::ShowHierarchyNode(const Node& node, int& selectedId, int currentId)
{
    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick;

    // 子ノードがない場合はリーフ（葉）として扱う
    if(node.children.empty())
    {
        flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }

    // 選択状態の判定
    if(selectedId == currentId)
    {
        flags |= ImGuiTreeNodeFlags_Selected;
    }

    // ノードの展開・描画
    bool isOpen = ImGui::TreeNodeEx((void*)(intptr_t)currentId, flags, "%s", node.name.c_str());

    // クリック時の選択処理
    if(ImGui::IsItemClicked())
    {
        selectedId = currentId;
    }

    // 子ノードの描画
    if(isOpen && !node.children.empty())
    {
        int childId = currentId * 10; // IDの簡易生成例
        for (const auto& child : node.children)
        {
            ShowHierarchyNode(child, selectedId, ++childId);
        }

        ImGui::TreePop(); // TreeNodeが開いた場合は必ずTreePopを呼ぶ

    }
}
