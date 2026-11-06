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

std::vector<unsigned int> GenerateSphere(std::vector<glm::vec3>& vertices, int nSectors, int nStacks, glm::vec3 radius) {
    float deltaSectors = glm::radians(360.0f) / nSectors;
    float deltaStacks = glm::radians(180.0f) / nStacks;
    glm::vec3 vert;
 
    //int total_size = nStacks * nSectors * 6; // 6 vertices of two triangles
    std::vector<unsigned int> index;
    int stride = nSectors;
   
    for(int i = 0; i <= nStacks; i++) {
        float phi = i * deltaStacks;
        vert.y = (radius.y * cos(phi));
        
        for(int j = 0; j <= nSectors; j++) {
            // Vertices
            float theta = j * deltaSectors;
            vert.x = (radius.x * sin(phi)) * cos(theta);
            vert.z = (radius.z * sin(phi)) * sin(theta);
            vertices.push_back(vert);
            //vert = glm::normalize(vert);
            vertices.push_back(vert);
            vertices.push_back(glm::vec3((j + 1 + ((i + 1) * stride) / nSectors) * j, (((i + 1) * stride) / nStacks) * i, 0.0f));

            // Indexes
            index.push_back(j + 1 + ((i + 1) * stride));
            index.push_back(j + ((i + 1) * stride));
            index.push_back(j + (i * stride));
            
            index.push_back(j + 1 + ((i + 1) * stride));
            index.push_back(j + (i * stride));
            index.push_back(j + 1 + (i * stride));
        }
    }
    
    return index;
}


int main() {
  WND::Create("LabX4", 1080, 1080);

  glEnable(GL_MULTISAMPLE);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glFrontFace(GL_CCW);
  glfwSwapInterval(0);

  GL::VertexArrayObject VAO;
  GL::VertexBufferObject<GL_ARRAY_BUFFER> VBO;
  VAO.Bind();
  VBO.Bind(GL_ARRAY_BUFFER);
  VBO.Data(GL_ARRAY_BUFFER, sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
  VBO.Pointer(3, 0);
  VBO.Pointer(3, 3);
  VBO.Pointer(2, 6);
  VAO.Unbind();
  VBO.Unbind(GL_ARRAY_BUFFER);

  std::vector<glm::vec3> spherePos;
  auto indexes = GenerateSphere(spherePos, 20, 20, glm::vec3(5.0f));

  GL::VertexArrayObject VAOS;
  GL::VertexBufferObject<GL_ARRAY_BUFFER> VBOS;
  GL::VertexBufferObject EBOS;
  VAOS.Bind();
  VBOS.Bind(GL_ARRAY_BUFFER);
  VBOS.Data(GL_ARRAY_BUFFER, spherePos.size() * 3 * sizeof(float), &spherePos[0], GL_STATIC_DRAW, 9);
  VBOS.Pointer(3, 0);
  VBOS.Pointer(3, 3);
  VBOS.Pointer(3, 6);
  EBOS.Bind(GL_ELEMENT_ARRAY_BUFFER);
  EBOS.Data(GL_ELEMENT_ARRAY_BUFFER, indexes.size() * sizeof(unsigned int), &indexes[0], GL_STATIC_DRAW);
  VAOS.Unbind();
  VBOS.Unbind(GL_ARRAY_BUFFER);
  EBOS.Unbind(GL_ELEMENT_ARRAY_BUFFER);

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
    GL::Image img("assets/earth.png");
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

  GL::Uniform<float> imageU;
  imageU.identifier = Identifier(^^imageU);
  Log::err(gShader.GetUniform(imageU));

  GL::Uniform<float> imageV;
  imageV.identifier = Identifier(^^imageV);
  Log::err(gShader.GetUniform(imageV));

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
  light.vec.value = glm::vec4(-0.2f, -1.0f, -0.3f, 0.0f);
  light.ambient.value = glm::vec3(0.3f);
  light.diffuse.value = glm::vec3(1.0f);
  light.specular.value = glm::vec3(1.0f);
  light.constant.value = 1.0f;
  light.linear.value = 0.14f;
  light.quadratic.value = 0.07f;
  Log::err(gShader.GetUniform(light));

  std::vector<glm::vec4> pos;
  constexpr float MIN = -15.0f;
  constexpr float MAX = 15.0f;
  for (int i = 0; i < 300; i++) {
    std::random_device rd{};
    std::mt19937 mt{rd()};
    std::uniform_real_distribution<float> x(MIN,MAX),y(MIN,MAX),z(MIN,MAX), w(0.0f, 360.0f);
    pos.push_back(glm::vec4(x(mt), y(mt), z(mt), w(mt)));
  }

  float bufld[3] = {1.0f, 1.0f, 1.0f};
  float bufla[3] = {0.1f, 0.1f, 0.1f};
  float bufls[3] = {1.0f, 1.0f, 1.0f};
  float buflc = 1.0;
  float bufll = 0.0014;
  float buflq = 0.000007;
  float bufu = 1.0f;
  float bufv = 1.0f;
  

  Display HUD(WND::Get());
  HUD.SetDisplay([&](){
    ImGui::Begin("Configurations");
    ImGui::SliderFloat3("Light Ambient", bufla, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Diffuse", bufld, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Specular", bufls, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Constant", &buflc, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Linear", &bufll, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Quadratic", &buflq, 0.0f, 1.0f);
    ImGui::SliderFloat("U", &bufu, -10.0f, 10.0f);
    ImGui::SliderFloat("V", &bufv, -10.0f, 10.0f);

    light.ambient.value = glm::vec3(bufla[0], bufla[1], bufla[2]);
    light.diffuse.value = glm::vec3(bufld[0], bufld[1], bufld[2]);
    light.specular.value = glm::vec3(bufls[0], bufls[1], bufls[2]);
    light.constant.value = buflc;
    light.linear.value = bufll;
    light.quadratic.value = buflq;
    imageU.value = bufu;
    imageV.value = bufv;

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
    light.vec.value = glm::vec4(Cam.GetPosition(), 1.0f);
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
    Log::err(gShader.SetUniform(imageU));
    Log::err(gShader.SetUniform(imageV));
    Model.value = glm::mat4(1.0f);
    
    //for (auto& member : indexes) {
    //  Model.value = glm::mat4(1.0f);
    //  Model.value = glm::translate(Model.value, spherePos[member + 20.0f]);
    //  Model.value = glm::scale(Model.value, glm::vec3(0.5f));
    //  Log::err(gShader.SetUniform(Model));
    //  glDrawArrays(GL_TRIANGLES, 0, 36);
    //}

    VAOS.Bind();
    //lShader.Use();
    //light.position.value = glm::vec3(sin(glfwGetTime()), cos(glfwGetTime()), sin(cos(glfwGetTime())));
    Model.value = glm::mat4(1.0f);
    Log::err(lShader.SetUniform(View));
    Log::err(lShader.SetUniform(Projection));

    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(-15.0f, 0.0f, 0.0f));
    Log::err(lShader.SetUniform(Model));
    glDrawElements(GL_TRIANGLES, indexes.size(),GL_UNSIGNED_INT, nullptr);

    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(0.0f, 0.0f, 0.0f));
    Log::err(lShader.SetUniform(Model));
    glPointSize(2.5f);
    glDrawElements(GL_POINTS, indexes.size(),GL_UNSIGNED_INT, nullptr);

    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(15.0f, 0.0f, 0.0f));
    Log::err(lShader.SetUniform(Model));
    glDrawElements(GL_LINES, indexes.size(),GL_UNSIGNED_INT, nullptr);

    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(0.0f, 0.0f, 15.0f));
    Log::err(lShader.SetUniform(Model));
    glDrawArrays(GL_TRIANGLES, 0, spherePos.size());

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
