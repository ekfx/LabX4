#version 460 core

#define NR_LIGHTS 4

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
uniform PointLight plight[NR_LIGHTS];
uniform DirectionalLight dlight;
uniform SpotLight slight;
uniform vec3 ViewPos;

void main() {
  vec3 output = vec3(0.0);
  Maps maps;
  Directions dir;

  dir = calculate_directions(dlight.direction, FragPos, ViewPos, normalize(Normal));
  maps.map_diffuse = texture(map.diffuse, vec2(TexCoord));
  maps.map_specular = texture(map.specular, vec2(TexCoord));

  output += directional_light(dlight, maps, dir);

  for (int i = 0; i < NR_LIGHTS; i++) {
    dir = calculate_directions(plight.position, FragPos, ViewPos, normalize(Normal));
    output += point_light(plight, maps, dir);
  }

  output += spot_light(slight.direction, FragPos, ViewPos, normalize(Normal));

  FragColor = vec4(output, 1.0);
}
