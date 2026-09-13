/* #########################################################################################

    Monochromatic shader
    one color rederer

######################################################################################### */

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

float4 main(PS_Input input) : SV_Target
{
    float4 outColor = color;
    outColor.a = 1.0f;
//    clip(outColor.a - 0.1f);

    return outColor;
}


