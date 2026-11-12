#pragma once

#include "Application.hpp"

#include "Texture.hpp"
#include "Image.hpp"
#include "Primitives.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"
#include "Camera.hpp"

class Game : public Application {
private:
  GL::Shader s_global;
  GL::VertexBufferObject b_cube;
  GL::VertexArrayObject a_cube;
  GL::Texture t_cube_diffuse, t_cube_specular;
  GL::Constant<glm::mat4> Model, View, Projection, TextureSlot;
  GL::Uniform<int> Color;
  Camera Cam;

  std::vector<float> x,y,z;
  std::vector<long long> sx,sy,sz;
  unsigned int size;

public:
  void Loading();

  void Initialize() override;
  void Input(Keyboard& keyboard, Mouse& mouse, float frametime) override;
  void Processing(float frametime) override;
  void Rendering() override;
  void Release() override;
};
