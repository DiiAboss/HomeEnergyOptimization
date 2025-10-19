#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in int aElementIndex;

uniform mat4 uTransform;
uniform mat4 uProjection;

out vec2 vTexCoord;
flat out int vElementIndex;

void main()
{
	gl_Position = uProjection * uTransform * vec4(aPos, 1.0f);
	vTexCoord = aTexCoord;
	vElementIndex = aElementIndex;
}