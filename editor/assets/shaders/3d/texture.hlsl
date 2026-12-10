


Texture2D texture0 : register(t0,space2);
SamplerState sampler0 : register(s0,space2);

struct PS_Input
{
    float4 pos : SV_Position;
    float2 uv  : TEXCOORD0;
};

float4 main(PS_Input input) : SV_Target
{
    float4 color = texture0.Sample(sampler0,input.uv);
    clip(color.a - 0.1f);

   /* 
    color.a = 1.0; // Set alpha to 1.0 (fully opaque)
    color.rg = input.uv;
    color.b = 0.0; // Set blue channel to 0.0
    */
   // color.rgb = saturate(color.rgb);

    return color;
}
