// Bright pass. Keeps only the part of the HDR image above the threshold with a
// soft knee, so the blue emission and the hottest speculars feed the bloom.
in vec2 vUv;
out vec4 fragColor;

uniform sampler2D uHdr;
uniform float uThreshold;
uniform float uKnee;

void main()
{
    vec3 c = texture(uHdr, vUv).rgb;
    float brightness = max(c.r, max(c.g, c.b));

    // Soft knee curve around the threshold.
    float soft = clamp(brightness - uThreshold + uKnee, 0.0, 2.0 * uKnee);
    soft = soft * soft / (4.0 * uKnee + 1e-5);
    float contribution = max(soft, brightness - uThreshold);
    contribution /= max(brightness, 1e-5);

    fragColor = vec4(c * contribution, 1.0);
}
