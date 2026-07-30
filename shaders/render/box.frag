// Simple matte shading for the obstacle boxes: Lambert plus a small ambient
// term. The values stay modest so the boxes sit in the HDR scene without
// blooming.
in vec3 vNormal;
in vec3 vWorld;
out vec4 fragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(vec3(0.35, 0.8, 0.45));

    vec3 albedo = vec3(0.30, 0.28, 0.25);
    float diffuse = max(dot(N, L), 0.0);
    vec3 col = albedo * (0.18 + 0.85 * diffuse);

    fragColor = vec4(col, 1.0);
}
