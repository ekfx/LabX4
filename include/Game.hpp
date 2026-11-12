#pragma once

#include "Application.hpp"

#include "Texture.hpp"
#include "Image.hpp"
#include "Primitives.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"
#include "Camera.hpp"

/*
  * i_ index
  * s_ shader
  * b_ vertex buffer
  * a_ array buffer
  * e_ element array buffer
  * v_ vertices
  * t_ texture
*/

class Game : public Application {
private:
  // Global
  GL::Constant<glm::mat4> Model, View, Projection;
  GL::Shader s_global;

  // Cube
  GL::VertexBufferObject b_cube;
  GL::VertexArrayObject a_cube;
  GL::Texture t_cube_diffuse, t_cube_specular;

  // Sphere
  std::vector<unsigned int> i_sphere;
  std::vector<glm::vec3> v_sphere;
  GL::VertexBufferObject b_sphere;
  GL::VertexArrayObject a_sphere;
  GL::Buffer e_sphere;

  // Models
  std::vector<glm::mat4> Models;

  // Lighting
  GL::Light light;
  GL::Uniform<glm::vec3> ViewPos;
  GL::LightingMap Box;

  // Viewer
  Camera Cam;

public:
  void Loading();

  void Initialize() override;
  void Input(Keyboard& keyboard, Mouse& mouse, float frametime) override;
  void Processing(float frametime) override;
  void Rendering() override;
  void Release() override;
};
