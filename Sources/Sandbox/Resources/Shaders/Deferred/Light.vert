#version 460 core

layout(location = 0) in vec3 a_Position;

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

uniform mat4 u_ViewProjection;
uniform float u_Size = 0.25;

out vec3 v_Color;

void main()
{
	const Light light = b_Lights[gl_InstanceID];

	v_Color = light.Color;

	gl_Position = u_ViewProjection * vec4(a_Position * u_Size + light.Position, 1.0);
}
