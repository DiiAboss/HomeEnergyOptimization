#version 330 core
layout (location = 0) in vec4 vertex; // <vec2 pos, vec2 tex>
out vec2 TexCoords;

uniform mat4 uTransform;
uniform mat4 uProjection;
uniform float uZIndex;

void main()
{
    gl_Position = uProjection * vec4(vertex.xy, uZIndex, 1.0);
    TexCoords = vertex.zw;
}