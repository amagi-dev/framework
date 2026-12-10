#ifndef ___HIERARCHY_HPP___
#define ___HIERARCHY_HPP___


#include "6_scenes/scene.hpp"

namespace editor
{
    class Hierarchy
    {
    public:

        //
        // Hierarchy() = default;
        //
        // struct Node
        // {
        //     int id;
        //     std::string name;
        //     bool active = true;
        //     std::vector<Node> children;
        // };
        //
        // static std::vector<Node> roots;
        //
        // static int selected_id;
        //
        // static void DrawHierarchyNode(Node& node)
        // {
        //     ImGuiTreeNodeFlags flags =
        //         ImGuiTreeNodeFlags_OpenOnArrow |
        //         ImGuiTreeNodeFlags_OpenOnDoubleClick |
        //         ImGuiTreeNodeFlags_SpanAvailWidth;
        //
        //     if (node.id == selected_id)
        //     {
        //         flags |= ImGuiTreeNodeFlags_Selected;
        //     }
        //
        //     if (node.children.empty())
        //     {
        //         flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
        //     }
        //
        //     // 同じ名前のノードがあっても衝突しないよう ID を Push/Pop する
        //     ImGui::PushID(node.id);
        //
        //     // 非アクティブなオブジェクトを少し薄く表示する例
        //     if (!node.active)
        //     {
        //         ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        //     }
        //
        //     bool open = ImGui::TreeNodeEx("##node", flags, "%s", node.name.c_str());
        //
        //     if (!node.active)
        //     {
        //         ImGui::PopStyleColor();
        //     }
        //
        //     // クリックで選択（矢印クリックのみで開閉したい場合は IsItemClicked() を調整）
        //     if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
        //     {
        //         selected_id = node.id;
        //     }
        //
        //     // 右クリックメニュー（コンテキストメニュー）の例
        //     if(ImGui::BeginPopupContextItem())
        //     {
        //         if(ImGui::MenuItem("Add Child"))
        //         {
        //             static int next_id = 1000;
        //             node.children.push_back(Node{ next_id++, "ChildNode", true, {} });
        //         }
        //         if(ImGui::MenuItem(node.active ? "Disable" : "Enable"))
        //         {
        //             node.active = !node.active;
        //         }
        //
        //         ImGui::EndPopup();
        //     }
        //
        //     // 子ノードがある場合は再帰描画
        //     if (open && !node.children.empty()) {
        //         for (auto& child : node.children) {
        //             DrawHierarchyNode(child);
        //         }
        //         ImGui::TreePop();
        //     }
        //
        //     ImGui::PopID();
        // }
        //
        // static void DrawHierarchyWindow(std::vector<Node>& roots)
        // {
        //     ImGui::Begin("Hierarchy");
        //
        //     for (auto& root : roots) {
        //         DrawHierarchyNode(root);
        //     }
        //
        //     // 空白部分をクリックしたら選択解除
        //     if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered()) {
        //         selected_id = -1;
        //     }
        //
        //     ImGui::End();
        // }
        //
        // static void Render()
        // {
        //
        //     ImGui::Begin("Hierarchy");
        //     {
        //         for (auto& root : roots)
        //         {
        //             DrawHierarchyNode(root);
        //         }
        //
        //         // 空白部分をクリックしたら選択解除
        //         if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered())
        //         {
        //             selected_id = -1;
        //         }
        //
        //         ImGui::End();
        //     }
        // }
        //
    };
}



#endif

