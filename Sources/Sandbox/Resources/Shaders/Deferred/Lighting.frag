#version 460 core

in vec2 v_TexCoords;

out vec4 FragColor;

struct Light
{
	vec3 Position;
	float Radius;
	vec3 Color;
	float RotationSpeed;
};

layout(std430, binding = 0) readonly buffer Lights
{
	Light b_Lights[];
};

layout(binding = 0) uniform sampler2D u_Position;
layout(binding = 1) uniform sampler2D u_Normal;
layout(binding = 2) uniform sampler2D u_Albedo;

uniform uint u_LightCount;
uniform int u_DisplayMode;
uniform float u_Ambient = 0.04;

const int DISPLAY_POSITION = 1;
const int DISPLAY_NORMAL = 2;
const int DISPLAY_ALBEDO = 3;

void main()
{
	const vec3 position = texture(u_Position, v_TexCoords).xyz;
	const vec3 normal = texture(u_Normal, v_TexCoords).xyz;
	const vec3 albedo = texture(u_Albedo, v_TexCoords).rgb;

	if (u_DisplayMode == DISPLAY_POSITION)
	{
		FragColor = vec4(position, 1.0);

		return;
	}

	if (u_DisplayMode == DISPLAY_NORMAL)
	{
		FragColor = vec4(normal, 1.0);

		return;
	}

	if (u_DisplayMode == DISPLAY_ALBEDO)
	{
		FragColor = vec4(albedo, 1.0);

		return;
	}

	vec3 lighting = albedo * u_Ambient;

	for (uint i = 0; i < u_LightCount; ++i)
	{
		const Light light = b_Lights[i];

		const vec3 toLight = light.Position - position;
		const float distance = length(toLight);

		if (distance < light.Radius)
		{
			const float diffuse = max(dot(normal, toLight / distance), 0.0);
			const float attenuation = 1.0 - distance / light.Radius;

			lighting += albedo * light.Color * diffuse * attenuation * attenuation;
		}
	}

	FragColor = vec4(lighting, 1.0);
}
