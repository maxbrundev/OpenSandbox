#version 460 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;

out vec3 v_Normal;
out vec3 v_Color;

layout(std430, binding = 0) readonly buffer Objects
{
	vec4 b_Objects[];
};

uniform mat4 u_ViewProjection;

void main()
{
	// Object index stored in BaseInstance by the culling shader.
	const vec4 object = b_Objects[gl_BaseInstance];

	v_Normal = a_Normal;

	// Cosine palette -> https://iquilezles.org/articles/palettes/
	v_Color = 0.5 + 0.5 * cos(float(gl_BaseInstance) * 0.37 + vec3(0.0, 2.0, 4.0));

	gl_Position = u_ViewProjection * vec4(a_Position * object.w + object.xyz, 1.0);
}
