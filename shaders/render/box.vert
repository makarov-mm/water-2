// Emits one axis aligned box from gl_VertexID, stretched between the uMin and
// uMax world corners. 36 vertices, no buffers, one draw call per box.
uniform mat4 uViewProj;
uniform vec3 uMin;
uniform vec3 uMax;

out vec3 vNormal;
out vec3 vWorld;

void main()
{
    // Six faces, each two triangles. Corners are unit cube coordinates and
    // every face carries its outward normal.
    const vec3 corners[36] = vec3[36](
        // -z face
        vec3(0,0,0), vec3(0,1,0), vec3(1,1,0),  vec3(0,0,0), vec3(1,1,0), vec3(1,0,0),
        // +z face
        vec3(0,0,1), vec3(1,0,1), vec3(1,1,1),  vec3(0,0,1), vec3(1,1,1), vec3(0,1,1),
        // -x face
        vec3(0,0,0), vec3(0,0,1), vec3(0,1,1),  vec3(0,0,0), vec3(0,1,1), vec3(0,1,0),
        // +x face
        vec3(1,0,0), vec3(1,1,0), vec3(1,1,1),  vec3(1,0,0), vec3(1,1,1), vec3(1,0,1),
        // -y face
        vec3(0,0,0), vec3(1,0,0), vec3(1,0,1),  vec3(0,0,0), vec3(1,0,1), vec3(0,0,1),
        // +y face
        vec3(0,1,0), vec3(0,1,1), vec3(1,1,1),  vec3(0,1,0), vec3(1,1,1), vec3(1,1,0));

    const vec3 normals[6] = vec3[6](
        vec3(0,0,-1), vec3(0,0,1), vec3(-1,0,0), vec3(1,0,0), vec3(0,-1,0), vec3(0,1,0));

    vec3 c = corners[gl_VertexID];
    vec3 world = mix(uMin, uMax, c);

    vNormal = normals[gl_VertexID / 6];
    vWorld = world;
    gl_Position = uViewProj * vec4(world, 1.0);
}
