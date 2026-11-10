#pragma once

#include "Application.hpp"

#include "Texture.hpp"
#include "Image.hpp"
#include "Primitives.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"
#include "Camera.hpp"

typedef size_t ID;

class Game : public Application {
private:
  std::vector<GL::Shader*> Shaders;
  std::vector<GL::VertexArrayObject*> VAOs;
  std::vector<GL::VertexBufferObject*> VBOs;

  ID vao_cube = 0;
  ID vbo_cube = 0;
  ID global_shader = 0;
  GL::Constant<glm::mat4>* Model, *View, *Projection;
  
  Camera Cam;

public:
  void Allocate();
  void Loading();

  void Initialize() override;
  void Input(Keyboard& keyboard, Mouse& mouse, float frametime) override;
  void Processing(float frametime) override;
  void Rendering() override;
  void Release() override;
};
