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
    int stride = nSectors + 1; // because the zero is included
   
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
            vertices.push_back(glm::vec3((1.0f / nSectors) * j * vert.x * 0.15f, (1.0f / nStacks) * i, 1.0f));

            // Indexes
            if (i < nStacks && j < nSectors) {  
              // to not include the below stack thats no exist
              index.push_back(j + 1 + ((i + 1) * stride));
              index.push_back(j + ((i + 1) * stride));
              index.push_back(j + (i * stride));
            
              index.push_back(j + 1 + ((i + 1) * stride));
              index.push_back(j + (i * stride));
              index.push_back(j + 1 + (i * stride));
            }
        }
    }
    
    return index;
}

std::vector<glm::mat4> GenerateRandomPositions(const int& count) {
  std::random_device rd{};
  std::mt19937 mt{rd()};
  std::uniform_real_distribution<float> x(-100.0f, 100.0f);
  std::vector<glm::mat4> pos;
  glm::mat4 tmp;
  pos.reserve(sizeof(glm::mat4) * count);
  for (int i = 0; i < count; i++) {
    tmp = glm::mat4(1.0f);
    tmp = glm::translate(tmp, glm::vec3(x(mt), x(mt), x(mt)));
    pos.push_back(tmp);
  }
  return pos;
}

int main() {
  WND::Create("LabX4", 1080, 1080);

  glEnable(GL_MULTISAMPLE);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  glFrontFace(GL_CCW);
  glfwSwapInterval(0);

  GL::VertexArrayObject VAO;
  GL::VertexBufferObject VBO;
  VAO.Bind();
  VBO.Bind();
  VBO.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
  VBO.Pointer(3, 0);
  VBO.Pointer(3, 3);
  VBO.Pointer(2, 6);
  VAO.Unbind();
  VBO.Unbind();

  std::vector<glm::vec3> spherePos;
  auto indexes = GenerateSphere(spherePos, 20, 20, glm::vec3(5.0f));

  auto RandPos = GenerateRandomPositions(5000);

  GL::VertexArrayObject VAOS;
  GL::VertexBufferObject VBOS;
  GL::Buffer EBOS(GL_ELEMENT_ARRAY_BUFFER);
  VAOS.Bind();
    VBOS.Bind();
    VBOS.Data(spherePos.size() * 3 * sizeof(float), &spherePos[0], GL_STATIC_DRAW, 9);
    VBOS.Pointer(3, 0);
    VBOS.Pointer(3, 3);
    VBOS.Pointer(3, 6);

    EBOS.Bind();
    EBOS.Data(indexes.size() * sizeof(unsigned int), &indexes[0], GL_STATIC_DRAW);
  VAOS.Unbind();
    VBOS.Unbind();
    EBOS.Unbind();

  GL::Buffer UBO(GL_SHADER_STORAGE_BUFFER);
  UBO.Bind();
    UBO.Data(RandPos.size() * sizeof(glm::mat4), &RandPos[0], GL_DYNAMIC_DRAW);
    UBO.BindBase(0);
  UBO.Unbind();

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

  float bufld[3] = {1.0f, 1.0f, 1.0f};
  float bufla[3] = {0.1f, 0.1f, 0.1f};
  float bufls[3] = {1.0f, 1.0f, 1.0f};
  float buflc = 1.0;
  float bufll = 0.0014;
  float buflq = 0.000007;


  Display HUD(WND::Get());
  HUD.SetDisplay([&](){
    ImGui::Begin("Configurations");
    ImGui::SliderFloat3("Light Ambient", bufla, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Diffuse", bufld, 0.0f, 1.0f);
    ImGui::SliderFloat3("Light Specular", bufls, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Constant", &buflc, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Linear", &bufll, 0.0f, 1.0f);
    ImGui::SliderFloat("Light Quadratic", &buflq, 0.0f, 1.0f);

    light.ambient.value = glm::vec3(bufla[0], bufla[1], bufla[2]);
    light.diffuse.value = glm::vec3(bufld[0], bufld[1], bufld[2]);
    light.specular.value = glm::vec3(bufls[0], bufls[1], bufls[2]);
    light.constant.value = buflc;
    light.linear.value = bufll;
    light.quadratic.value = buflq;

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
    Model.value = glm::mat4(1.0f);
    
    VAOS.Bind();
    Log::err(lShader.SetUniform(View));
    Log::err(lShader.SetUniform(Projection));
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINES);
    glDrawElementsInstanced(GL_LINES, indexes.size(), GL_UNSIGNED_INT, (void*)0, RandPos.size());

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
