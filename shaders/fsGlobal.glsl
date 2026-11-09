#version 460 core

struct LightData {
  vec4 vector;
  vec4 light;
};

layout(std140, binding = 1) uniform Light {
  LightData light[100];
};

out vec4 FragColor;
in vec3 FragPos;
in vec3 Normal;

void main(void) {
  vec3 normal = normalize(Normal);
  vec3 ambient = vec3(0.0);
  vec3 lightDir;
  vec3 diffuse = vec3(0.0);
  vec3 finalColor = vec3(0.0);

  for (int i = 0; i < 10; i++) {
    ambient = 0.1 * vec3(light[i].light) * 0.1;

    lightDir = normalize(vec3(light[i].vector) - FragPos);
    diffuse = max(dot(lightDir, normal), 0.0) * vec3(light[i].light) * 0.1;

    finalColor += vec3(ambient + diffuse);
  }

  FragColor = vec4(finalColor, 1.0);
}
