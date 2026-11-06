#version 460 core
struct Light {
  vec4 vec;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;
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

in vec3 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform vec3 ViewPos;
uniform LightingMap Box;
uniform Light light;
uniform float imageU;
uniform float imageV;

void main() {
  vec3 diffMap = vec3(texture(Box.diffuse, vec2(TexCoord.x * imageU, TexCoord.y * imageV)));
  vec3 specMap = vec3(texture(Box.specular, vec2(TexCoord.x * imageU, TexCoord.y * imageV)));

  vec3 lightDir;
  vec3 viewDir = normalize(ViewPos - FragPos);
  vec3 normal = normalize(Normal);
  float dist;
  float attenuation = 1.0;

  // is a direction or a position?
  if (light.vec.w == 0) {
    lightDir = normalize(vec3(-light.vec));
  }
  else {
    lightDir = normalize(vec3(light.vec) - FragPos);

    // Attenuation
    // it's not good for static light like the sun,
    // because the rays came to us almost without loss.
    // it's better to point lights like flashlights
    dist = distance(FragPos, vec3(light.vec));
    attenuation = (1.0) / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    //                  1.0
    // Fatt = ----------------------------
    //          Kc + Keu * d + Kq * d²
  }

  // Ambient
  vec3 ambient = light.ambient * 0.85 * diffMap;
  ambient *= attenuation;

  // Diffuse
  float diffStrength = 1.5;
  vec3 diffuse = max(dot(normal, lightDir), 0.0) * light.diffuse * diffStrength * diffMap;
  diffuse *= attenuation;

  // Specular
  float specStrength = 1.0;
  vec3 reflectDir = reflect(-lightDir, normal);
  vec3 specular = (pow(max(dot(viewDir, reflectDir), 0.0), Box.shininess) * light.specular * specStrength) * specMap;
  specular *= attenuation;

  vec3 fColor = (ambient + diffuse + specular);
  //fColor.r -= 1.0 - min(dist * 0.1, 1.0); // -> increases red color as near we get from fragment
  FragColor = vec4(fColor, 1.0);
}
