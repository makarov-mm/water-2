// Separable Gaussian blur. Run once horizontally and once vertically per
// iteration. uDirection is (texelSize, 0) or (0, texelSize).
in vec2 vUv;
out vec4 fragColor;

uniform sampler2D uImage;
uniform vec2 uDirection;

void main()
{
    // Nine tap Gaussian weights.
    float w0 = 0.227027;
    float w1 = 0.194595;
    float w2 = 0.121622;
    float w3 = 0.054054;
    float w4 = 0.016216;

    vec3 result = texture(uImage, vUv).rgb * w0;
    result += texture(uImage, vUv + uDirection * 1.0).rgb * w1;
    result += texture(uImage, vUv - uDirection * 1.0).rgb * w1;
    result += texture(uImage, vUv + uDirection * 2.0).rgb * w2;
    result += texture(uImage, vUv - uDirection * 2.0).rgb * w2;
    result += texture(uImage, vUv + uDirection * 3.0).rgb * w3;
    result += texture(uImage, vUv - uDirection * 3.0).rgb * w3;
    result += texture(uImage, vUv + uDirection * 4.0).rgb * w4;
    result += texture(uImage, vUv - uDirection * 4.0).rgb * w4;

    fragColor = vec4(result, 1.0);
}
