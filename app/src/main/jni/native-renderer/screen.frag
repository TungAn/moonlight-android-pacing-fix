#version 450

layout(binding = 0) uniform sampler2D uTexture;
layout(binding = 1) uniform sampler3D uHdrColorLut;

layout(push_constant) uniform PushConstants {
    int enableFsr;
    int sharpeningMode;
    int colorPostProcessing;
    int isHdr;
    float inputWidth;
    float inputHeight;
    float outputWidth;
    float outputHeight;
    float sharpeningStrength;
    float saturation;
    float vibrance;
} pc;

// These values are fixed for a pipeline variant. Vulkan specialization lets
// the driver remove inactive post-processing paths instead of carrying every
// branch in the hot fragment shader.
layout(constant_id = 0) const int kEnableFsr = 0;
layout(constant_id = 1) const int kSharpeningMode = 0;
layout(constant_id = 2) const int kColorPostProcessing = 0;
layout(constant_id = 3) const int kIsHdr = 0;
layout(constant_id = 4) const int kHdrOutputMode = 0;

layout(location = 0) in vec2 vTexCoord;
layout(location = 0) out vec4 fragColor;

const float HDR_COLOR_LUT_SIZE = 33.0;

float luma709(vec3 rgb) {
    return dot(rgb, vec3(0.2126, 0.7152, 0.0722));
}

float luma2020(vec3 rgb) {
    return dot(rgb, vec3(0.2627, 0.6780, 0.0593));
}

float contentLuma(vec3 rgb) {
    return kIsHdr != 0 ? luma2020(rgb) : luma709(rgb);
}

vec3 sampleInput(vec2 pixel) {
    vec2 texel = vec2(1.0 / pc.inputWidth, 1.0 / pc.inputHeight);
    return texture(uTexture, (pixel + vec2(0.5)) * texel).rgb;
}

vec3 fsrEasuLite(vec2 uv) {
    vec2 inputSize = vec2(pc.inputWidth, pc.inputHeight);
    vec2 pos = uv * inputSize - vec2(0.5);
    vec2 base = floor(pos);
    vec2 f = fract(pos);

    vec3 c00 = sampleInput(base + vec2(0.0, 0.0));
    vec3 c10 = sampleInput(base + vec2(1.0, 0.0));
    vec3 c01 = sampleInput(base + vec2(0.0, 1.0));
    vec3 c11 = sampleInput(base + vec2(1.0, 1.0));
    vec3 bilinear = mix(mix(c00, c10, f.x), mix(c01, c11, f.x), f.y);

    vec3 n = sampleInput(base + vec2(0.0, -1.0));
    vec3 s = sampleInput(base + vec2(0.0, 2.0));
    vec3 w = sampleInput(base + vec2(-1.0, 0.0));
    vec3 e = sampleInput(base + vec2(2.0, 0.0));

    float edgeX = abs(contentLuma(e) - contentLuma(w));
    float edgeY = abs(contentLuma(s) - contentLuma(n));
    float edge = clamp(max(edgeX, edgeY) * 4.0, 0.0, 1.0);

    vec3 minRgb = min(min(c00, c10), min(c01, c11));
    vec3 maxRgb = max(max(c00, c10), max(c01, c11));
    vec3 detail = bilinear * 1.5 - (n + s + w + e) * 0.125;
    return clamp(mix(bilinear, detail, edge * 0.35), minRgb, maxRgb);
}

vec3 applySdrColorAdjustments(vec3 rgb) {
    float saturation = clamp(pc.saturation, 0.0, 2.0);
    float vibrance = clamp(pc.vibrance, -1.0, 1.0);
    float luma = luma709(rgb);

    rgb = mix(vec3(luma), rgb, saturation);

    float maxC = max(rgb.r, max(rgb.g, rgb.b));
    float minC = min(rgb.r, min(rgb.g, rgb.b));
    float chroma = clamp(maxC - minC, 0.0, 1.0);
    float vibranceAmount = 1.0 + vibrance * (1.0 - chroma);

    return max(mix(vec3(luma), rgb, vibranceAmount), vec3(0.0));
}

vec3 applyHdrColorLut(vec3 pqRgb) {
    vec3 coord = clamp(pqRgb, 0.0, 1.0) *
            ((HDR_COLOR_LUT_SIZE - 1.0) / HDR_COLOR_LUT_SIZE) +
            0.5 / HDR_COLOR_LUT_SIZE;
    return texture(uHdrColorLut, coord).rgb;
}

// Decode SMPTE ST 2084 into absolute luminance. The HDR decoder texture and
// HDR color-adjustment LUT both contain BT.2020 RGB encoded with PQ.
vec3 pqToNits(vec3 pq) {
    const float m1 = 2610.0 / 16384.0;
    const float m2 = 2523.0 / 32.0;
    const float c1 = 3424.0 / 4096.0;
    const float c2 = 2413.0 / 128.0;
    const float c3 = 2392.0 / 128.0;

    vec3 p = pow(clamp(pq, 0.0, 1.0), vec3(1.0 / m2));
    vec3 linear = pow(max(p - c1, vec3(0.0)) / max(c2 - c3 * p,
            vec3(0.000001)), vec3(1.0 / m1));
    return linear * 10000.0;
}

vec3 bt2020PqToScRgbLinear(vec3 pqRgb) {
    vec3 bt2020Nits = pqToNits(pqRgb);

    // Linear BT.2020 to linear BT.709/sRGB, both D65. Do not clamp here:
    // negative values and values above 1 preserve colors outside the sRGB
    // gamut in the extended scRGB container.
    vec3 scRgbNits = vec3(
            1.660491 * bt2020Nits.r - 0.587641 * bt2020Nits.g -
                    0.072850 * bt2020Nits.b,
           -0.124550 * bt2020Nits.r + 1.132900 * bt2020Nits.g -
                    0.008349 * bt2020Nits.b,
           -0.018151 * bt2020Nits.r - 0.100579 * bt2020Nits.g +
                    1.118730 * bt2020Nits.b);

    // Android's linear scRGB dataspace defines 1.0 as reference white at
    // 80 nits. FP16 values above 1.0 carry HDR luminance to SurfaceFlinger.
    return scRgbNits / 80.0;
}

float samplePostProcessLuma(vec2 uv) {
    return contentLuma(texture(uTexture, uv).rgb);
}

vec3 sharpenLuma5Tap(vec2 uv, vec3 center, float amountScale,
        float adaptiveBlend, float overshootScale) {
    float strength = clamp(pc.sharpeningStrength, 0.0, 1.0);
    if (strength <= 0.001) {
        return center;
    }

    vec2 texel = vec2(1.0 / pc.inputWidth, 1.0 / pc.inputHeight);

    float lumaB = samplePostProcessLuma(uv + vec2(0.0, -texel.y));
    float lumaD = samplePostProcessLuma(uv + vec2(-texel.x, 0.0));
    float lumaF = samplePostProcessLuma(uv + vec2(texel.x, 0.0));
    float lumaH = samplePostProcessLuma(uv + vec2(0.0, texel.y));
    float lumaE = contentLuma(center);

    float minLuma = min(lumaE, min(min(lumaB, lumaD), min(lumaF, lumaH)));
    float maxLuma = max(lumaE, max(max(lumaB, lumaD), max(lumaF, lumaH)));
    float range = max(maxLuma - minLuma, 0.0);
    float contrast = clamp(range / max(maxLuma, 0.001), 0.0, 1.0);
    float adaptive = 1.0 - 0.35 * contrast;
    float amount = strength * amountScale * mix(1.0, adaptive, adaptiveBlend);

    // PQ highlights need less sharpening to avoid ringing and pixelated text.
    float highlightProtection = 1.0;
    if (kIsHdr != 0) {
        float t = clamp((lumaE - 0.72) / 0.23, 0.0, 1.0);
        t = t * t * (3.0 - 2.0 * t);
        highlightProtection = mix(1.0, 0.55, t);
    }
    amount *= highlightProtection;

    float neighborAverage = (lumaB + lumaD + lumaF + lumaH) * 0.25;
    float detail = lumaE - neighborAverage;
    float sharpenedLuma = lumaE + detail * amount;
    float overshoot = range * overshootScale * highlightProtection;
    float clampedLuma = clamp(sharpenedLuma, minLuma - overshoot,
            maxLuma + overshoot);

    return max(center + (clampedLuma - lumaE), vec3(0.0));
}

void main() {
    vec3 color = texture(uTexture, vTexCoord).rgb;
    bool validSize = pc.inputWidth > 1.0 && pc.inputHeight > 1.0 &&
            pc.outputWidth > 1.0 && pc.outputHeight > 1.0;
    bool upscaling = validSize &&
            (pc.outputWidth > pc.inputWidth * 1.01 ||
             pc.outputHeight > pc.inputHeight * 1.01);

    if (kEnableFsr != 0 && upscaling) {
        color = fsrEasuLite(vTexCoord);
    }

    if (validSize) {
        if (kSharpeningMode == 1) {
            color = sharpenLuma5Tap(vTexCoord, color, 1.35, 1.0, 0.35);
        } else if (kSharpeningMode == 2) {
            color = sharpenLuma5Tap(vTexCoord, color, 1.85, 0.35, 0.55);
        }
    }

    if (kColorPostProcessing != 0) {
        color = kIsHdr != 0 ? applyHdrColorLut(color) :
                applySdrColorAdjustments(color);
    }

    if (kIsHdr != 0 && kHdrOutputMode == 1) {
        color = bt2020PqToScRgbLinear(color);
    }

    fragColor = vec4(color, 1.0);
}
