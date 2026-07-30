// Draws the table as a single quad on the y = 0 plane, larger than the water
// patch so bare table is visible around the puddle.
uniform mat4 uViewProj;

out vec3 vWorld;

void main()
{
    const vec2 corners[6] = vec2[6](
        vec2(-1.0, -1.0), vec2(1.0, -1.0), vec2(1.0, 1.0),
        vec2(-1.0, -1.0), vec2(1.0, 1.0), vec2(-1.0, 1.0));

    vec2 c = corners[gl_VertexID] * 1.8;
    vec3 world = vec3(c.x, 0.0, c.y);
    vWorld = world;
    gl_Position = uViewProj * vec4(world, 1.0);
}
