#version 460 core
out vec4 FragColor;

in vec2 Tex;
in vec3 Normal;
in vec3 FragPos;

layout(location = 3) uniform sampler2D TexSlot;
uniform vec3 ViewPos;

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

uniform Material material;
uniform Light light;

void main() {
  // IMPLEMENTAR NO VERTEX_SHADER
  // Distance
  float flashStrength = 0.05;
  float d = distance(light.position, FragPos) * flashStrength;
  vec3 distance = vec3(d);

  // Ambient
  vec3 ambient = light.ambient * material.ambient * 0.1;

  // Diffuse
  float diffStrength = 1.0;
  vec3 normal = normalize(Normal);
  vec3 lightDir = normalize(light.position - FragPos);
  vec3 diffuse = max(dot(normal, lightDir), 0.0) * light.diffuse * diffStrength * material.diffuse;

  // Specular
  float specStrength = 1.0;
  vec3 viewDir = normalize(ViewPos - FragPos);
  vec3 reflectDir = reflect(-lightDir, normal);
  vec3 specular = (pow(max(dot(viewDir, reflectDir), 0.0), material.shininess) * light.specular * specStrength) * material.specular;

  vec3 fColor = ((max((specular + diffuse) - distance, 0.0) + ambient) - 0.5) * 1.5 + 0.5;
  //FragColor = texture(TexSlot, Tex) * vec4(fColor, 1.0);
  FragColor = vec4(fColor, 1.0);
}
