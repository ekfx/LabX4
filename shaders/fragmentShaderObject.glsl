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
uniform int isLight;

void main() {
  vec3 outcolor = vec3(0.0);

  if (isLight == 0) {
    Maps maps;
    Directions dir;

    dir = calculate_directions(vec4(dlight.direction, 0.0), FragPos, ViewPos, normalize(Normal));
    maps.map_diffuse = vec3(texture(map.diffuse, vec2(TexCoord)));
    maps.map_specular = vec3(texture(map.specular, vec2(TexCoord)));
    maps.shininess = map.shininess;

    //outcolor += directional_light(dlight, maps, dir);

    for (int i = 0; i < NR_LIGHTS; i++) {
      dir = calculate_directions(vec4(plight[i].position, 1.0), FragPos, ViewPos, normalize(Normal));
      outcolor += point_light(plight[i], maps, dir);
    }

    //dir = calculate_directions(vec4(slight.position, 1.0), FragPos, ViewPos, normalize(Normal));
    //Soutcolor += spot_light(slight, maps, dir);
  } else {
    outcolor = vec3(1.0);
  }

  FragColor = vec4(outcolor, 1.0);
}
