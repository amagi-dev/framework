struct VS_INPUT
{
    float3 position : POSITION;
    float3 normal   : NORMAL;
    float2 uv       : TEXCOORD0;
};


// output from vertex stage
struct VS_OUTPUT
{
    float4 position : SV_Position;
};

cbuffer UniformVertex : register(b0, space1)
{
    float4x4 modelMatrix;
    float4x4 viewProjectionMatrix;
};

cbuffer UniformFragment : register(b0, space3)
{
    float3 color;
    float padding; // Padding to align to 16 bytes
};

[shader("vertex")]
VS_OUTPUT vertex_main(VS_INPUT input)
{
    float4 vertexPosition = float4(input.position,1.0);
    float4 worldPosition = mul(modelMatrix,vertexPosition);
    float4 clipPosition = mul(viewProjectionMatrix,worldPosition);


    VS_OUTPUT output = (VS_OUTPUT)0;
    output.position = clipPosition;

    return output;
}

[shader("pixel")]
float4 pixel_main(VS_OUTPUT input) : SV_Target
{
    //float4 fragColor = float4(1,1,1,1.0); // Set alpha to 1.0 (fully opaque)
    //
    float4 fragColor = float4(color,1.0); // Set alpha to 1.0 (fully opaque)
    return fragColor;


}
