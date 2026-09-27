# データ構造




# 0 core

- 数学
- 共通データ　構造体、など

# 1 platform
PCなのでここではwidonw


# 2 render
描画を管理する
VRAMデータ管理を管理


# 3 resource
RAMリソースをrenderをハンドルで管理する

# 4 scene
シーンを管理する



## オブジェクトデータについて
Transform,MeshRenderer,Material とりえずこのデータを一つのオブジェクトデータとする。
Collisionは後で入れる。

## 描画データとは

- mesh
- material
    - textureID
    - shaderID
    - uniformBufferID
とりえずこの3つを描画データとする。


## Handle IDについて
型はsize_t


