#version 330 core

// Ekrani kaplayan tek ucgen. Vertex buffer yok; kose konumlari gl_VertexID ile seciliyor.
const vec2 positions[3] = vec2[3](
    vec2(-1.0, -1.0),
    vec2( 3.0, -1.0),
    vec2(-1.0,  3.0)
);

out vec2 vNdc;

void main()
{
    vec2 pos = positions[gl_VertexID];
    vNdc = pos;

    // z = w -> perspektif bolmesinden sonra derinlik 1.0 (en uzak)
    gl_Position = vec4(pos, 1.0, 1.0);
}
