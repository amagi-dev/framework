struct VSInput
{
    float3 pos : POSITION;
    float2 uv : UV;
};

float4 main(VSInput input) : SV_Position
{
    return float4(input.pos,1.0);
}
