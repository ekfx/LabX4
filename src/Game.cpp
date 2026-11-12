#include "Game.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Loading() {
  Model.location = GL::MODEL;
  View.location = GL::VIEW;
  Projection.location = GL::PROJECTION;
  TextureSlot.location = GL::TEXTURE_SLOT;

  {
    GL::ShaderObject vert(GL_VERTEX_SHADER, "shaders/vsLight.glsl");
    GL::ShaderObject frag(GL_FRAGMENT_SHADER, "shaders/fsLight.glsl");
    s_global.Attach(vert);
    s_global.Attach(frag);
    Log::err(s_global.Link());
    s_global.Detach(vert);
    s_global.Detach(frag);

    Color.identifier = Identifier(^^Color);
    s_global.GetUniform(Color);
  }

  a_cube.Bind();
    b_cube.Bind();
    b_cube.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
    b_cube.Pointer(3, 0);
    b_cube.Pointer(3, 3);
    b_cube.Pointer(2, 6);
  a_cube.Unbind();
    b_cube.Unbind();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Initialize() {
  Loading();
  glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
  glEnable(GL_DEPTH_TEST);

  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      x.push_back(i + 0.1f);
      y.push_back(0.0f);
      z.push_back(j + 0.1f);
    }
  }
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

  sx = Nearby(x, Cam.GetPosition().x, 2.0f);
  sy = Nearby(x, Cam.GetPosition().y, 2.0f);
  sz = Nearby(x, Cam.GetPosition().z, 2.0f);

  int greater[3] = {sx.size(), sy.size(), sz.size()};
  int chosen = 0;
  for (int i = 0; i < 3; i++) {
    if (chosen < greater[i]) {
      chosen = i;
    }
  }
  
  sx.resize(greater[chosen], 0.0f);
  sy.resize(greater[chosen], 0.0f);
  sz.resize(greater[chosen], 0.0f);
}

void Game::Rendering() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  a_cube.Bind();
  s_global.Use();
  s_global.SetUniform(View);
  s_global.SetUniform(Projection);
  for (int i = 0; i < x.size(); i++) {
    Color.value = 0;
    s_global.SetUniform(Color);
    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(x[i], y[i], z[i]));
    s_global.SetUniform(Model);
    glDrawArrays(GL_TRIANGLES, 0, 36);     

  }

  Color.value = 1;
  for (int k = 0; k < sx.size(); k++) {
    s_global.SetUniform(Color);
    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(x[sx[k]], y[sy[k]] + 1.0f, z[sz[k]]));
    s_global.SetUniform(Model);
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  a_cube.Unbind();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Release() {
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
