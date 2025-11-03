

#version 330 core
in vec2 TexCoords;
out vec4 color;
out int oElementIndex;

uniform sampler2D text;
uniform vec3 textColor;
uniform int uElementIndex;

void main()
{    
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);
    color = vec4(textColor, 1.0) * sampled;
	
	oElementIndex = uElementIndex;
}

