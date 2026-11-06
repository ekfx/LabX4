#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aTex;

layout(location = 0) uniform mat4 Model;
layout(location = 1) uniform mat4 View;
layout(location = 2) uniform mat4 Projection;

out vec3 TexCoord;
out vec3 Normal;
out vec3 FragPos;

void main() {
  gl_Position = Projection * View * Model * vec4(aPos, 1.0);
  TexCoord = normalize(aTex);
  Normal = mat3(transpose(inverse(Model))) * aNormal;
  FragPos = vec3(Model * vec4(aPos, 1.0));
}
