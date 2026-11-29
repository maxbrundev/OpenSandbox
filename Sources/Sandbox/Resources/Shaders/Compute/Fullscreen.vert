#version 460 core

out vec2 v_TexCoords;

void main()
{
	// Fullscreen triangle built from gl_VertexID: (-1,-1), (3,-1), (-1,3), no vertex buffer needed.
	// https://www.saschawillems.de/blog/2016/08/13/vulkan-tutorial-on-rendering-a-fullscreen-quad-without-buffers/
	v_TexCoords = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2);

	gl_Position = vec4(v_TexCoords * 2.0 - 1.0, 0.0, 1.0);
}
