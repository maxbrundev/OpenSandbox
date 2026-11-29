#version 460 core

// https://learnopengl.com/Guest-Articles/2021/Tessellation/Tessellation
layout(vertices = 4) out;

uniform vec3 u_CameraPosition;
uniform float u_TessellationLevel = 24.0;
uniform float u_LodDistance = 40.0;
uniform bool u_UseDistanceLod = true;

// Level computed per edge: two patches sharing an edge get the same level, no crack.
float ComputeLevel(vec3 p_first, vec3 p_second)
{
	if (!u_UseDistanceLod)
	{
		return u_TessellationLevel;
	}

	const float distance = length(u_CameraPosition - (p_first + p_second) * 0.5);

	return max(1.0, u_TessellationLevel * clamp(1.0 - distance / u_LodDistance, 0.0, 1.0));
}

void main()
{
	gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;

	if (gl_InvocationID == 0)
	{
		const vec3 p0 = gl_in[0].gl_Position.xyz;
		const vec3 p1 = gl_in[1].gl_Position.xyz;
		const vec3 p2 = gl_in[2].gl_Position.xyz;
		const vec3 p3 = gl_in[3].gl_Position.xyz;

		gl_TessLevelOuter[0] = ComputeLevel(p3, p0);
		gl_TessLevelOuter[1] = ComputeLevel(p0, p1);
		gl_TessLevelOuter[2] = ComputeLevel(p1, p2);
		gl_TessLevelOuter[3] = ComputeLevel(p2, p3);

		gl_TessLevelInner[0] = (gl_TessLevelOuter[1] + gl_TessLevelOuter[3]) * 0.5;
		gl_TessLevelInner[1] = (gl_TessLevelOuter[0] + gl_TessLevelOuter[2]) * 0.5;
	}
}
