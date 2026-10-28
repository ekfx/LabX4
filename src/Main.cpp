#include "Window.hpp"
#include "Log.hpp"
#include "Errors.hpp"
#include "Camera.hpp"
#include "Primitives.hpp"
#include "Texture.hpp"
#include "Image.hpp"
#include "GL/Shader.hpp"
#include "GL/Buffer.hpp"

void Input();
Camera Cam;

int main() {
  WND::Create("LabX4", 800, 600);
  glfwWindowHint(GLFW_SAMPLES, 4);
  glEnable(GL_MULTISAMPLE);
  glfwSwapInterval(0);
  glfwSetInputMode(WND::Get(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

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

  GL::Constant<int> TexSlot(GL::LOC::TEXTURE_SLOT);

  GL::Texture Sky;
  {
    GL::Image img("assets/block.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    Sky.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
    if (Sky.Log() != ERR::SUCCESS) Log::err(Sky.Log());
  }

  GL::Texture Block;
  {
    GL::Image img("assets/nightsky.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    Block.Generate(GL_TEXTURE_2D, GL_TEXTURE1, 0, img);
    if (Block.Log() != ERR::SUCCESS) Log::err(Block.Log());
  }

  GL::Texture Light;
  {
    GL::Image img("assets/wood.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    Light.Generate(GL_TEXTURE_2D, GL_TEXTURE2, 0, img);
    if (Light.Log() != ERR::SUCCESS) Log::err(Light.Log());
  }

  // Constants dont have identifier, it means that will use a fixed location at the shaders
  GL::Constant<glm::mat4> View(GL::LOC::VIEW);
  GL::Constant<glm::mat4> Projection(GL::LOC::PROJECTION);
  GL::Constant<glm::mat4> Model(GL::LOC::MODEL);

  GL::Uniform<glm::vec3> ViewPos; 
  ViewPos.identifier = Identifier(^^ViewPos);
  Log::err(gShader.GetUniform(ViewPos));

  GL::Material material;
  material.identifier = Identifier(^^material);
  material.UpdateNames();
  material.shininess.value = 128.0f;
  material.diffuse.value = glm::vec3(1.0f);
  material.specular.value = glm::vec3(1.0f);
  material.ambient.value = glm::vec3(1.0f);
  Log::err(gShader.GetUniform(material));

  GL::Light light;
  light.identifier = Identifier(^^light);
  light.UpdateNames();
  light.ambient.value = glm::vec3(0.1f);
  light.diffuse.value = glm::vec3(0.7f, 1.0f, 0.1f);
  light.specular.value = glm::vec3(0.5f);
  Log::err(gShader.GetUniform(light));

  glEnable(GL_DEPTH_TEST);
  glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
  WND::Loop([&](){
    light.ambient.value = glm::vec3(sin(glfwGetTime() * 0.25f), cos(glfwGetTime() * 0.45f), cos(glfwGetTime())) * 0.25f + 1.0f;
    light.diffuse.value = glm::vec3(cos(glfwGetTime()), sin(glfwGetTime() * 1.8f), sin(glfwGetTime() * 0.1f)) * 0.5f + 1.0f;
    light.ambient.value = glm::vec3(cos(glfwGetTime()), sin(glfwGetTime() * 1.8f), sin(glfwGetTime() * 0.1f)) * 0.25f + 1.0f;

    // Essential
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Input();
    VAO.Bind();

    Cam.Update(WND::ASPECT_RATIO);
    View.value = Cam.GetView();
    Projection.value = Cam.GetProjection();
    Model.value = glm::mat4(1.0f);
    ViewPos.value = Cam.GetPosition();
    //light.position.value = ViewPos.value;

    // Render
    
    gShader.Use();
    Sky.Bind();
    Sky.Activate();
    Model.value = glm::mat4(1.0f);
    Model.value = glm::rotate(Model.value, (float)glm::radians(glfwGetTime()), glm::vec3(1.0f));
    Model.value = glm::scale(Model.value, glm::vec3(200.0f));
    TexSlot.value = Sky.Slot();
    Log::err(gShader.SetUniform(TexSlot));
    Log::err(gShader.SetUniform(View));
    Log::err(gShader.SetUniform(Projection));
    Log::err(gShader.SetUniform(Model));
    //glDrawArrays(GL_TRIANGLES, 0, 36);
    Sky.Unbind();
    

    gShader.Use();
    Block.Bind();
    Block.Activate();
    TexSlot.value = Block.Slot();
    Log::err(gShader.SetUniform(TexSlot));
    Log::err(gShader.SetUniform(View));
    Log::err(gShader.SetUniform(Projection));
    Log::err(gShader.SetUniform(ViewPos));
    Log::err(gShader.SetUniform(material));
    Log::err(gShader.SetUniform(light));
    /*    
    for(int i = -5; i < 5; i++) {
    for (int j = -5; j < 5; j++) {
        Model.value = glm::mat4(1.0f);
        Model.value = glm::translate(Model.value, glm::vec3(i, 0.0f, j));
        Log::err(gShader.SetUniform(Model));
        glDrawArrays(GL_TRIANGLES, 0, 36);
      }
    }
    */
    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(0.0f));
    Model.value = glm::scale(Model.value, glm::vec3(100.0f, 1.0f, 100.0f));
    Log::err(gShader.SetUniform(Model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
     
    Block.Unbind();

    lShader.Use();
    Light.Bind();
    Light.Activate();
    Model.value = glm::mat4(1.0f);
    //light.position.value = glm::vec3(sin(glfwGetTime()) * 2.0f, cos(glfwGetTime()), cos(glfwGetTime()) * 2.0f);
    light.position.value = glm::vec3(1.5f);
    Model.value = glm::translate(Model.value, light.position.value);
    Model.value = glm::rotate(Model.value, (float)-glfwGetTime(), glm::vec3(0.0f, 1.0f, 0.5f));
    Model.value = glm::scale(Model.value, glm::vec3(0.5f));
    TexSlot.value = Light.Slot();
    Log::err(lShader.SetUniform(TexSlot));
    Log::err(lShader.SetUniform(View));
    Log::err(lShader.SetUniform(Projection));
    Log::err(lShader.SetUniform(Model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
    Light.Unbind();
  });
  WND::Destroy();
}

void Input() {
  Cam.InCursor(WND::CURSOR_X, WND::CURSOR_Y);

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
