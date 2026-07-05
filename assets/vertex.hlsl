// 入力構造体：C言語側の SDL_GPUVertexAttribute (location = 0) と一致させる
struct VSInput
{
    [[vk::location(0)]] float2 pos : POSITION;
};

// 出力構造体：ピクセルシェーダに渡すシステム値
struct VSOutput
{
    float4 pos : SV_Position;
};

// メイン関数
VSOutput main(VSInput input)
{
    VSOutput output;
    // 2次元座標 (X, Y) を 4次元の同次座標 (X, Y, 0.0, 1.0) に変換
    output.pos = float4(input.pos, 0.0, 1.0);
    return output;
}
