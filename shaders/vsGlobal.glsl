#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aTex;

layout(location = 0) uniform mat4 Model;
layout(location = 1) uniform mat4 View;
layout(location = 2) uniform mat4 Projection;

layout(std140, binding = 0) uniform Matrices {
  mat4 pos[400];
};

out vec3 FragPos;
out vec3 Normal;

void main() {
  gl_Position = Projection * View * pos[gl_InstanceID] * vec4(aPos, 1.0f);
  FragPos = vec3(pos[gl_InstanceID] * vec4(aPos, 1.0));
  Normal = mat3(pos[gl_InstanceID]) * aNormal;
}
