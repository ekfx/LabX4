#pragma once

#include "Application.hpp"

#include "Display.hpp"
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
  GL::Shader s_light;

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
  std::vector<glm::vec3> Spots;
  std::vector<glm::mat4> Models;
  std::vector<glm::mat4> uc_models, us_models;
  glm::mat4 uc_buf, us_buf;

  // Lighting
  GL::Uniform<glm::vec3> ViewPos;
  GL::Uniform<glm::vec3> LightColor;
  GL::LightingMap map;
  GL::PointLight plight[4];
  GL::DirectionalLight dlight;
  GL::SpotLight slight;
  glm::vec3 background_color;

  // Interface
  Display Interface;

  // Viewer
  Camera Cam;

  // Flags
  bool lightOnHead = true;
  int count = 10;
  float interval = 20.0f;
  std::string diffuse_path = "assets/box_diffuse_map.png";
  std::string specular_path = "assets/box_specular_map.png";
  glm::vec3 pos = glm::vec3(1.0f), size = glm::vec3(1.0f), axis;
  float rotate;
  float deltaLightDir;

public:
  void Loading();

  void Initialize() override;
  void Input(Keyboard& keyboard, Mouse& mouse, float frametime) override;
  void Processing(float frametime) override;
  void Rendering() override;
  void Release() override;
};
