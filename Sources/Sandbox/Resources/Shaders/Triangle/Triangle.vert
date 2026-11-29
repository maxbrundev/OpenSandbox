#version 460 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Color;

out vec3 v_Color;

uniform float u_Time;
uniform float u_Speed = 1.0;
uniform float u_AspectRatio;

void main()
{
	const float angle = u_Time * u_Speed;
	const mat2 rotation = mat2(cos(angle), sin(angle), -sin(angle), cos(angle));

	v_Color = a_Color;

	const vec2 position = rotation * a_Position.xy;

	gl_Position = vec4(position.x / u_AspectRatio, position.y, a_Position.z, 1.0);
}
