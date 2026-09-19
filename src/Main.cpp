#include "Framework.hpp"

#include <string>
#include "UI.hpp"

int main()
{

    Init(glm::ivec2(2560,1440),"SDL3 Test");

    UI::Init();
    ShaderHandle shaderHandle = LoadShader("assets/shaders/3d/fragment.hlsl");

    PipelineHandle pipelineHandle = CreatePipeline(shaderHandle,PipelineStateFlags::None);

    // ModelHandle modelHandle = LoadModel("assets/models/sphere_list.gltf");
    ModelHandle groundHandle = LoadModel("assets/models/ground.gltf");
    ModelHandle cubeHandle = LoadModel("assets/models/cube.gltf");

    UploadModel(groundHandle);
    UploadModel(cubeHandle);


    Camera camera(glm::vec3(0,20,-5),glm::vec3(0,0,0));


    glm::vec3 direction = glm::vec3(0,0,0);
    glm::vec3 vector = glm::vec3(cos(direction.y) * cos(direction.x), sin(direction.x), sin(direction.y) * cos(direction.x));
    vector = glm::normalize(vector);
    camera.target = camera.position + GetRadianToVector(direction);

    // ground

    struct GroundVertex
    {
        glm::mat4 model;
        glm::mat4 viewProjection;
    };

    struct GroundFragment
    {
        glm::vec3 color;
        float padding;
    };

    GroundVertex vertexGround;
    GroundFragment fragmentGround;
    ShaderUniform uniformGround;

    vertexGround.model = GetModelMatrix(glm::vec3(0,0,0),glm::vec3(0,0,0),glm::vec3(20,1,20));
    vertexGround.viewProjection = camera.getViewProjection();

    fragmentGround.color = glm::vec3(0,0.4,0);

    uniformGround.vertex.data = &vertexGround;
    uniformGround.vertex.size = sizeof(GroundVertex);

    uniformGround.fragment.data = &fragmentGround;
    uniformGround.fragment.size = sizeof(GroundFragment);


    // cube

    struct CubeVertex
    {
        glm::mat4 model;
        glm::mat4 viewProjection;
    };

    struct CubeFragment
    {
        glm::vec3 color;
        float padding;
    };

    CubeVertex vertexCube;
    CubeFragment fragmentCube;
    ShaderUniform uniformCube;

    vertexCube.model = GetModelMatrix(glm::vec3(0,4,0),glm::vec3(0,0,0),glm::vec3(1,1,1));
    vertexCube.viewProjection = camera.getViewProjection();

    fragmentCube.color = glm::vec3(0.4,0,0);

    uniformCube.vertex.data = &vertexCube;
    uniformCube.vertex.size = sizeof(CubeVertex);

    uniformCube.fragment.data = &fragmentCube;
    uniformCube.fragment.size = sizeof(CubeFragment);

    CommandBuffer commandBuffer(pipelineHandle,CommandBuffer::RenderType::Default);
    const float PI = 3.14159265358979323846f;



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

            ImGui::Begin("\uebb9"   " Hierarchy");
            ImGui::Text("Hello, SDL3 GPU + ImGui!");
            if(ImGui::SliderFloat3("Position",glm::value_ptr(camera.position), -50.0f, 50.0f))
            {
                glm::vec3 vector = glm::vec3(cos(direction.y) * cos(direction.x), sin(direction.x), sin(direction.y) * cos(direction.x));
                vector = glm::normalize(vector);
                camera.target = camera.position + GetRadianToVector(direction);
            }

            if(ImGui::SliderFloat2("Direction",glm::value_ptr(direction),-PI / 2,PI / 2))
            {
                glm::vec3 vector = glm::vec3(cos(direction.y) * cos(direction.x), sin(direction.x), sin(direction.y) * cos(direction.x));
                vector = glm::normalize(vector);
                camera.target = camera.position + GetRadianToVector(direction);
                // camera.target = camera.position + vector;
            }

            UI::ShowHierarchyNode(rootNode,selectedId,currentID);

        }
        UI::End();











        vertexGround.viewProjection = camera.getViewProjection();
        vertexCube.viewProjection = camera.getViewProjection();


        commandBuffer.Clear();
        {



            commandBuffer.Record(groundHandle,uniformGround.vertex,uniformGround.fragment);

            commandBuffer.Record(cubeHandle,uniformCube.vertex,uniformCube.fragment);
        }
        commandBuffer.End();


        commandBuffer.Submit(); // Render Window
    }



    Close();    // Close SDL and GPU

    return 0;
}
