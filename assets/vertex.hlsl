struct VSInput
{
    float3 pos : POSITION;
    float2 uv : TEXCOORD0;
};

cbuffer UniformBuffer : register(b0,space1)
{

    float4x4 modelMatrix;
    float4x4 cameraMatrix;
};

float4 main(VSInput input) : SV_Position
{
    float4 localPos = float4(input.pos,1.0);

    float4 pos = mul(mul(cameraMatrix,modelMatrix),localPos);
    
    return pos;
}
