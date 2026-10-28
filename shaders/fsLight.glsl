#version 460 core
out vec4 FragColor;

in vec2 TexCoord;

layout(location = 3) uniform sampler2D TexSlot;

void main() {
  //FragColor = texture(TexSlot, TexCoord) * 1.25;
  FragColor = vec4(1.25);
}
