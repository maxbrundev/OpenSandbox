#version 460 core

in vec3 v_Normal;
in vec4 v_LightSpacePosition;

out vec4 FragColor;

layout(binding = 0) uniform sampler2D u_ShadowMap;

uniform vec3 u_Color;
uniform vec3 u_LightDirection;

// 3x3 PCF -> https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping
float ComputeShadow()
{
	const vec3 projected = v_LightSpacePosition.xyz / v_LightSpacePosition.w * 0.5 + 0.5;

	if (projected.z > 1.0)
	{
		return 0.0;
	}

	const vec2 texelSize = 1.0 / vec2(textureSize(u_ShadowMap, 0));

	float shadow = 0.0;

	for (int x = -1; x <= 1; ++x)
	{
		for (int y = -1; y <= 1; ++y)
		{
			const float closestDepth = texture(u_ShadowMap, projected.xy + vec2(x, y) * texelSize).r;

			shadow += projected.z > closestDepth ? 1.0 : 0.0;
		}
	}

	return shadow / 9.0;
}

void main()
{
	const vec3 normal = normalize(v_Normal);

	const float diffuse = max(dot(normal, -u_LightDirection), 0.0);
	const float shadow = ComputeShadow();

	const vec3 lighting = vec3(0.25) + vec3(0.85) * diffuse * (1.0 - shadow);

	FragColor = vec4(u_Color * lighting, 1.0);
}
