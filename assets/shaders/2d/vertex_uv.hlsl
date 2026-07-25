struct VS_INPUT
{
    float3 pos : SV_Position;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 pos : SV_Position;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
};

cbuffer UniformBuffer : register(b0,space1)
{
    float4x4 modelMatrix;
    float4x4 cameraMatrix;
};

VS_OUTPUT main(VS_INPUT input)
{
    float4 localPos = float4(input.pos,1.0);
    float4 pos = mul(mul(cameraMatrix,modelMatrix),localPos);

    VS_OUTPUT output;

    output.pos = pos;
    output.uv = input.uv;
    
    return output;
}
