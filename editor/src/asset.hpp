#ifndef ___ASSET_HPP___
#define ___ASSET_HPP___

#include <vector>
#include "imgui.h"

namespace editor
{
    class Asset
    {
    public:


        struct Type
        {
            std::string name;
            std::string path;
            // ImTextureID icon; // 読み込み済みテクスチャ
            ImTextureRef icon; // 読み込み済みテクスチャ
        };

        static std::vector<Type> g_assets;

        Asset() = default;


        static void Initialize()
        {
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
            g_assets.push_back({"Cube","test path",nullptr});
        }

        static void Render()
        {
            // ImGui::Begin("asset");
            // ImGui::Begin("アセット");
            ImGui::Begin("アセット");
            // ImGui::Begin(u8"アセット");
            {
                const float iconSize = 60 * 2;
                const float padding  = 20.0f;
                const float cellSize = iconSize + padding;

                // 列数 = 利用可能な幅 / セルの幅(最低1列)
                float panelWidth = ImGui::GetContentRegionAvail().x;
                int columns = (int)(panelWidth / cellSize);
                if (columns < 1) columns = 1;

                if(ImGui::BeginTable("AssetGrid",columns))
                {
                    // std::cout<<"dddd"<<std::endl;

                    for(int i = 0; i < (int)g_assets.size(); i++)
                    {
                        Type& asset = g_assets[i];
                        ImGui::TableNextColumn();
                        ImGui::PushID(i);

                        ImFont* font = ImGui::GetFont();
                        ImFontBaked* baked = font->GetFontBaked(60.0f * 2);
                        const ImFontGlyph* glyph = baked->FindGlyph(0xEAE9);

                        ImVec2 btn_size(glyph->X1 - glyph->X0,glyph->Y1 - glyph->Y0);
                        ImTextureRef tex_id = ImGui::GetIO().Fonts->TexID;

                        if(ImGui::ImageButton("ファイル",tex_id,btn_size,ImVec2(glyph->U0,glyph->V0),ImVec2(glyph->U1,glyph->V1)))
                        {

                        }
                        //
                        // double click
                        if(ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(0))
                        {
                            // OpenAsset(asset);
                        }

                        // Drag and Drop
                        if(ImGui::BeginDragDropSource(ImGuiDragDropFlags_None))
                        {
                            // ペイロード: ここではインデックスを渡す(コピーされる)
                            ImGui::SetDragDropPayload("ASSET_ITEM",&i,sizeof(int));

                            // ドラッグ中に表示するプレビュー
                            ImGui::Image(asset.icon, ImVec2(32, 32));
                            ImGui::SameLine();
                            ImGui::TextUnformatted(asset.name.c_str());

                            ImGui::EndDragDropSource();
                        }

                        // ファイル名(折り返し表示)
                        ImGui::TextWrapped("%s", asset.name.c_str());

                        ImGui::PopID();
                    }
                    ImGui::EndTable();
                }
            }
            ImGui::End();
        }


    private:
    };
}



#endif

