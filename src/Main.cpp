#include "Window.hpp"
#include "Log.hpp"
#include "Errors.hpp"
#include "Camera.hpp"
#include "Primitives.hpp"
#include "Texture.hpp"
#include "Image.hpp"
#include "Display.hpp"
#include "GL/Shader.hpp"
#include "GL/Buffer.hpp"

#include <random>

void Input();
Camera Cam;

void GenerateSphere(std::vector<glm::vec3>& out, const int& nStacks, const int& nSectors, const float& radius) {
  float deltaStack = glm::radians(360.0f) / nStacks;  // each "piece" gets a part of a circle angle
  float deltaSector = glm::radians(180.0f) / nSectors; // is 180 because it dont do a lap in the sphere
  float theta, phi;
  glm::vec3 vert;

  for (int i = 0; i < nStacks; i++) {
    theta = i * deltaStack;
    vert.y = radius * sin(theta);
    for (int j = 0; j < nSectors; j++) {
      phi = j * deltaSector;
      vert.x = radius * sin(phi) * cos(theta);
      vert.z = radius * cos(phi) * cos(theta);

      if (sqrt(vert.x * vert.x + vert.y * vert.y + vert.z * vert.z) >= radius + 0.1 && sqrt(vert.x * vert.x + vert.y * vert.y + vert.z * vert.z) <= radius - 0.1) {
        std::cout << "Something Wrong!\n";
        return;
      } else {
        out.push_back(vert);
      }
    }
  }
}

int main() {
WND::Create("LabX4", 1080, 1080);

  glEnable(GL_MULTISAMPLE);
  glfwSwapInterval(0);

  GL::VertexArrayObject VAO;
  GL::VertexBufferObject<GL_ARRAY_BUFFER> VBO;
  VAO.Bind();
  VBO.Bind(GL_ARRAY_BUFFER);
  VBO.Data(GL_ARRAY_BUFFER, sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
  VBO.Pointer(3, 0);
  VBO.Pointer(3, 3);
  VBO.Pointer(2, 6);
  VBO.Unbind(GL_ARRAY_BUFFER);
  VAO.Unbind();
  
  GL::Shader gShader;
  {
    GL::ShaderObject Fragment(GL_FRAGMENT_SHADER, "shaders/fsGlobal.glsl");
    GL::ShaderObject Vertex(GL_VERTEX_SHADER, "shaders/vsGlobal.glsl");

    gShader.Attach(Fragment);
    gShader.Attach(Vertex);
    if (gShader.Link() != ERR::SUCCESS) Log::errm(gShader.Info());
      gShader.Detach(Fragment);
      gShader.Detach(Vertex);
  }

  GL::Shader lShader;
  { 
    GL::ShaderObject Fragment(GL_FRAGMENT_SHADER, "shaders/fsLight.glsl");
    GL::ShaderObject Vertex(GL_VERTEX_SHADER, "shaders/vsLight.glsl");

    lShader.Attach(Fragment);
    lShader.Attach(Vertex);
    if (lShader.Link() != ERR::SUCCESS) Log::errm(lShader.Info());
      lShader.Detach(Fragment);
      lShader.Detach(Vertex);
  }

  GL::Texture SpecMapBox;
  {
    GL::Image img("assets/box_specular_map.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    SpecMapBox.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
    if (SpecMapBox.Log() != ERR::SUCCESS) Log::err(SpecMapBox.Log());
  }

  GL::Texture DiffMapBox;
  {
    GL::Image img("assets/box_diffuse_map.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    DiffMapBox.Generate(GL_TEXTURE_2D, GL_TEXTURE1, 0, img);
    if (DiffMapBox.Log() != ERR::SUCCESS) Log::err(DiffMapBox.Log());
  }

  // Constants dont have identifier, it means that will use a fixed location at the shaders
  GL::Constant<glm::mat4> View(GL::LOC::VIEW);
  GL::Constant<glm::mat4> Projection(GL::LOC::PROJECTION);
  GL::Constant<glm::mat4> Model(GL::LOC::MODEL);

  GL::Uniform<glm::vec3> ViewPos;
  ViewPos.identifier = Identifier(^^ViewPos);
  Log::err(gShader.GetUniform(ViewPos));

  GL::LightingMap Box;
  Box.identifier = Identifier(^^Box);
  Box.UpdateNames();
  Box.shininess.value = 64.0f;
  Box.diffuse.value = DiffMapBox.Slot();
  Box.specular.value = SpecMapBox.Slot();
  Log::err(gShader.GetUniform(Box));

  GL::Light light;
  light.identifier = Identifier(^^light);
  light.UpdateNames();
  light.ambient.value = glm::vec3(0.3f);
  light.diffuse.value = glm::vec3(1.0f);
  light.specular.value = glm::vec3(1.0f);
  light.constant.value = 1.0f;
  light.linear.value = 0.14f;
  light.quadratic.value = 0.07f;
  light.cutoff.value = cos(glm::radians(12.5f));
  Log::err(gShader.GetUniform(light));

  std::vector<glm::vec3> pos;
  constexpr float MIN = -15.0f;
  constexpr float MAX = 15.0f;

  float bufld[3] = {1.0f, 1.0f, 1.0f};
  float bufla[3] = {0.1f, 0.1f, 0.1f};
  float bufls[3] = {1.0f, 1.0f, 1.0f};
  float buflc = 1.0;
  float bufll = 0.0014;
  float buflq = 0.000007;
  float buflo = 180.0f;
  bool buflp  = true;

  int bufsc = 10;
  int bufsh = 10;
  float bufsr = 5.0f;

  Display HUD(WND::Get());
  HUD.SetDisplay([&](){
    ImGui::Begin("Configurations");
    if (ImGui::Button("Light on Head")) buflp = !buflp;
    ImGui::SliderFloat3("Light Ambient", bufla, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Diffuse", bufld, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Specular", bufls, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Constant", &buflc, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Linear", &bufll, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Quadratic", &buflq, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Amplitude", &buflo, 0.0f, 360.0f);
    ImGui::SliderInt("Sphere Stacks", &bufsc, 0.0f, 1000.0f);
    ImGui::SliderInt("Sphere Sectors", &bufsh, 0.0f, 1000.0f);
    ImGui::SliderFloat("Sphere Radius", &bufsr, 0.0f, 1000.0f);

    light.ambient.value = glm::vec3(bufla[0], bufla[1], bufla[2]);
    light.diffuse.value = glm::vec3(bufld[0], bufld[1], bufld[2]);
    light.specular.value = glm::vec3(bufls[0], bufls[1], bufls[2]);
    light.constant.value = buflc;
    light.linear.value = bufll;
    light.quadratic.value = buflq;
    light.cutoff.value = cos(glm::radians(buflo));

    if (ImGui::Button("Generate")) {
      /*
      for (int i = 0; i < 300; i++) {
        std::random_device rd{};
        std::mt19937 mt{rd()};
        std::uniform_real_distribution<float> x(MIN,MAX),y(MIN,MAX),z(MIN,MAX), w(0.0f, 360.0f);
        pos.push_back(glm::vec4(x(mt), y(mt), z(mt), w(mt)));
      }
      */
      GenerateSphere(pos, bufsc, bufsh, bufsr);
    }
    if (ImGui::Button("Clear")) {
      pos.clear();
    }

    ImGui::End();
  }, 150, 200, 5, 5);

  glEnable(GL_DEPTH_TEST);
  //glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  WND::Loop([&](){
    // Essential
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Input();
    VAO.Bind();

    Cam.Update(WND::ASPECT_RATIO);
    if (buflp) {
      light.position.value = glm::vec3(Cam.GetPosition());
      light.direction.value = glm::vec3(Cam.GetFront());
    } else {
      light.position.value = glm::vec3(1.0f);
      light.direction.value = glm::vec3(1.0f, 0.0f, 0.0f);
    }
    View.value = Cam.GetView();
    Projection.value = Cam.GetProjection();
    Model.value = glm::mat4(1.0f);
    ViewPos.value = Cam.GetPosition();

    // Render
    gShader.Use();
    DiffMapBox.Activate();
    DiffMapBox.Bind();
    Log::err(gShader.SetUniform(Box));
    SpecMapBox.Activate();
    SpecMapBox.Bind();
    Log::err(gShader.SetUniform(Box));
    Log::err(gShader.SetUniform(View));
    Log::err(gShader.SetUniform(Projection));
    Log::err(gShader.SetUniform(ViewPos));
    Log::err(gShader.SetUniform(light));
    Model.value = glm::mat4(1.0f);
    for (auto& member : pos) {
      Model.value = glm::mat4(1.0f);
      Model.value = glm::translate(Model.value, member);
      Model.value = glm::scale(Model.value, glm::vec3(0.25f));
      Log::err(gShader.SetUniform(Model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    lShader.Use();
    //light.position.value = glm::vec3(sin(glfwGetTime()), cos(glfwGetTime()), sin(cos(glfwGetTime())));
    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(light.position.value));
    Model.value = glm::rotate(Model.value, (float)-glfwGetTime(), glm::vec3(0.0f, 1.0f, 0.5f));
    Model.value = glm::scale(Model.value, glm::vec3(0.25f));
    Log::err(lShader.SetUniform(View));
    Log::err(lShader.SetUniform(Projection));
    Log::err(lShader.SetUniform(Model));
    //glDrawArrays(GL_TRIANGLES, 0, 36);

    HUD.Run();
  });
  WND::Destroy();
}

void Input() {
  if (WND::KEYS.isTrue(GLFW_MOUSE_BUTTON_RIGHT)) {
    glfwSetInputMode(WND::Get(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    Cam.InCursor(WND::CURSOR_X, WND::CURSOR_Y);
  } else {
    glfwSetInputMode(WND::Get(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }


  if (WND::KEYS.isTrue(GLFW_KEY_W))
    Cam.InMove(FORWARD,WND::FRAMETIME);
  
  if (WND::KEYS.isTrue(GLFW_KEY_A))
    Cam.InMove(LEFT,WND::FRAMETIME);

  if (WND::KEYS.isTrue(GLFW_KEY_S))
    Cam.InMove(BACKWARD,WND::FRAMETIME);

  if (WND::KEYS.isTrue(GLFW_KEY_D))
    Cam.InMove(RIGHT,WND::FRAMETIME);

  if (WND::KEYS.isTrue(GLFW_KEY_E))
    Cam.InMove(UP,WND::FRAMETIME);

  if (WND::KEYS.isTrue(GLFW_KEY_Q))
    Cam.InMove(DOWN,WND::FRAMETIME);

  if (WND::KEYS.isTrue(GLFW_KEY_LEFT_SHIFT))
    Cam.SetSpeed(FASTER);
  else
    Cam.SetSpeed(DEFAULT);
}
