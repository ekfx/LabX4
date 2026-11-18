#version 460 core

// $""$ to include a extern file
// Warning: this is a basic concatenating
// include file system. It's jsut a way to organize
// my files
$ "shaders/shaderHeader.glsl" $ ;
$ "shaders/shaderFunctions.glsl" $ ;

in vec3 TexCoord;
in vec3 Normal;
in vec3 FragPos;
out vec4 FragColor;

uniform LightingMap Box;
uniform Light light;
uniform vec3 ViewPos;
uniform int isLight;

void main() {
  if (isLight == 0)
    FragColor = vec4(blinnPhong(light, Box, Normal, FragPos, ViewPos, TexCoord), 1.0);
  else
    FragColor = vec4(light.specular, 1.0);
}
