#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTex;
out vec3 vertColor;
out vec2 texCoord;
uniform mat4 projection;
uniform vec3 light;
void main() {
	gl_Position =  projection * vec4(aPos, 1.0);
	float costheta = clamp(dot(aNorm, light), 0, 1);
	vertColor = costheta * vec3(0.7, 0.7, 0.7) + vec3(0.1, 0.1, 0.1);
	texCoord = vec2(aTex);
}
