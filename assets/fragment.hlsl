
// 入力構造体：頂点シェーダの出力と一致させる
struct PSInput
{
    float4 pos : SV_Position;
};

// メイン関数：レンダーターゲット（画面）に RGBA カラーを出力
float4 main(PSInput input) : SV_Target
{
    // 赤色 (R=1, G=0, B=0, A=1) を返す
    return float4(1.0f, 0.0f, 0.0f, 1.0f);
}
