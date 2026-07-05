// ps1_color.fs
#version 330

// raylibから渡される入力
in vec2 fragTexCoord;
in vec4 fragColor;

// レンダーテクスチャのテクスチャ
uniform sampler2D texture0;

out vec4 finalColor;

void main()
{
    // レンダーテクスチャから本来の色を取得
    vec4 texelColor = texture2D(texture0, fragTexCoord) * fragColor;
    
    // PS1は各RGBチャンネルが5bit（32階調）
    // 0.0〜1.0 の値を 0〜31 に変換し、丸めてから元に戻す
    float steps = 32.0; 
    
    texelColor.r = floor(texelColor.r * (steps - 1.0) + 0.5) / (steps - 1.0);
    texelColor.g = floor(texelColor.g * (steps - 1.0) + 0.5) / (steps - 1.0);
    texelColor.b = floor(texelColor.b * (steps - 1.0) + 0.5) / (steps - 1.0);
    
    finalColor = texelColor;
}
