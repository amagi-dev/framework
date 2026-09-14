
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
    float3 color  : COLOR0;         // Lighting color
};

cbuffer UniformBuffer : register(b0, space1)
{
    float4x4 modelMatrix;
    float4x4 cameraMatrix;
};

// Lighting parameters
cbuffer LightBuffer : register(b1, space1)
{
    float3 lightDir;        // direction *world space
    float  padding0;

    float3 lightColor;      // Color
    float  padding1;

    float3 ambientColor;    // ambient color
    float  padding2;
};


[shader("vertex")]
VS_OUTPUT Vertex_Main(VS_INPUT input)
{
    float4 localPos = float4(input.pos,1.0);
    float4 pos = mul(mul(cameraMatrix,modelMatrix),localPos);

    // 法線をワールド空間に変換
    // 非一様スケールがある場合は本来 modelMatrix の逆転置行列を使うべき
    float3 worldNormal = normalize(mul((float3x3)modelMatrix, input.normal));

    // ディフューズライティング (Lambert)
    // lightDir は「光源からの向き」として、N・(-L) で計算
    float NdotL = saturate(dot(worldNormal, -normalize(lightDir)));
    float3 diffuse = lightColor * NdotL;

    float3 finalColor = ambientColor + diffuse;

    VS_OUTPUT output;
    output.pos = pos;
    output.normal = worldNormal;
    output.uv = input.uv;
//    output.color = vec3(0,0,1);
    output.color = finalColor;

    return output;
}

struct PS_Input
{
    float4 pos    : SV_Position;
    float3 normal : NORMAL;
    float2 uv     : TEXCOORD0;
    float3 color  : COLOR0;         // Lighting color

};

[shader("pixel")]
float4 Fragment_Main(PS_Input input) : SV_Target
{
    float3 outColor = input.color.rgb;
    float4 finalColor = float4(outColor, 1.0); // Set alpha to 1.0 for opaque output


    return finalColor;
}
