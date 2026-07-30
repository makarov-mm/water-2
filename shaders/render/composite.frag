// Final composite. Adds the bloom on top of the HDR scene, applies an ACES
// filmic tonemap, a slight blue grade, and gamma correction.
in vec2 vUv;
out vec4 fragColor;

uniform sampler2D uHdr;
uniform sampler2D uBloom;
uniform float uBloomIntensity;

vec3 acesFilmic(vec3 x)
{
    const float a = 2.51;
    const float b = 0.03;
    const float c = 2.43;
    const float d = 0.59;
    const float e = 0.14;
    return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

void main()
{
    vec3 hdr = texture(uHdr, vUv).rgb;
    vec3 bloom = texture(uBloom, vUv).rgb;

    vec3 color = hdr + bloom * uBloomIntensity;

    // Gentle cool grade to sit the highlights in a blue register.
    color *= vec3(0.95, 1.0, 1.08);

    color = acesFilmic(color);
    color = pow(color, vec3(1.0 / 2.2));

    fragColor = vec4(color, 1.0);
}
