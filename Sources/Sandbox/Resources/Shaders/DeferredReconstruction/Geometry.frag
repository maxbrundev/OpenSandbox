#version 460 core

in vec3 v_Normal;

// https://learnopengl.com/Advanced-Lighting/Deferred-Shading -> The G-buffer
// No position target, the lighting pass rebuilds it from the depth.
layout(location = 0) out vec4 o_Normal;
layout(location = 1) out vec4 o_Albedo;

uniform vec3 u_Color;

void main()
{
	o_Normal = vec4(normalize(v_Normal), 0.0);
	o_Albedo = vec4(u_Color, 1.0);
}
