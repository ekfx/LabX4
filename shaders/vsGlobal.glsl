#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aTex;

layout(location = 0) uniform mat4 Model;
layout(location = 1) uniform mat4 View;
layout(location = 2) uniform mat4 Projection;

layout(std430, binding = 0) buffer Draw {
  mat4 pos[500];
};

out vec3 TexCoord;
out vec3 Normal;
out vec3 FragPos;

void main() {
  gl_Position = Projection * View * pos[gl_InstanceID] * vec4(aPos, 1.0f);
  TexCoord = normalize(aTex);
  Normal = mat3(transpose(inverse(Model))) * aNormal;
  FragPos = vec3(Model * vec4(aPos, 1.0));
}
