#version 460 core

in vec3 v_Position;
in vec3 v_Normal;

// https://learnopengl.com/Advanced-Lighting/Deferred-Shading -> The G-buffer
layout(location = 0) out vec4 o_Position;
layout(location = 1) out vec4 o_Normal;
layout(location = 2) out vec4 o_Albedo;

uniform vec3 u_Color;

void main()
{
	o_Position = vec4(v_Position, 1.0);
	o_Normal = vec4(normalize(v_Normal), 0.0);
	o_Albedo = vec4(u_Color, 1.0);
}
