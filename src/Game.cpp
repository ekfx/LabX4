#include "Game.hpp"

void Game::Allocate() { 
  Shaders.emplace_back(new GL::Shader);
  global_shader = Shaders.size() - 1;

  VAOs.emplace_back(new GL::VertexArrayObject);
  vao_cube = VAOs.size() - 1;

  VBOs.push_back(new GL::VertexBufferObject);
  vbo_cube = VBOs.size() - 1;

  Model = new GL::Constant<glm::mat4>(GL::MODEL);
  View = new GL::Constant<glm::mat4>(GL::VIEW);
  Projection = new GL::Constant<glm::mat4>(GL::PROJECTION);
}

void Game::Loading() {
  {
    GL::ShaderObject vert(GL_VERTEX_SHADER, "shaders/vsLight.glsl");
    if (vert.Error() != ERR::SUCCESS) Log::errf(vert.Error(), vert.Info());

    GL::ShaderObject frag(GL_FRAGMENT_SHADER, "shaders/fsLight.glsl");
    if (frag.Error() != ERR::SUCCESS) Log::errf(frag.Error(), frag.Info());

    Shaders[global_shader]->Attach(vert);
    Shaders[global_shader]->Attach(frag);
    Shaders[global_shader]->Link();
    Shaders[global_shader]->Detach(vert);
    Shaders[global_shader]->Detach(frag);
  }

  VAOs[vao_cube]->Bind();
    VBOs[vbo_cube]->Bind();
    VBOs[vbo_cube]->Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
    VBOs[vbo_cube]->Pointer(3, 0);
    VBOs[vbo_cube]->Pointer(3, 3);
    VBOs[vbo_cube]->Pointer(2, 6);
  VAOs[vao_cube]->Unbind();
    VBOs[vbo_cube]->Unbind();
}

void Game::Initialize() {
  Allocate();
  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glEnable(GL_DEPTH_TEST);
  Loading();
}

void Game::Input(Keyboard& keyboard, Mouse& mouse, float frametime) {
  if (mouse.GetButton(GLFW_MOUSE_BUTTON_RIGHT)) {
    glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    Cam.InCursor(mouse.GetPositionX(), mouse.GetPositionY()); 

    if (keyboard.GetKey(GLFW_KEY_W)) {
      Cam.InMove(FORWARD, frametime);
    }

    if (keyboard.GetKey(GLFW_KEY_A)) {
      Cam.InMove(LEFT, frametime);
    }

    if (keyboard.GetKey(GLFW_KEY_S)) {
      Cam.InMove(BACKWARD, frametime);
    }

    if (keyboard.GetKey(GLFW_KEY_D)) {
      Cam.InMove(RIGHT, frametime);
    }

    if (keyboard.GetKey(GLFW_KEY_Q)) {
      Cam.InMove(DOWN, frametime);
    }

    if (keyboard.GetKey(GLFW_KEY_E)) {
      Cam.InMove(UP, frametime);
    }

    if (keyboard.GetKey(GLFW_KEY_LEFT_SHIFT)) {
      Cam.SetSpeed(FASTER);
    } else {
      Cam.SetSpeed(DEFAULT);
    }
  } else {
    glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }
}

void Game::Processing(float frametime) {
  Cam.Update(AspectRatio());
  Model->value = glm::mat4(1.0f);
  View->value = Cam.GetView();
  Projection->value = Cam.GetProjection();
}

void Game::Rendering() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  VAOs[vao_cube]->Bind();
  Shaders[global_shader]->Use();
  Log::err(Shaders[global_shader]->SetUniform(*Model));
  Log::err(Shaders[global_shader]->SetUniform(*View));
  Log::err(Shaders[global_shader]->SetUniform(*Projection));
  glDrawArrays(GL_TRIANGLES, 0, 36);
}

void Game::Release() {
  Shaders[global_shader]->Destroy();
  VBOs[vbo_cube]->Destroy();
  VAOs[vao_cube]->Destroy();
  
  delete Model;
  delete View;
  delete Projection;
  delete Shaders[global_shader];
  delete VAOs[vao_cube];
  delete VBOs[vbo_cube];
}

