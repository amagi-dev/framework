


// 3x3行列の逆行列を計算する関数
float3x3 GetInverseMatrix3x3(float4x4 mat)
{
    float3x3 m = (float3x3)mat; // 4x4行列から3x3行列を抽出

    // 各成分の余因子を計算して行列式を求める
    float det = m[0][0] * (m[1][1] * m[2][2] - m[2][1] * m[1][2])
              - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
              + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);

    // 逆行列が存在しない（行列式が0）場合のゼロ除算対策
    if (abs(det) < 1e-6f)
    {
        return float3x3(
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        );
    }

    float invDet = 1.0f / det;

    float3x3 inv;
    inv[0][0] =  (m[1][1] * m[2][2] - m[2][1] * m[1][2]) * invDet;
    inv[0][1] = -(m[0][1] * m[2][2] - m[0][2] * m[2][1]) * invDet;
    inv[0][2] =  (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * invDet;

    inv[1][0] = -(m[1][0] * m[2][2] - m[1][2] * m[2][0]) * invDet;
    inv[1][1] =  (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * invDet;
    inv[1][2] = -(m[0][0] * m[1][2] - m[0][2] * m[1][0]) * invDet;

    inv[2][0] =  (m[1][0] * m[2][1] - m[1][1] * m[2][0]) * invDet;
    inv[2][1] = -(m[0][0] * m[2][1] - m[0][1] * m[2][0]) * invDet;
    inv[2][2] =  (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * invDet;

    return inv;
}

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


/*
 * .cpp : glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
 *
 * */

[shader("vertex")]
VS_OUTPUT Vertex_Main(VS_INPUT input)
{
    float4 localPos = float4(input.pos,1.0);
    float4 pos = mul(mul(cameraMatrix,modelMatrix),localPos);


    // 法線のワールド座標変換（非均等スケール対応）
    float3x3 normalMatrix = transpose(GetInverseMatrix3x3(modelMatrix));

    float3 worldNormal = normalize(mul(input.normal, normalMatrix));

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




