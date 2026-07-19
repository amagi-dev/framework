cbuffer Uniform : register(b0, space3)
{
    float4 color;

};

float4 main() : SV_Target
{

    return float4(color.x,color.y,color.z,color.w);

    //return float4(color.x,1.0f,color.z,1.0f);
    //return float4(color.x,color.y,color.z,1.0f);
}
