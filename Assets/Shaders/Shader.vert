#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 mvp;
uniform mat4 model;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord0;

void main()
{
	vec4 position =  vec4(aPos, 1.0) * mvp;
	gl_Position = position/position.w;
	FragPos = gl_Position.xyz;
	Normal = mat3(transpose(inverse(model))) * aNormal;
	TexCoord0 = aTexCoord;
}