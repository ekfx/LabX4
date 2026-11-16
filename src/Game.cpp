#include "Game.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Loading() {
  Model.location = GL::MODEL;
  View.location = GL::VIEW;
  Projection.location = GL::PROJECTION;

  {
    GL::Image img("assets/box_specular_map.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);
    t_cube_diffuse.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
    if (t_cube_diffuse.Log() != ERR::SUCCESS) Log::err(t_cube_diffuse.Log());
  }

  {
    GL::Image img("assets/box_diffuse_map.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);
    t_cube_specular.Generate(GL_TEXTURE_2D, GL_TEXTURE1, 0, img);
    if (t_cube_specular.Log() != ERR::SUCCESS) Log::err(t_cube_specular.Log());
  }

  {
    GL::ShaderObject vert(GL_VERTEX_SHADER, "shaders/vertexShaderObject.glsl");
    if (vert.Log() != ERR::SUCCESS) Log::errf(vert.Log(), vert.Info());

    GL::ShaderObject frag(GL_FRAGMENT_SHADER, "shaders/fragmentShaderObject.glsl");
    if (frag.Log() != ERR::SUCCESS) Log::errf(frag.Log(), frag.Info());

    s_global.Attach(vert);
    s_global.Attach(frag);
    auto err = s_global.Link();
    if (err != ERR::SUCCESS) Log::errf(err, s_global.Info());
    s_global.Detach(vert);
    s_global.Detach(frag);
  }

  {
    Box.identifier = Identifier(^^Box);
    Box.UpdateNames();
    Box.diffuse.value = t_cube_diffuse.Slot();
    Box.specular.value = t_cube_specular.Slot();
    Box.shininess.value = 16;
    s_global.GetUniform(Box);

    light.identifier = Identifier(^^light);
    light.UpdateNames();
    light.diffuse.value = light.specular.value = glm::vec3(1.0f);
    light.ambient.value = glm::vec4(0.2f);
    light.constant.value = 1.0f;
    light.linear.value = 0.007f;
    light.quadratic.value = 0.0032f;
    light.cutOff.value = cos(glm::radians(24.5f));
    light.position.value = glm::vec3(-9.0f, 0.0f, 0.0f);
    light.direction.value = glm::vec3(1.0f, 0.0f, 0.0f);
    s_global.GetUniform(light);

    ViewPos.identifier = Identifier(^^ViewPos);
    s_global.GetUniform(ViewPos);
  }

  a_cube.Bind();
    b_cube.Bind();
    b_cube.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
    b_cube.Pointer(3, 0);
    b_cube.Pointer(3, 3);
    b_cube.Pointer(2, 6);
  a_cube.Unbind();
    b_cube.Unbind();

  i_sphere = GenerateSphere(v_sphere, 25, 25, glm::vec3(2.5f));

  a_sphere.Bind();
    b_sphere.Bind();
    b_sphere.Data(v_sphere.size() * 3 * sizeof(float), &v_sphere[0], GL_STATIC_DRAW, 9);
    b_sphere.Pointer(3, 0);
    b_sphere.Pointer(3, 3);
    b_sphere.Pointer(3, 6);

    e_sphere.SetTarget(GL_ELEMENT_ARRAY_BUFFER);
    e_sphere.Bind();
    e_sphere.Data(i_sphere.size() * sizeof(unsigned int), &i_sphere[0], GL_STATIC_DRAW);
  a_sphere.Unbind();
    b_sphere.Unbind();
    e_sphere.Unbind();

  glm::mat4 m = glm::mat4(1.0f);
  for (int i = 0; i < 200; i++) {
    std::random_device rd{};
    std::mt19937 mt{rd()};
    std::uniform_real_distribution<float> pos(-10.0f, 10.0f);
    m = glm::mat4(1.0f);
    m = glm::translate(m, glm::vec3(pos(mt), pos(mt), pos(mt)));
    m = glm::rotate(m, pos(mt) * 5.0f, glm::vec3(pos(mt) * 0.09, pos(mt) * 0.09, pos(mt) * 0.09));
    Models.push_back(m);
  }

}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Initialize() {
  glfwSwapInterval(0);
  Loading();
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
  glEnable(GL_DEPTH_TEST); 
  glEnable(GL_MULTISAMPLE);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Input(Keyboard& keyboard, Mouse& mouse, float frametime) {
  if (mouse.GetButton(GLFW_MOUSE_BUTTON_RIGHT)) {
    glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    Cam.InCursor(mouse.GetPositionX(), mouse.GetPositionY()); 

    if (keyboard.GetKey(GLFW_KEY_W)) {Cam.InMove(FORWARD, frametime);}
    if (keyboard.GetKey(GLFW_KEY_A)) { Cam.InMove(LEFT, frametime); }
    if (keyboard.GetKey(GLFW_KEY_S)) {Cam.InMove(BACKWARD, frametime);}
    if (keyboard.GetKey(GLFW_KEY_D)) {Cam.InMove(RIGHT, frametime);}
    if (keyboard.GetKey(GLFW_KEY_Q)) {Cam.InMove(DOWN, frametime);}
    if (keyboard.GetKey(GLFW_KEY_E)) {Cam.InMove(UP, frametime);}
    if (keyboard.GetKey(GLFW_KEY_LEFT_SHIFT)) {Cam.SetSpeed(FASTER);} 
    else { Cam.SetSpeed(DEFAULT);}
  } else {
    glfwSetCursorPos(GetWindow(), 0.0, 0.0);
    glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Processing(float frametime) {
  Cam.Update(AspectRatio());
  View.value = Cam.GetView();
  Projection.value = Cam.GetProjection();
  Model.value = glm::mat4(1.0f);
  //light.position.value = Cam.GetPosition();
  //light.direction.value = Cam.GetFront();
  ViewPos.value = Cam.GetPosition(); 
}

void Game::Rendering() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  a_cube.Bind();
  s_global.Use();
  s_global.SetUniform(Projection);
  s_global.SetUniform(View);

  t_cube_diffuse.Bind();
  t_cube_diffuse.Activate();

  t_cube_specular.Bind();
  t_cube_specular.Activate();

  Log::err(s_global.SetUniform(ViewPos));
  Log::err(s_global.SetUniform(Box));
  Log::err(s_global.SetUniform(light));

  for (auto& m : Models) {
    Model.value = m;
    Log::err(s_global.SetUniform(Model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  for (int i = -19; i < 20; i++) {
    for (int j = -19; j < 20; j++) {
      Model.value = glm::mat4(1.0f);
      Model.value = glm::translate(Model.value, glm::vec3(i, -10.0f, j));
      Log::err(s_global.SetUniform(Model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }
  }

  a_cube.Unbind();

  a_sphere.Bind();
  s_global.Use();
  s_global.SetUniform(Projection);
  s_global.SetUniform(View);
  Model.value = glm::mat4(1.0f);
  Model.value = glm::translate(Model.value, glm::vec3(light.position.value));
  Log::err(s_global.SetUniform(Model));
  glDrawElements(GL_TRIANGLES, i_sphere.size(), GL_UNSIGNED_INT, &i_sphere[0]);
  a_sphere.Unbind();

}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Release() {
  b_cube.Destroy();
  a_cube.Destroy();
  t_cube_specular.Destroy();
  t_cube_diffuse.Destroy();

  i_sphere.clear();
  v_sphere.clear();
  b_sphere.Destroy();
  a_sphere.Destroy();
  e_sphere.Destroy();

  Models.clear();

  s_global.Destroy();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
