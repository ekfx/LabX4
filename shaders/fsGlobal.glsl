#version 460 core
struct Light {
  vec3 position;
  vec3 direction;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;
  float cutoff;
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

void main() {
  vec3 diffMap = vec3(texture(Box.diffuse, TexCoord));
  vec3 specMap = vec3(texture(Box.specular, TexCoord));

  vec3 lightDir;
  vec3 viewDir = normalize(ViewPos - FragPos);
  vec3 normal = normalize(Normal);
  float dist;
  float attenuation = 1.0;

  if (light.position == 0) {
    lightDir = normalize(vec3(-light.direction));
  }
  else {
    lightDir = normalize(vec3(light.position) - FragPos);

    // Attenuation
    // it's not good for static light like the sun,
    // because the rays came to us almost without loss.
    // it's better to point lights like flashlights
    dist = distance(FragPos, vec3(light.position));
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

  vec3 fColor;
  float theta = dot(lightDir, normalize(-light.direction));
  if (theta < light.cutoff) {
    fColor = ambient;
  } else {
    fColor = (ambient + diffuse + specular);
  }
  //fColor.r -= 1.0 - min(dist * 0.1, 1.0); // -> increases red color as near we get from fragment
  FragColor = vec4(fColor, 1.0);
}
