#include <iostream>
#include <vector>

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

#include "Window.hpp"
#include "Log.hpp"
#include "Primitives.hpp"
#include "Camera.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"

struct alignas(16) Light {
  glm::vec4 vector; // set the w attribute to zero to indicate a direction.
  glm::vec4 light;  // simpler because a real-game light almost only uses it.
};

void LoadPair(GL::Shader& shader, const std::filesystem::path& vertex_path, const std::filesystem::path& frag_path);

int main() {   

  //////////////////////////////////////////////////////////////////////////////////////////
  // Initialize
  WND::Init();  // Initialize context, first of all
  glfwWindowHint(GLFW_SAMPLES, 4);
  WND::Create("LabX5", 800, 600);
  glfwSwapInterval(0);
  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.3f, 0.3f, 0.3f, 1.0f);

  /////////////////////////////////////////////////////////////////////////////////////////
  // Define Data

  GL::VertexArrayObject VAO_cube;
  GL::VertexBufferObject VBO_cube; 

  GL::VertexArrayObject VAO;
  GL::VertexBufferObject VBO; 
  GL::Buffer EBO(GL_ELEMENT_ARRAY_BUFFER);
  GL::Buffer UBO(GL_UNIFORM_BUFFER);
  GL::Buffer UBOL(GL_UNIFORM_BUFFER);

  GL::Shader GlobalShader;
  GL::Shader LightShader;
  GL::Constant<glm::mat4> View(GL::VIEW), Projection(GL::PROJECTION), Model(GL::MODEL);

  std::vector<glm::vec3> SphereVertices;
  std::vector<unsigned int> SphereIndices;
  std::vector<glm::mat4> SpherePositions;
  std::vector<Light> CubeLights;

  Camera Cam;
  
  /////////////////////////////////////////////////////////////////////////////////////////
  // Define Lambda

  auto Loading    = [&]() {
    SphereIndices = GenerateSphere(SphereVertices, 36, 36, glm::vec3(2.0f));
    int k = 0;
    for (int i = -10; i < 10; i++) {
      for (int j = -10; j < 10; j++) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(j * 5.0f, 0.0f, i * 5.0f));
        SpherePositions.push_back(model);
        k++;
        //SphereLights.push_back({glm::vec4(i * 2.0f, 10.0f, 0.0f, 1.0f), glm::vec4(1.0f)});
      }
      
      CubeLights.push_back({glm::vec4(i * 10.0f, 10.0f, i * 10.0f, 1.0f), glm::vec4(1.0f)});
    }
    std::cout << k << std::endl;

    LoadPair(GlobalShader, "shaders/vsGlobal.glsl", "shaders/fsGlobal.glsl");
    LoadPair(LightShader, "shaders/vsLight.glsl", "shaders/fsLight.glsl");
    
    VAO.Bind();
      VBO.Bind();
      VBO.Data(SphereVertices.size() * sizeof(glm::vec3), &SphereVertices[0], GL_STATIC_DRAW, 9);
      VBO.Pointer(3, 0);
      VBO.Pointer(3, 3);
      VBO.Pointer(3, 6);

      EBO.Bind();
      EBO.Data(SphereIndices.size() * sizeof(int), &SphereIndices[0], GL_STATIC_DRAW);
    VAO.Unbind();
      VBO.Unbind();
      EBO.Unbind();

    UBO.Bind();
      UBO.Data(SpherePositions.size() * sizeof(glm::mat4), &SpherePositions[0], GL_DYNAMIC_DRAW);
      UBO.BindBase(0);
    UBO.Unbind();

    UBOL.Bind();
      UBOL.Data(CubeLights.size() * sizeof(Light), &CubeLights[0], GL_DYNAMIC_DRAW);
      UBOL.BindBase(1);
    UBOL.Unbind();

    VAO_cube.Bind();
      VBO_cube.Bind();
      VBO_cube.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
      VBO_cube.Pointer(3, 0);
      VBO_cube.Pointer(3, 3);
      VBO_cube.Pointer(2, 6);
    VAO_cube.Unbind();
      VBO_cube.Unbind();
  };

  auto Processing = [&]() {
    Cam.Update(WND::ASPECT_RATIO);
    View.value = Cam.GetView();
    Projection.value = Cam.GetProjection();

    int i = 0; 
    for (auto& m : CubeLights) {
      m.vector = glm::vec4(sin(glfwGetTime()) * 10.0f * i, 10.0f, cos(glfwGetTime()) * 10.0f * i, 1.0f);
      i++;
    }
    glBufferSubData(UBOL.GetTarget(), 0, CubeLights.size() * sizeof(Light), &CubeLights[0]);
  };

  auto Rendering  = [&]() {
    //enfim, eu vou
    //continuar no learnopengl,
    //seguir a lore do stalker,
    //criar minha demo e ir apri
    //morando meu sistema de col
    //isão e partir pra vulkan e 
    //criar meu proprio VMA
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  
    VAO_cube.Bind();
    LightShader.Use();
    Log::err(LightShader.SetUniform(View));
    Log::err(LightShader.SetUniform(Projection));
    for (auto& m : CubeLights) {
      Model.value = glm::mat4(1.0f);
      Model.value = glm::translate(Model.value, glm::vec3(m.vector));
      Log::err(LightShader.SetUniform(Model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    
    GlobalShader.Use();
    Log::err(GlobalShader.SetUniform(View));
    Log::err(GlobalShader.SetUniform(Projection));
    Model.value = glm::mat4(1.0f);
    Log::err(GlobalShader.SetUniform(Model));
    VAO.Bind();
    UBO.Bind();
    UBOL.Bind();
    glDrawElementsInstanced(GL_TRIANGLES, SphereIndices.size(), GL_UNSIGNED_INT, (void*)0, SpherePositions.size());
  };

  auto Input      = [&]() {

    if (WND::KEYS.isTrue(GLFW_MOUSE_BUTTON_RIGHT)) {
      glfwSetInputMode(WND::Get(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
      Cam.InCursor(WND::CURSOR_X, WND::CURSOR_Y);

      if (WND::KEYS.isTrue(GLFW_KEY_LEFT_SHIFT))
        Cam.SetSpeed(FASTER);
      else 
        Cam.SetSpeed(DEFAULT);
  
      if (WND::KEYS.isTrue(GLFW_KEY_W))
        Cam.InMove(FORWARD, WND::FRAMETIME);

      if (WND::KEYS.isTrue(GLFW_KEY_A))
        Cam.InMove(LEFT, WND::FRAMETIME);

      if (WND::KEYS.isTrue(GLFW_KEY_S))
        Cam.InMove(BACKWARD, WND::FRAMETIME);

      if (WND::KEYS.isTrue(GLFW_KEY_D))
        Cam.InMove(RIGHT, WND::FRAMETIME);

      if (WND::KEYS.isTrue(GLFW_KEY_Q))
        Cam.InMove(DOWN, WND::FRAMETIME);

      if (WND::KEYS.isTrue(GLFW_KEY_E))
        Cam.InMove(UP, WND::FRAMETIME);

    } else {
      glfwSetInputMode(WND::Get(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
  };

  auto Release    = [&]() {
    VBO.Destroy();
    VAO.Destroy();
    UBO.Destroy();
    EBO.Destroy();
    SphereVertices.clear();
    SphereIndices.clear();
    SpherePositions.clear();
  };
 
  /////////////////////////////////////////////////////////////////////////////////////////
  // Data
  Loading();

  /////////////////////////////////////////////////////////////////////////////////////////
  // Loop
  WND::Loop([&](){
    Input();
    Processing();
    Rendering();
  });

  //////////////////////////////////////////////////////////////////////////////////////////
  // Releases
  Release();
  WND::Destroy();

  return 0;
}

void LoadPair(GL::Shader& shader, const std::filesystem::path& vertex_path, const std::filesystem::path& frag_path) {
  GL::ShaderObject vert(GL_VERTEX_SHADER, vertex_path);
  if (vert.Error() != ERR::SUCCESS) Log::errf(vert.Error(), vert.Info());

  GL::ShaderObject frag(GL_FRAGMENT_SHADER, frag_path);
  if (frag.Error() != ERR::SUCCESS) Log::errf(frag.Error(), frag.Info());

  shader.Attach(vert);
  shader.Attach(frag);
  shader.Link();
  shader.Detach(vert);
  shader.Detach(frag);

  if (shader.Error() != ERR::SUCCESS) Log::errf(shader.Error(), shader.Info());
}
