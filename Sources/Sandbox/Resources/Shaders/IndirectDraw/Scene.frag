#version 460 core

in vec3 v_Normal;
in vec3 v_Color;

out vec4 FragColor;

uniform vec3 u_LightDirection = vec3(-0.4, -1.0, -0.6);

void main()
{
	const float diffuse = max(dot(normalize(v_Normal), -normalize(u_LightDirection)), 0.0);

	FragColor = vec4(v_Color * (0.3 + 0.7 * diffuse), 1.0);
}
