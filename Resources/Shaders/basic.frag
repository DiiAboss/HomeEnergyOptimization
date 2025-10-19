#version 410 core

in vec2 vTexCoord;
flat in int vElementIndex;

uniform vec4 uColor;
uniform sampler2D uTexture;

out vec4 FragColor;
out int oElementIndex;

void main()
{
	FragColor = texture(uTexture, vTexCoord) * uColor;
	oElementIndex = vElementIndex;
}