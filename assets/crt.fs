#version 330

// raylib標準の入力
in vec2 fragTexCoord;    // Godotの UV に相当
in vec4 fragColor;

// raylib標準のテクスチャ名（Uniform）
uniform sampler2D texture0; // Godotの tex に相当

// 外部から制御するUniform（raylib側から設定可能）
uniform int mask_type = 1;
uniform float curve = 0.0;
uniform float color_offset = 0.0;
uniform float mask_brightness = 1.0;
uniform float aspect = 0.75;

out vec4 finalColor;     // Godotの COLOR に相当

vec2 warp(vec2 uv, float _aspect, float _curve)
{
    uv -= 0.5;
    uv.x /= _aspect;

    float warping = dot(uv, uv) * _curve;
    warping -= _curve * 0.25;

    uv /= 1.0 - warping;
    uv.x *= _aspect;
    uv += 0.5;

    return uv;
}

vec3 linear_to_srgb(vec3 col)
{
    return mix(
        (pow(col, vec3(1.0 / 2.4)) * 1.055) - 0.055,
        col * 12.92,
        lessThan(col, vec3(0.0031318))
    );
}

vec3 srgb_to_linear(vec3 col)
{
    return mix(
        pow((col + 0.055) / 1.055, vec3(2.4)),
        col / 12.92,
        lessThan(col, vec3(0.04045))
    );
}

// 座標から色をサンプリング（リニアカラーで返す）
vec3 sample_texture(vec2 uv)
{
    // textureSize(texture0, 0) でレンダーテクスチャのサイズを動的に取得
    uv *= vec2(textureSize(texture0, 0));

    int y = int(uv.y + 0.5) - 1;
    float x = floor(uv.x);

    float ax = x - 1.0;
    float dx = x + 1.0;

    // GLSL 330 の texelFetch を使用してピクセル単位でサンプリング
    vec3 upper_a = texelFetch(texture0, ivec2(int(ax), y), 0).rgb;
    vec3 upper_b = texelFetch(texture0, ivec2(int(x), y), 0).rgb;
    vec3 upper_c = texelFetch(texture0, ivec2(int(dx), y), 0).rgb;

    y += 1;

    vec3 lower_a = texelFetch(texture0, ivec2(int(ax), y), 0).rgb;
    vec3 lower_b = texelFetch(texture0, ivec2(int(x), y), 0).rgb;
    vec3 lower_c = texelFetch(texture0, ivec2(int(dx), y), 0).rgb;

    // sRGBからリニアへ変換
    upper_a = srgb_to_linear(upper_a);
    upper_b = srgb_to_linear(upper_b);
    upper_c = srgb_to_linear(upper_c);

    lower_a = srgb_to_linear(lower_a);
    lower_b = srgb_to_linear(lower_b);
    lower_c = srgb_to_linear(lower_c);

    vec3 beam = vec3(uv.x - 0.5);
    beam.r -= color_offset;
    beam.b += color_offset;

    vec3 weight_a = smoothstep(1.0, 0.0, (beam - ax));
    vec3 weight_b = smoothstep(1.0, 0.0, abs(beam - x));
    vec3 weight_c = smoothstep(1.0, 0.0, (dx - beam));

    vec3 upper_col = (upper_a * weight_a + upper_b * weight_b + upper_c * weight_c);
    vec3 lower_col = (lower_a * weight_a + lower_b * weight_b + lower_c * weight_c);

    float sawtooth = (uv.y + 0.5) - float(y);
    sawtooth = smoothstep(0.0, 1.0, sawtooth);

    return mix(upper_col, lower_col, sawtooth);
}

// シャドーマスク/アパーチャグリルのパターン生成
vec4 generate_mask(vec2 fragcoord)
{
    // GLSL 330の仕様に合わせた配列初期化法
    vec3 pattern_dots[4] = vec3[](vec3(1,0,0), vec3(0,1,0), vec3(0,0,1), vec3(0,0,0));
    vec3 pattern_grille[2] = vec3[](vec3(0,1,0), vec3(1,0,1));
    vec3 pattern_wide[4] = vec3[](vec3(1,0,0), vec3(0,1,0), vec3(0,0,1), vec3(0,0,0));
    vec3 pattern_soft[4] = vec3[](
        vec3(1.0, 0.125, 0.0), vec3(0.125, 1.0, 0.125),
        vec3(0.0, 0.125, 1.0), vec3(0.125, 0.0, 0.125)
    );
    vec3 pattern_slot[16] = vec3[](
        vec3(1,0,1), vec3(0,1,0), vec3(1,0,1), vec3(0,1,0),
        vec3(0,0,1), vec3(0,1,0), vec3(1,0,0), vec3(0,0,0),
        vec3(1,0,1), vec3(0,1,0), vec3(1,0,1), vec3(0,1,0),
        vec3(1,0,0), vec3(0,0,0), vec3(0,0,1), vec3(0,1,0)
    );

    switch (mask_type)
    {
        case 1: // Dots
            ivec2 icoords = ivec2(fragcoord);
            return vec4(pattern_dots[(icoords.y * 2 + icoords.x) % 4], 0.25);

        case 2: // Grille
            return vec4(pattern_grille[int(fragcoord.x) % 2], 0.5);

        case 3: // Wide grille
            return vec4(pattern_wide[int(fragcoord.x) % 4], 0.25);

        case 4: // Grille wide soft
            return vec4(pattern_soft[int(fragcoord.x) % 4], 0.3125);

        case 5: // Slotmask
            ivec2 icoords_slot = ivec2(fragcoord) % 4;
            return vec4(pattern_slot[icoords_slot.y * 4 + icoords_slot.x], 0.375);

        default:
            return vec4(0.5);
    }
}

vec3 apply_mask(vec3 linear_color, vec2 fragcoord)
{
    vec4 mask = generate_mask(fragcoord);

    linear_color *= mix(mask.w, 1.0, mask_brightness);
    vec3 target_color = linear_color / mask.w;
    vec3 primary_col = clamp(target_color, 0.0, 1.0);

    vec3 secondary = target_color - primary_col;
    secondary /= 1.0 / mask.w - 1.0;

    primary_col *= mask.rgb;
    primary_col += secondary * (1.0 - mask.rgb);

    return primary_col;
}

void main()
{
    // Godotの UV を fragTexCoord に、FRAGCOORD.xy を gl_FragCoord.xy にマッピング
    vec2 warped_coords = warp(fragTexCoord, aspect, curve);

    // 画面外（黒縁）の処理
    if (warped_coords.x < 0.0 || warped_coords.x > 1.0 || warped_coords.y < 0.0 || warped_coords.y > 1.0) 
    {
        finalColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }

    vec3 col = sample_texture(warped_coords);
    col = apply_mask(col, gl_FragCoord.xy);
    col = linear_to_srgb(col);

    finalColor = vec4(col, 1.0) * fragColor;
}
