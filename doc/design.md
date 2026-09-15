# Design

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
