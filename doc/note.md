# sdl_gpu 関係のメモ

## HLSL
HLSLにおける ConstantBuffer （または従来の cbuffer 構文）とは
「CPUからGPUへパラメータ（行列、ベクトル、カラー、各種フラグなど）
を一括して送るための専用データバッファ」のことです。
一言で言えば、「シェーダーの中で使える定数のメモリ領域」を定義する仕組みです。


### Shader Model 5.1 以降（DirectX 12 や Vulkan 向け）で導入された書き方です。
```.HLSL
struct MyData
{
    float4x4 worldViewProj;
    float4   lightColor;
    float    time;
};

// 構造体を型として持つバッファとして宣言
ConstantBuffer<MyData> MyParams : register(b0, space0);
```
特徴: シェーダー内では MyParams.lightColor や MyParams.worldViewProj のように、ドット（.）でアクセスします。
構造体の再利用や配列化（ConstantBuffer<MyData> buffers[4]）が容易になるメリットがあります。

基本は読み取り専用です。

使い方はこうです。b0,b1という順番なので.cpp側でも同じように指定する
一つのシェーダーステージでb0からb3までの４つまで使えます。

```.HLSL
ConstantBuffer<MyData> MyParams : register(b0, space0);
ConstantBuffer<MyData> MyParams2 : register(b1, space0);
```


```.cpp
// register(b0) の SceneParams にデータを転送
SDL_PushGPUVertexUniformData(commandBuffer, 0, &sceneData, sizeof(sceneData));

// register(b1) の ObjectParams にデータを転送
SDL_PushGPUVertexUniformData(commandBuffer, 1, &objectData, sizeof(objectData));
```

### TEXCOORD を使う理由
なぜ位置やカラーに TEXCOORD を使うのか？
HLSL（特にDirectX 11以降やVulkan向けのコンパイル）では、
頂点シェーダーの入力セマンティクスとして POSITION や COLOR を使うと、APIやシェーダーコンパイラのバージョンによって「仕様の制約」を受けることがあります。
