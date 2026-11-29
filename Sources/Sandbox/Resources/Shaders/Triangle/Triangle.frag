#version 460 core

in vec3 v_Color;

out vec4 FragColor;

uniform vec3 u_Tint = vec3(1.0);

void main()
{
	FragColor = vec4(v_Color * u_Tint, 1.0);
}
