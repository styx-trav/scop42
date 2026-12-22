#version 330 core
in vec3 vertColor;
in vec2 texCoord;
out vec4 fragColor;
uniform sampler2D ourTex;
uniform int istex;
void main() {
	if (istex == 1) { fragColor = vec4(vertColor, 1.0) * texture(ourTex, texCoord); }
	else if (istex == 0) { fragColor = vec4(texCoord.x * vertColor, 1.0); }
	else { fragColor = vec4(vertColor.x*0.91, vertColor.x*0.34, vertColor.x*0.06, 1.0); }
}
