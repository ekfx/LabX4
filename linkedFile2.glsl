#version 460 core

#define NR_LIGHTS 4

//  to include a extern file
// Warning: this is a basic concatenating
// include file system. It's jsut a way to organize
// my files
struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shininess;
};

struct Light {
  vec3 position;
  vec3 direction;

  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;

  float cutOff;
  float cutIn;
};

struct PointLight {
  vec3 position;

  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;
};

struct DirectionalLight {
  vec3 direction;

  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float cutOff;
  float cutIn;
};

struct SpotLight {
  vec3 position;
  vec3 direction;

  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;

  float cutOff;
  float cutIn;
};

struct LightingMap {
  sampler2D diffuse;
  sampler2D specular;
  float shininess;
};

struct Maps {
  vec3 map_diffuse, map_specular;
  float shininess;
};

// Created just to send all data once
struct Directions {
  vec3 light_dir, view_dir, reflect_dir, normal, frag_pos, view_pos;
};
 ;
float attenuationCalc(Light light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

float flashlightCalc(Light light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
  // the minus x to cutOff is the greater cutOff,
  // as explained in learnopengl.com, fot is cossine,
  // so the greater degrees input, less the cossine value,
  // so the cossine minus something is a greater scope.
  // https://learnopengl.com/img/lighting/light_casters_cos.png

  // we have where the light is pointing to, and we have the
  // cossine value of the range of the dot product.
  // we get the dot product between the light pointing direction and the
  // light direction to fragment, then we get a cossine value and this
  // is the cossine value of the current fragment. made that we receive
  // from uniform or from the light struct, the max range, if the dot
  // product of our fragment is greater than the max range, this will not
  // be calculated.
  // Here we are creating a other cossin value as the minimum dot product,
  // So if the current cossine is greater than the maximum and less than
  // the minimum, it will be just 0.0 or 1.0(this means it will be inside the flashlight),
  // else it will do a soft curve between them.
  // Remember: cossine values start at 1.0 for 0° angles and go to 0.0 for
  // 180°. https://www.shader-learn.com/glsl/smoothstep
}

vec3 diffuseCalc(Light light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(Light light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

// SpotLight
float attenuationCalc(SpotLight light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

float flashlightCalc(SpotLight light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
}

vec3 diffuseCalc(SpotLight light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(SpotLight light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

// DirectionalLight

float flashlightCalc(DirectionalLight light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
}

vec3 diffuseCalc(DirectionalLight light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(DirectionalLight light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

// PointLight

float attenuationCalc(PointLight light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

vec3 diffuseCalc(PointLight light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(PointLight light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

//////////////////////////////////////////////////////////////////////////////////////////

vec3 directional_light(DirectionalLight light, Maps maps, Directions dir) {
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float attenuation;

  attenuation = 1.0;

  // Lighting Functions
  ambient = light.ambient * vec3(maps.map_diffuse);
  diffuse = diffuseCalc(light, dir.light_dir, dir.normal) * vec3(maps.map_diffuse) * attenuation;
  specular = specularCalc(light, dir.light_dir, dir.view_dir, dir.reflect_dir, maps.shininess) * vec3(maps.map_specular) * attenuation;

  return vec3(ambient + diffuse + specular);
}

vec3 point_light(PointLight light, Maps maps, Directions dir) {
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float attenuation;

  attenuation = attenuationCalc(light, distance(dir.frag_pos, light.position));

  // Lighting Functions
  ambient = light.ambient * vec3(maps.map_diffuse);
  diffuse = diffuseCalc(light, dir.light_dir, dir.normal) * vec3(maps.map_diffuse) * attenuation;
  specular = specularCalc(light, dir.light_dir, dir.view_dir, dir.reflect_dir, maps.shininess) * vec3(maps.map_specular) * attenuation;

  return vec3(ambient + diffuse + specular);
}

vec3 spot_light(SpotLight light, Maps maps, Directions dir) {
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float attenuation;
  float flashlight;

  attenuation = attenuationCalc(light, distance(dir.frag_pos, light.position));
  flashlight = flashlightCalc(light, dir.light_dir);

  // Lighting Functions
  ambient = light.ambient * vec3(maps.map_diffuse);
  diffuse = diffuseCalc(light, dir.light_dir, dir.normal) * vec3(maps.map_diffuse) * flashlight * attenuation;
  specular = specularCalc(light, dir.light_dir, dir.view_dir, dir.reflect_dir, maps.shininess) * vec3(maps.map_specular) * flashlight * attenuation;

  return vec3(ambient + diffuse + specular);
}

vec3 spot_light(Light light, Maps maps, Directions dir) {
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float attenuation;
  float flashlight;

  attenuation = attenuationCalc(light, distance(dir.frag_pos, light.position));
  flashlight = flashlightCalc(light, dir.light_dir);

  // Lighting Functions
  ambient = light.ambient * vec3(maps.map_diffuse);
  diffuse = diffuseCalc(light, dir.light_dir, dir.normal) * vec3(maps.map_diffuse) * flashlight * attenuation;
  specular = specularCalc(light, dir.light_dir, dir.view_dir, dir.reflect_dir, maps.shininess) * vec3(maps.map_specular) * flashlight * attenuation;

  return vec3(ambient + diffuse + specular);
}

Directions calculate_directions(vec4 light_position, vec3 frag_pos, vec3 view_pos, vec3 normal) {
  Directions dir;
  if (light_position.w != 0.0)
    dir.light_dir = normalize(vec3(light_position) - frag_pos);
  else
    dir.light_dir = normalize(vec3(-light_position));

  dir.reflect_dir = reflect(-dir.light_dir, normal);
  dir.view_dir = normalize(view_pos - frag_pos);
  dir.normal = normal;
  dir.view_pos = view_pos;
  return dir;
}
 ;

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
  vec3 outcolor = vec3(0.0);
  Maps maps;
  Directions dir;

  dir = calculate_directions(vec4(dlight.direction, 0.0), FragPos, ViewPos, normalize(Normal));
  maps.map_diffuse = vec3(texture(map.diffuse, vec2(TexCoord)));
  maps.map_specular = vec3(texture(map.specular, vec2(TexCoord)));
  maps.shininess = map.shininess;

  //outcolor += directional_light(dlight, maps, dir);
  /*
                  for (int i = 0; i < NR_LIGHTS; i++) {
                    dir = calculate_directions(plight[i].position, FragPos, ViewPos, normalize(Normal));
                    outcolor += point_light(plight[i], maps, dir);
                  }
          */
  dir = calculate_directions(vec4(slight.position, 1.0), FragPos, ViewPos, normalize(Normal));
  outcolor += spot_light(slight, maps, dir);
  FragColor = vec4(outcolor, 1.0);
}
