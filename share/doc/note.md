# sdl_gpu 関係のメモ

## HLSL
HLSLにおける ConstantBuffer （または従来の cbuffer 構文）とは
「CPUからGPUへパラメータ（行列、ベクトル、カラー、各種フラグなど）
を一括して送るための専用データバッファ」のことです。
一言で言えば、「シェーダーの中で使える定数のメモリ領域」を定義する仕組みです。


### Shader Model 5.1 以降（DirectX 12 や Vulkan 向け）で導入された書き方です。
```.hlsl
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


### マテリアル情報
- すべてのマテリアルをロード
- すべてのメッシュをロード
- メッシュごとに使ってるマテリアルを紐付ける


### Assimp のついて

#### aiNode


#### mMeshes
そのノードが持っているメッシュの番号リスト

#### mChildre
そのノードの子のノード aiNode型です



### Sprite vertex
```.cpp

    typedef struct Vertex
    {
        float x,y,z;
        float u,v;
    } Vertex;

    Vertex spriteVertices[4] = {
    //   【位置座標: X, Y, Z】      【UV座標: U, V】
    { -0.5f,  0.5f, 0.0f,     0.0f, 0.0f }, // 0: 左上 (テクスチャの左上)
    {  0.5f,  0.5f, 0.0f,     1.0f, 0.0f }, // 1: 右上 (テクスチャの右上)
    { -0.5f, -0.5f, 0.0f,     0.0f, 1.0f }, // 2: 左下 (テクスチャの左下)
    {  0.5f, -0.5f, 0.0f,     1.0f, 1.0f }  // 3: 右下 (テクスチャの右下)
                                            //
    };

    // 四角形を2つの三角形（左上・右上・左下 と 左下・右上・右下）に分ける指示書
    Uint16 spriteIndices[6] = {
    0, 1, 2,  // 1つ目の三角形（左上 -> 右上 -> 左下）
    1, 3, 2   // 2つ目の三角形（左下 -> 右上 -> 右下）
    };


```


## バイトアライメント
16バイト単位で収まるようにする



# Design

##



## 設計思想

-シンプル
-簡単

## アセット管理

- すべてハンドル管理
- vectorで管理する
- Handle構造体でそれぞれのアセット識別する

## コーディングルール

### 関数名

- アッパーキャメルケース

### 関数の引数

- 引数の型は`const`参照で渡す
- 引数は`&`する (int,float,double,boolean,charは除く)
- 参照先が変更される場合は`*`参照で渡す
- 参照先が変更される引数は一番左側に記述する

```cpp
void foo( MeshData *const meshData, const std::string& name,const int id);
```

## Shader

### register() について

#### 頂点
(bn,space1) Uniform

#### フラグメント
(bn,space3) Uniform




# Functions

## Init

初期化

## Close

終了処理


## LoadShaderFile()

シェーダーファイル(.hlsl)をロードしてコンパイル(SPIR-V)する。


## シェーダ利用関係について

シェーダーはPipeline通して利用する



### ロードデータ関係
ストレージからロードする関数はLoad系にする
構造体名には TextureFileなどのFileという名前をつける


### パイプラインで指定するもの

- ラスタライザ
- ブレンド状態
- 頂点入力状態
- 深度テスト
- 頂点を三角形、点、線どうするか？




## Material

- shader
- pipeline
- texture / sampler
- parameter



