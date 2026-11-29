#version 460 core

struct Particle
{
	vec4 Position;
	vec4 Velocity;
};

layout(std430, binding = 0) readonly buffer Objects
{
	Particle b_Particles[];
};

uniform mat4 u_ViewProjection;

uniform float u_PointSize = 5.0;

out vec3 v_Color;

void main()
{
	const Particle particle = b_Particles[gl_VertexID];

	v_Color = 0.5 + 0.5 * cos(float(gl_VertexID) * 0.37 + vec3(0.0, 2.0, 4.0));
	
	gl_Position = u_ViewProjection * vec4(particle.Position.xyz, 1.0);

	gl_PointSize = u_PointSize / gl_Position.w;
}
