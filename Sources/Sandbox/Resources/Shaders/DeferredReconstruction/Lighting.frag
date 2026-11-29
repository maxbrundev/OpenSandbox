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

layout(binding = 0) uniform sampler2D u_Normal;
layout(binding = 1) uniform sampler2D u_Albedo;
layout(binding = 2) uniform sampler2D u_Depth;

uniform mat4 u_InverseViewProjection;
uniform uint u_LightCount;
uniform int u_DisplayMode;
uniform float u_Ambient = 0.04;

const int DISPLAY_NORMAL = 1;
const int DISPLAY_ALBEDO = 2;
const int DISPLAY_DEPTH = 3;

const float DEPTH_DISPLAY_EXPONENT = 40.0;

// Rebuild the world position from the depth instead of storing it in the G-buffer.
// https://learnopengl.com/Advanced-Lighting/SSAO
vec3 ReconstructWorldPosition(float p_depth)
{
	// UV and depth are the NDC position, from [0, 1] to [-1, 1].
	const vec3 ndc = vec3(v_TexCoords, p_depth) * 2.0 - 1.0;

	// Undo the view projection, then the perspective divide.
	const vec4 world = u_InverseViewProjection * vec4(ndc, 1.0);

	return world.xyz / world.w;
}

void main()
{
	const vec3 normal = texture(u_Normal, v_TexCoords).xyz;
	const vec3 albedo = texture(u_Albedo, v_TexCoords).rgb;
	const float depth = texture(u_Depth, v_TexCoords).r;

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

	if (u_DisplayMode == DISPLAY_DEPTH)
	{
		// Depth is not linear, the power makes it readable -> https://learnopengl.com/Advanced-OpenGL/Depth-testing
		FragColor = vec4(vec3(pow(depth, DEPTH_DISPLAY_EXPONENT)), 1.0);

		return;
	}

	const vec3 position = ReconstructWorldPosition(depth);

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
