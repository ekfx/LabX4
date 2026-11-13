#version 460 core

struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shininess;
};

struct Light {
  vec4 vec;

  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;
};

struct LightingMap {
  sampler2D diffuse;
  sampler2D specular;
  float shininess;
};

in vec3 TexCoord;
in vec3 Normal;
in vec3 FragPos;
out vec4 FragColor;

uniform LightingMap Box;
uniform Light light;
uniform vec3 ViewPos;

void main() {
  vec4 map_diffuse = texture(Box.diffuse, vec2(TexCoord));
  vec4 map_specular = texture(Box.specular, vec2(TexCoord));

  vec3 normal = normalize(Normal);
  vec3 lightDir, viewDir, reflectDir;
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float dist;
  float attenuation;

  dist = distance(FragPos, vec3(light.vec));
  //attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
  attenuation = 1.0 / (1.0 + 0.009 * dist + 0.0032 * (dist * dist)); // almost there!

  lightDir = normalize(vec3(light.vec) - FragPos);
  reflectDir = reflect(-lightDir, normal);
  viewDir = normalize(ViewPos - FragPos);

  // Lighting Functions

  ambient = light.ambient * 0.1;
  ambient *= attenuation;

  diffuse = vec3((max(dot(lightDir, normal), 0.0)));
  diffuse = diffuse * vec3(map_diffuse);
  diffuse *= attenuation;

  specular = vec3(pow(max(dot(reflectDir, viewDir), 0.0), Box.shininess));
  specular = specular * vec3(map_specular);
  specular *= attenuation * 2.0;

  FragColor = vec4(diffuse + ambient + specular, 1.0);
}
