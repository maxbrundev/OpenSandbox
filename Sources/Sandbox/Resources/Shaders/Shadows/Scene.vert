#version 460 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;

out vec3 v_Normal;
out vec4 v_LightSpacePosition;

uniform mat4 u_ViewProjection;
uniform mat4 u_LightViewProjection;
uniform mat4 u_Model;

void main()
{
	const vec4 worldPosition = u_Model * vec4(a_Position, 1.0);

	v_Normal = mat3(u_Model) * a_Normal;
	v_LightSpacePosition = u_LightViewProjection * worldPosition;

	gl_Position = u_ViewProjection * worldPosition;
}
