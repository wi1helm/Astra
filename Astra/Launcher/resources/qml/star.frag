VARYING vec2 vUV;
VARYING vec4 vCustomData;

void MAIN()
{
    float cols = 5.0;
    float rows = 2.0;
    int index = int(round(vCustomData.x));
    float uOffset = mod(float(index), cols) / cols;
    float vOffset = floor(float(index) / cols) / rows;
    vec2 tiledUV = vUV * vec2(1.0/cols, 1.0/rows) + vec2(uOffset, vOffset);

    vec3 spectralColors[10] = vec3[](
        vec3(0.8, 0.3, 0.1),
        vec3(1.0, 0.2, 0.1),
        vec3(0.5, 0.6, 1.0),
        vec3(0.5, 0.1, 0.05),
        vec3(0.3, 0.05, 0.0),
        vec3(1.0, 1.0, 1.0),
        vec3(0.7, 0.8, 1.0),
        vec3(1.0, 1.0, 0.8),
        vec3(1.0, 0.9, 0.6),
        vec3(1.0, 0.6, 0.3)
    );

    int si = clamp(int(round(vCustomData.x)), 0, 9);
    vec3 tint = spectralColors[si];
    float brightness = vCustomData.y;
    float time = vCustomData.z;

    // Each star twinkles at its own rate using spectralIndex as a seed
    float seed = float(si) * 1.73;
    float twinkle = 1.0
        + 0.12 * sin(time * 3.1 + seed)
        + 0.08 * sin(time * 5.7 + seed * 2.1)
        + 0.05 * sin(time * 7.3 + seed * 3.7);

    float finalBrightness = brightness * twinkle;

    vec2 centered = vUV * 2.0 - 1.0;
    float r = length(centered);

    // Base star - tint only, no brightness multiplication washing it out
    vec4 texColor = texture(spriteSheet, tiledUV);
    FRAGCOLOR = texColor * vec4(tint, 1.0);

    // Glow carries the brightness instead
    float glow = exp(-r * r * 0.5) * finalBrightness;
    FRAGCOLOR.rgb += tint * glow * 3.0;
    // Animated spots on the star surface
}