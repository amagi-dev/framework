#ifndef ___UI_HPP___
#define ___UI_HPP___

#include "imgui.h"
namespace ui
{
    void Initialize();
    void NewFrame();
    void EndFrame();



}


/* back up
             ImGui::BeginMainMenuBar();
            {
                if(ImGui::BeginMenu("File"))
                {
                    if(ImGui::MenuItem("New","Ctrl+N"))
                    {

                    }

                    if(ImGui::MenuItem("Open...","Ctrl+O"))
                    {

                    }

                    ImGui::Separator();
                    if(ImGui::MenuItem("Exit","Alt+F4"))
                    {

                    }

                    ImGui::EndMenu();
                }

                if(ImGui::BeginMenu("Edit"))
                {
                    ImGui::EndMenu();
                }


                if(ImGui::BeginMenu("Add"))
                {

                    if(ImGui::BeginMenu("Object","Shift + A"))
                    {
                        if(ImGui::MenuItem("Cube","Cube mesh"))
                        {
                            std::cout<<"Add Cube"<<std::endl;
                        }

                        ImGui::EndMenu();
                    }

                    ImGui::EndMenu();
                }
            }
            ImGui::EndMainMenuBar();


            if(ImGui::Begin("Hierarchy") == true)
            {
                ImGui::Text("This is sample text");

            }
            ImGui::End();

            if(ImGui::Begin("Scene View") == true)
            {
                ImGui::Text("This is some useful text.");

                ImVec2 availSize = ImGui::GetContentRegionAvail();
                ImTextureID textureID = (ImTextureID)resource::GetRenderTexture_Color(offColor);
                ImGui::Image(textureID,availSize);
            }
            ImGui::End();

            if(ImGui::Begin("Game View") == true)
            {
                ImGui::Text("This is some useful text.");
            }
            ImGui::End();

            if(ImGui::Begin("Inspector") == true)
            {
                ImGui::Text("This is sample text");

            }
            ImGui::End();




            if(ImGui::Begin("Asset") == true)
            {
                ImGui::Text("This is sample text");

            }
            ImGui::End();


        }


 * */

#endif
