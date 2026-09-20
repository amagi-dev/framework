#include "Framework.hpp"

#include <glm/common.hpp>
#include <iterator>
#include <string>


#include "ImGuizmo.h"

#include "Math.hpp"
#include "UI.hpp"
#include "Physics.hpp"

int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");

    UI::Init();
    Physics::Init(glm::vec3(0,0,0));

    ShaderHandle shaderHandle = LoadShader("assets/shaders/3d/fragment.hlsl");

    PipelineHandle pipelineHandle = CreatePipeline(shaderHandle,PipelineStateFlags::None);

    // ModelHandle modelHandle = LoadModel("assets/models/sphere_list.gltf");
    ModelHandle groundHandle = LoadModel("assets/models/ground.gltf");
    ModelHandle cubeHandle = LoadModel("assets/models/cube.gltf");

    UploadModel(groundHandle);
    UploadModel(cubeHandle);


    Camera camera(glm::vec3(0,20,-20),glm::vec3(0,0,0));
    // camera.targetPosition = glm::vec3(0,0,0);

    glm::vec3 direction = glm::vec3(0,0,0);
    glm::vec3 vector = glm::vec3(cos(direction.y) * cos(direction.x), sin(direction.x), sin(direction.y) * cos(direction.x));
    vector = glm::normalize(vector);
    // camera.targetPosition = camera.position + GetRadianToVector(direction);

    // ground

    struct UniformVertex
    {
        glm::mat4 model;
        glm::mat4 viewProjection;
    };

    struct UniformFragment
    {
        glm::vec3 color;
        const float padding = 0.0f; // Padding to align to 16 bytes
    };

    UniformFragment fragmentGround;
    UniformVertex vertexGround;

    vertexGround.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(20,1,20));
    vertexGround.viewProjection = camera.getViewProjection();
    fragmentGround.color = glm::vec3(0,0.4,0);


    UniformFragment fragmentCube;
    UniformVertex vertexCube;
    vertexCube.model = GetModelMatrix(glm::vec3(0,1,0),glm::vec3(0,0,0),glm::vec3(1,1,1));
    vertexCube.viewProjection = camera.getViewProjection();
    fragmentCube.color = glm::vec3(0.4,0,0);


    SetVertexUniform(cubeHandle,&vertexCube,sizeof(UniformVertex));
    SetFragmentUniform(cubeHandle,&fragmentCube,sizeof(UniformFragment));


    SetVertexUniform(groundHandle,&vertexGround,sizeof(UniformVertex));
    SetFragmentUniform(groundHandle,&fragmentGround,sizeof(UniformFragment));




    CommandBuffer commandBuffer(pipelineHandle,CommandBuffer::RenderType::Default);
    const float PI = 3.14159265358979323846f;

    Physics::Add(glm::vec3(0,1,0));





    // 選択中のノードID（静的変数またはクラスのメンバー変数として保持）
    int selectedId = -1;
    int currentID = 0; // ノードの一意なIDを生成するためのカウンタ
    // サンプルの階層データ構造を作成（通常は一度だけ初期化するか、外部から読み込みます）

    UI::Node rootNode;
    rootNode.name = "Root";
    rootNode.children.push_back(UI::Node{"Child 1", {}});
    rootNode.children.at(0).children.push_back(UI::Node{"Child 2", {}});
    rootNode.children.at(0).children.push_back(UI::Node{"Child 3", {}});


    while(ShouldClose() == false)
    {
        UI::Clear();
        {

            ImGui::Begin("\uebb9"" Hierarchy");
            ImGui::Text("Hello, SDL3 GPU + ImGui!");
            if(ImGui::SliderFloat3("Position",glm::value_ptr(camera.position), -50.0f, 50.0f))
            {
                camera.targetPosition = camera.position + GetRadianToVector(direction);
            }

            if(ImGui::SliderFloat2("Direction",glm::value_ptr(direction),-PI / 2,PI / 2))
            {
                camera.targetPosition = camera.position + GetRadianToVector(direction);
            }

            UI::ShowHierarchyNode(rootNode,selectedId,currentID);

        }

        ImGuizmo::Manipulate(
        glm::value_ptr(camera.getView()),        // ビュー行列
        glm::value_ptr(camera.getProjection()),  // 投影行列
        ImGuizmo::TRANSLATE,         // 操作タイプ（TRANSLATE / ROTATE / SCALE）
        ImGuizmo::LOCAL,             // 座標系（LOCAL / WORLD）
        glm::value_ptr(vertexCube.model)        // 操作対象の行列（参照渡し）
        );

        UI::End();

        float mx, my;
        SDL_MouseButtonFlags buttons = SDL_GetMouseState(&mx, &my);

        if(buttons & SDL_BUTTON_MASK(SDL_BUTTON_LEFT))
        {
            // std::cout << "Left "<<std::endl;

            Ray ray = camera.getVectorFromScreen(glm::vec2(mx,my));
            // std::cout<<ray.origin.x <<" , " << ray.origin.y <<" , "<< ray.origin.z <<std::endl;
            // std::cout<<ray.direction.x <<" , " << ray.direction.y <<" , "<< ray.direction.z <<std::endl;


            Physics::RayCast(ray.origin, ray.origin + ray.direction * 200.0f);


        }

        if(buttons & SDL_BUTTON_MASK(SDL_BUTTON_RIGHT))
        {
            // std::cout << "Right "<<std::endl;
        }




        Physics::Update();





        vertexGround.viewProjection = camera.getViewProjection();
        vertexCube.viewProjection = camera.getViewProjection();


        commandBuffer.Clear();
        {

            commandBuffer.Record(groundHandle);

            commandBuffer.Record(cubeHandle);
        }
        commandBuffer.End();


        commandBuffer.Submit(); // Render Window
    }



    Close();    // Close SDL and GPU

    return 0;
}
