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

uniform LightingMap map;
uniform Light light;
uniform vec3 ViewPos;
uniform int isLight;
uniform Light mlights[10];

void main() {
  vec3 final_color = vec3(0.0);

  if (isLight == 0) {
    final_color += lightning(light, map, Normal, FragPos, ViewPos, TexCoord);

    for (int i = 0; i < 10; i++) {
      final_color += lightning(mlights[i], map, Normal, FragPos, ViewPos, TexCoord) / 10;
    }
  }
  else {
    final_color = light.specular;
  }

  FragColor = vec4(final_color, 1.0);
}
