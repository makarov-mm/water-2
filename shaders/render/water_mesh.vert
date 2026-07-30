// Displaces a grid mesh by the wave height field. The mesh spans the same
// extent as the table quad, and the water rests at a base level above the
// table plane so it has thickness to refract through.
layout(location = 0) in vec2 aUv;

uniform sampler2D uHeight;
uniform mat4  uViewProj;
uniform float uHeightScale;
uniform float uBaseHeight;

out vec2 vUv;
out vec3 vWorld;

void main()
{
    const float extent = 1.8;
    float h = texture(uHeight, aUv).r;
    vec3 world = vec3((aUv.x * 2.0 - 1.0) * extent,
                      uBaseHeight + h * uHeightScale,
                      (1.0 - aUv.y * 2.0) * extent);
    vUv = aUv;
    vWorld = world;
    gl_Position = uViewProj * vec4(world, 1.0);
}
