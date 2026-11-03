#version 460 core
struct Light {
  vec3 position;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shininess;
};

struct LightingMap {
  sampler2D diffuse;
  sampler2D specular;
  float shininess;
};

vec3 contrast(vec3 a, float strength) {
  return (a - 0.5) * strength + 0.5;
}

vec4 contrast(vec4 a, float strength) {
  return (a - 0.5) * strength + 0.5;
}

out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform vec3 ViewPos;
uniform LightingMap Box;
uniform Light light;
uniform float flashStrength;
uniform float time;
uniform sampler2D TexSlot;

void main() {
  vec3 emissionMap = vec3(texture(TexSlot, vec2(TexCoord.x, TexCoord.y + time)));
  vec3 diffMap = vec3(texture(Box.diffuse, TexCoord));
  vec3 specMap = vec3(texture(Box.specular, TexCoord));

  // IMPLEMENTAR NO VERTEX_SHADER
  // Distance
  float d = distance(light.position, FragPos) * flashStrength;
  vec3 distance = vec3(d);

  // Ambient
  vec3 ambient = light.ambient * 0.1;

  // Diffuse
  float diffStrength = 1.5;
  vec3 normal = normalize(Normal);
  vec3 lightDir = normalize(light.position - FragPos);
  vec3 diffuse = max(dot(normal, lightDir), 0.0) * light.diffuse * diffStrength * diffMap;

  // Specular
  float specStrength = 1.0;
  vec3 viewDir = normalize(ViewPos - FragPos);
  vec3 reflectDir = reflect(-lightDir, normal);
  vec3 specular = (pow(max(dot(viewDir, reflectDir), 0.0), Box.shininess) * light.specular * specStrength) * specMap;

  vec3 fColor = max((specular + diffuse + emissionMap) - distance, 0.0) + ambient;
  FragColor = vec4(fColor, 1.0);
}
