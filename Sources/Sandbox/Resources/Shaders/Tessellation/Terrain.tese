#version 460 core

layout(quads, fractional_odd_spacing, ccw) in;

out vec3 v_Normal;
out float v_Height;

uniform mat4 u_ViewProjection;
uniform float u_Time;
uniform float u_Height = 1.2;
uniform float u_Frequency = 0.6;

float ComputeHeight(vec2 p_position)
{
	return u_Height * sin(p_position.x * u_Frequency + u_Time) * cos(p_position.y * u_Frequency + u_Time * 0.7);
}

void main()
{
	const vec3 bottom = mix(gl_in[0].gl_Position.xyz, gl_in[1].gl_Position.xyz, gl_TessCoord.x);
	const vec3 top = mix(gl_in[3].gl_Position.xyz, gl_in[2].gl_Position.xyz, gl_TessCoord.x);

	vec3 position = mix(bottom, top, gl_TessCoord.y);

	// Normal from the height computed a small step further along x and z.
	// https://iquilezles.org/articles/terrainmarching/ -> getNormal
	const float epsilon = 0.05;

	const float height = ComputeHeight(position.xz);
	const float heightX = ComputeHeight(position.xz + vec2(epsilon, 0.0));
	const float heightZ = ComputeHeight(position.xz + vec2(0.0, epsilon));

	position.y = height;

	v_Normal = normalize(vec3(height - heightX, epsilon, height - heightZ));
	v_Height = u_Height > 0.0 ? height / u_Height : 0.0;

	gl_Position = u_ViewProjection * vec4(position, 1.0);
}
