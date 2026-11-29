#version 460 core

in vec2 v_TexCoords;

out vec4 FragColor;

layout(binding = 0) uniform sampler2D u_Texture;

void main()
{
	FragColor = texture(u_Texture, v_TexCoords);
}
