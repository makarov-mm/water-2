// Procedural checkerboard table in world space with a soft vignette.
in vec3 vWorld;
out vec4 fragColor;

void main()
{
    float checker = mod(floor(vWorld.x * 3.0) + floor(vWorld.z * 3.0), 2.0);
    vec3 dark  = vec3(0.016, 0.014, 0.012);
    vec3 light = vec3(0.060, 0.052, 0.044);
    vec3 col = mix(dark, light, checker);

    float vignette = smoothstep(2.6, 0.6, length(vWorld.xz));
    col *= mix(0.35, 1.0, vignette);

    fragColor = vec4(col, 1.0);
}
