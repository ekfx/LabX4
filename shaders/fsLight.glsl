#version 460 core
out vec4 FragColor;

uniform int Color;

void main() {
  if (Color == 1)
    FragColor = vec4(0.0, 1.0, 0.0, 1.0);
  if (Color == 2)
    FragColor = vec4(1.0, 0.0, 0.0, 1.0);
  if (Color == 3)
    FragColor = vec4(0.0, 0.0, 1.0, 1.0);
  else
    FragColor = vec4(0.5);
}
