#version 410 core

layout (location = 0) in vec3 a_Position;
layout (location = 1) in vec2 a_TexCoord;
layout (location = 2) in int a_ElementIndex;

uniform mat4 u_Projection;
uniform mat4 u_Transform;

out vec2 v_TexCoord;
flat out int v_ElementIndex;

void main() {
    v_TexCoord = a_TexCoord;
	v_ElementIndex = a_ElementIndex;
    gl_Position = u_Projection * u_Transform * vec4(a_Position, 1.0);
}