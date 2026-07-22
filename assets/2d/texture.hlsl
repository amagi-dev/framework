//cbuffer Uniform : register(b0,space3){ };

texture2D texture0 : register(t0,space3);

float4 main() : SV_Target
{
    float4 color = texture0.Sample(sampler0,float2(1.0,1.0f));
    return color;

}
