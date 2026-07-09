
// uniform data
cbuffer TransformBuffer : register(b0)
{
    float4x4 worldViewProjection; // 行列（位置変換用）
};

// input vertex data
struct VERTEX_INPUT
{
    float2 position : POSITION;  // 頂点座標
    //float4 position : POSITION;  // 頂点座標
};


float4 main(VERTEX_INPUT input) : SV_POSITION
{
    //return mul(worldViewProjection,input.position);

    return float4(input.position,0.0,1.0);
}
