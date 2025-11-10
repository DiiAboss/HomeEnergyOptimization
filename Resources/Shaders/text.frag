#version 410 core

in vec2 v_TexCoord;

uniform sampler2D u_Font;
uniform vec4 u_Color;     // Text color
uniform float u_PxRange;  // Pixel range (from MSDF generator)
uniform float u_FontScale;
uniform int u_ElementIndex;

out vec4 FragColor;
out int o_ElementIndex;

float median(float r, float g, float b) {
    return max(min(r, g), min(max(r, g), b));
}

void main() {
    vec3 msd = texture(u_Font, v_TexCoord).rgb;
    float sd = median(msd.r, msd.g, msd.b) - 0.5;

    // Scale the distance by pixel range
    float screenPxDistance = u_PxRange * sd * u_FontScale;
    float alpha = clamp(screenPxDistance + 0.5, 0.0, 1.0);

    FragColor = vec4(u_Color.rgb, u_Color.a * alpha);
	o_ElementIndex = u_ElementIndex;
}