#version 460 core
out vec4 FragColor;

in vec2 Tex;
in vec3 Normal;
in vec3 FragPos;

layout(location = 3) uniform sampler2D TexSlot;
uniform vec3 LightColor;
uniform vec3 LightPos;
uniform vec3 ViewPos;
uniform float AmbientLight;

struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shininess;
};

uniform Material BlockM;

void main() {

  /*
                    IMPLEMENTAR NO VERTEX SHADER. EXERCICIO 4 LEARNOPENGL.COM
                */

  // Distance
  float flashStrength = 0.05;
  float d = distance(LightPos, FragPos) * flashStrength;
  vec3 distance = vec3(d) * LightColor;

  // Ambient
  vec3 ambient = AmbientLight * LightColor;

  // Diffuse
  float diffStrength = 1.5;
  vec3 normal = normalize(Normal);
  vec3 lightDir = normalize(LightPos - FragPos);
  vec3 diffuse = max(dot(normal, lightDir), 0.0) * LightColor * diffStrength;

  // Specular
  float specStrength = 1.5;
  vec3 viewDir = normalize(ViewPos - FragPos);
  vec3 reflectDir = reflect(-lightDir, normal);
  vec3 specular = pow(max(dot(viewDir, reflectDir), BlockM.shininess), 1.0) * LightColor * specStrength + BlockM.ambient + BlockM.shininess + BlockM.diffuse + BlockM.specular;

  vec3 fColor = max((specular + diffuse) - distance, 0.0) + ambient;
  FragColor = texture(TexSlot, Tex) * vec4(fColor, 1.0);
}
