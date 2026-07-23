

/*

    Monochromatic shader
    one color rederer
*/


cbuffer Uniform : register(b0, space3)
{
    float4 color;
};

float4 main() : SV_Target
{

    return float4(color.x,color.y,color.z,color.w);
}
