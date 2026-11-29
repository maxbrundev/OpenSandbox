#version 460 core

in vec3 v_Normal;
in float v_Height;

out vec4 FragColor;

uniform bool u_IsWireframe;
uniform vec3 u_LightDirection = vec3(-0.5, -1.0, -0.3);
uniform vec3 u_LowColor = vec3(0.33, 0.53, 0.64);
uniform vec3 u_HighColor = vec3(1.0, 0.69, 0.41);

void main()
{
	if (u_IsWireframe)
	{
		FragColor = vec4(1.0);

		return;
	}

	const float diffuse = max(dot(normalize(v_Normal), -normalize(u_LightDirection)), 0.0);

	const vec3 color = mix(u_LowColor, u_HighColor, v_Height * 0.5 + 0.5);

	FragColor = vec4(color * (0.25 + 0.75 * diffuse), 1.0);
}
