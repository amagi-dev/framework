
struct VS_INPUT
{
    float3 position : POSITION;
    float3 normal   : NORMAL;
    float2 uv       : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 position                 : SV_Position;
    float3 fragmentWorldPosition    : TEXCOORD0;
    float3 normalWorldPosition      : TEXCOORD1;
};

cbuffer UniformBuffer : register(b0, space1)
{
    float4x4 modelMatrix;
    //float4x4 viewMatrix;
    //float4x4 projectionMatrix;
    float4x4 viewProjectionMatrix;
    float4x4 normalMatrix;
};

// Fragment
cbuffer LightBuffer : register(b0, space3)
{
    float3 direction;        // direction *world space
    float  padding0;

    float3 lightColor;      // Color
    float  padding1;

    float3 ambientColor;    // ambient color
    float  padding2;
};

[shader("vertex")]
VS_OUTPUT Vertex_Main(VS_INPUT input)
{
    float4 vertexPosition = float4(input.position,1.0);

    float4 worldPosition = mul(modelMatrix,vertexPosition); // Transform to world space
    float4 clipPosition = mul(viewProjectionMatrix,worldPosition);      // Transform to clip space

    VS_OUTPUT output = (VS_OUTPUT)0;

    output.position = clipPosition;

    //output.fragmentWorldPosition = worldPosition.xyz;
    output.normalWorldPosition = normalize(mul(input.normal,(float3x3)normalMatrix));

    //output.normalWorldPosition = normalize(mul(input.normal,(float3x3)normalMatrix));

    return output;
}

[shader("pixel")]
float4 Fragment_Main(VS_OUTPUT input) : SV_Target
{

    // VSから補間されて届いた法線を、ピクセル単位で再度正規化（必須）
    float3 N = normalize(input.normalWorldPosition);
    float3 L = normalize(-direction); // 光源の方向は逆向きにする

    // 1. 環境光
    float3 ambient = ambientColor;

    // 2. 拡散反射
    float diff = saturate(dot(N,L));

    float3 diffuse = diff * lightColor;

    float3 result = diffuse;

    return float4(result, 1.0);

    //return float4(N * 0.5 + 0.5, 1.0);    //debug
}
