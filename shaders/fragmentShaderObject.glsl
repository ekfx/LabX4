#version 460 core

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
};

struct LightingMap {
  sampler2D diffuse;
  sampler2D specular;
  float shininess;
};

float attenuationCalc(Light light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

float flashlightCalc(Light light, vec3 lightDir, float greater) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutOff - (greater * 0.001), light.cutOff, flashlight);
  // the minus x to cutOff is the greater cutOff,
  // as explained in learnopengl.com, fot is cossine,
  // so the greater degrees input, less the cossine value,
  // so the cossine minus something is a greater scope.
  // https://learnopengl.com/img/lighting/light_casters_cos.png
}

vec3 diffuseCalc(Light light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(Light light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

vec3 blinnPhong(Light light, LightingMap map, vec3 Normal, vec3 FragPos, vec3 ViewPos, vec3 TexCoord) {
  vec4 map_diffuse = texture(map.diffuse, vec2(TexCoord));
  vec4 map_specular = texture(map.specular, vec2(TexCoord));

  vec3 normal = normalize(Normal);
  vec3 lightDir, viewDir, reflectDir;
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float dist;
  float attenuation;
  float flashlight = 1.0;

  lightDir = normalize(light.position - FragPos);
  reflectDir = reflect(-lightDir, normal);
  viewDir = normalize(ViewPos - FragPos);

  if (light.direction != vec3(0.0)) {
    attenuation = attenuationCalc(light, distance(FragPos, light.position));
    flashlight = flashlightCalc(light, lightDir, 5.0f);
  } else {
    attenuation = 1.0;
  }

  // Lighting Functions
  ambient = light.ambient * 0.1;
  diffuse = diffuseCalc(light, lightDir, normal) * vec3(map_diffuse) * flashlight * attenuation;
  specular = specularCalc(light, lightDir, viewDir, reflectDir, map.shininess) * vec3(map_specular) * flashlight * attenuation;

  return vec3(ambient + diffuse + specular);
}

in vec3 TexCoord;
in vec3 Normal;
in vec3 FragPos;
out vec4 FragColor;

uniform LightingMap Box;
uniform Light light;
uniform vec3 ViewPos;

void main() {
  FragColor = vec4(blinnPhong(light, Box, Normal, FragPos, ViewPos, TexCoord), 1.0);
}
