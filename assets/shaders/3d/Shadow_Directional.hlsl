struct VS_INPUT
{
    float3 position : POSITION;
    float3 normal   : NORMAL;
    float2 uv       : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 position : SV_Position;
};


cbuffer UniformVertex : register(b0, space1)
{
    float4x4 directionalMatrix; // Directional light matrix
};

[shader("vertex")]
VS_OUTPUT Vertex_Main(VS_INPUT input)
{
    float4 vertexPosition = float4(input.position,1.0);
    float4 clipPosition = mul(directionalMatrix,vertexPosition);

    VS_OUTPUT output = (VS_OUTPUT)0;
    output.position = clipPosition;

    return output;
}

[shader("pixel")]
float4 Fragment_Main(VS_OUTPUT input) : SV_Target
{
    float4 clip = mul(directionalMatrix,float4(input.position,1.0f));
    float depth = clip.z / clip.w;
    return float4(depth, depth, depth, 1.0f);

}
