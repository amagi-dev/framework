/* #########################################################################################

    one color rederer

######################################################################################### */





/*#########################################################################################
# Vertex Shader
#########################################################################################*/



struct VS_INPUT
{
    float3 pos    : POSITION;
    float3 normal : NORMAL;
    float2 uv     : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 pos    : SV_Position;
    float3 normal : NORMAL;
    float2 uv     : TEXCOORD0;
};

cbuffer UniformBuffer : register(b0, space1)
{
    float4x4 modelMatrix;   // Model matrix
    float4x4 cameraMatrix;  // Camera matrix
};


[shader("vertex")]
VS_OUTPUT Vertex_Main(VS_INPUT input)
{
    float4 localPos = float4(input.pos,1.0);
    float4 pos = mul(mul(cameraMatrix,modelMatrix),localPos);

    VS_OUTPUT output;
    output.pos = pos;

    return output;
}


/*#########################################################################################
# Fragment Shader
#########################################################################################*/
struct PS_Input
{
    float4 pos : SV_Position;
    float3 normal : NORMAL;
    float2 uv  : TEXCOORD0;
};

cbuffer Uniform : register(b0,space3)
{
    float4 color;
};

[shader("pixel")]
float4 Fragment_Main(PS_Input input) : SV_Target
{
    float4 outColor = color;
    outColor.a = 1.0f;

    return outColor;
}

