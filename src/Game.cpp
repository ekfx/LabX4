#include "Game.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Loading() {
  Model.location = GL::MODEL;
  View.location = GL::VIEW;
  Projection.location = GL::PROJECTION;

  {
    GL::Image img(specular_path);
    if (img.log != ERR::SUCCESS) Log::err(img.log);
    t_cube_diffuse.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
    if (t_cube_diffuse.Log() != ERR::SUCCESS) Log::err(t_cube_diffuse.Log());
  }

  {
    GL::Image img(diffuse_path);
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
    GL::ShaderObject vert(GL_VERTEX_SHADER, "shaders/lightVertexShader.glsl");
    if (vert.Log() != ERR::SUCCESS) Log::errf(vert.Log(), vert.Info());

    GL::ShaderObject frag(GL_FRAGMENT_SHADER, "shaders/lightFragmentShader.glsl");
    if (frag.Log() != ERR::SUCCESS) Log::errf(frag.Log(), frag.Info());

    s_light.Attach(vert);
    s_light.Attach(frag);
    auto err = s_light.Link();
    if (err != ERR::SUCCESS) Log::errf(err, s_light.Info());
    s_light.Detach(vert);
    s_light.Detach(frag);
  }

  {
    map.identifier = Identifier(^^map);
    map.UpdateNames();
    map.diffuse.value = t_cube_diffuse.Slot();
    map.specular.value = t_cube_specular.Slot();
    map.shininess.value = 16;
    s_global.GetStructure(map);

    ViewPos.identifier = Identifier(^^ViewPos);
    s_global.GetUniform(ViewPos);

    LightColor.identifier = Identifier(^^LightColor);
    s_light.GetUniform(LightColor);

    for (int i = 0; i < 4; i++)  {
      plight[i].identifier = Identifier(^^plight);
      plight[i].UpdateNames(i);
      plight[i].diffuse.value = plight[i].specular.value = glm::vec3(1.0f);
      plight[i].ambient.value = glm::vec4(0.0f);
      plight[i].constant.value = 1.0f;
      plight[i].linear.value = 0.007f;
      plight[i].quadratic.value = 0.0032f;
      plight[i].position.value = glm::vec3(-40.0f + (i * 20.0f), 0.0f, 20.0f);
      s_global.GetStructure(plight[i]);
    }

    dlight.identifier = Identifier(^^dlight);
    dlight.UpdateNames();
    dlight.diffuse.value = dlight.specular.value = glm::vec3(0.001f);
    dlight.ambient.value = glm::vec4(0.0f);
    dlight.direction.value = glm::vec3(0.0f, -1.0f, 0.0f);
    s_global.GetStructure(dlight);

    slight.identifier = Identifier(^^slight);
    slight.UpdateNames();
    slight.diffuse.value = slight.specular.value = glm::vec3(1.0f);
    slight.ambient.value = glm::vec4(0.0f);
    slight.constant.value = 1.0f;
    slight.linear.value = 0.007f;
    slight.quadratic.value = 0.0032f;
    slight.cutOff.value = 0.0f;
    slight.cutIn.value = 0.0f;
    slight.position.value = glm::vec3(-9.0f, 0.0f, 0.0f);
    slight.direction.value = glm::vec3(1.0f, 0.0f, 0.0f);
    s_global.GetStructure(slight);
  }

  {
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

  for (int i = 0; i < 200; i++) {
    std::random_device rd{};
    std::mt19937 mt{rd()};
    std::uniform_real_distribution<float> pos(-10.0f, 10.0f);
    Spots.push_back(glm::vec3(pos(mt), pos(mt), pos(mt)));
  }
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Initialize() {
  glfwSwapInterval(0);
  Loading();
  glEnable(GL_DEPTH_TEST); 
  glEnable(GL_MULTISAMPLE);

  Interface.Start(GetWindow());
  Interface.SetDisplay([&]() {
    ImGui::Begin("Multiple Lights");

      ImGui::Text("Each Position");
      for (int i = 0; i < 4; i++) {
        ImGui::SliderFloat3(std::string("Position " + std::to_string(i+1)).c_str(), glm::value_ptr(plight[i].position.value), -50.0f, 50.0f);
        ImGui::SliderFloat3(std::string("Diffuse " + std::to_string(i+1)).c_str(), glm::value_ptr(plight[i].diffuse.value), 0.0f, 1.0f);
        ImGui::SliderFloat3(std::string("Specular " + std::to_string(i+1)).c_str(), glm::value_ptr(plight[i].specular.value), 0.0f, 1.0f);
        ImGui::NewLine();
      }
      
    ImGui::End();

    ImGui::Begin("Light");
      ImGui::Text("Background Color");
      ImGui::ColorEdit3("Background", glm::value_ptr(background_color));
      ImGui::NewLine();

      ImGui::Text("Light Configuration");
      ImGui::ColorEdit3("Diffuse", glm::value_ptr(slight.diffuse.value));
      ImGui::ColorEdit3("Specular", glm::value_ptr(slight.specular.value));
      ImGui::ColorEdit3("Ambient", glm::value_ptr(slight.ambient.value));

      ImGui::NewLine();

      ImGui::Text("Attenuation");
      ImGui::SliderFloat("Constant", &slight.constant.value, 0.0f, 1.0f);
      ImGui::SliderFloat("Linear", &slight.linear.value, 0.0f, 0.05f);
      ImGui::SliderFloat("Quadratic", &slight.quadratic.value, 0.0f, 0.05f);
      
      ImGui::NewLine();

      ImGui::Text("Flashlight");
      static float cutoff;
      ImGui::SliderFloat("Cut Off (degrees)", &cutoff, 0.0f, 1.0f);
      slight.cutOff.value = cutoff;
      ImGui::SliderFloat("Cut In (cossine)", &slight.cutIn.value, 0.0f, cutoff - 0.01f);

      ImGui::NewLine();

      ImGui::Text("Orientation");
      ImGui::DragFloat3("Position", glm::value_ptr(slight.position.value), 0.0f, 1.0f);
      ImGui::DragFloat3("Direction", glm::value_ptr(slight.direction.value), 0.0f, 1.0f);

      if (ImGui::Button("Reset Direction")) {
        slight.direction.value = glm::vec3(0.0f);
      }

      if (ImGui::Button("Light on Head")) {
        lightOnHead = !lightOnHead;
      }
    ImGui::End();

    ImGui::Begin("Objects");
      ImGui::Text("Objects Configuration");
      ImGui::InputInt("How many spots", &count);
      ImGui::InputFloat("Interval", &interval);

      if (ImGui::Button("Generate")) {
        for (int i = 0; i < count; i++) {
          std::random_device rd{};
          std::mt19937 mt{rd()};
          std::uniform_real_distribution<float> pos(-interval, interval);
          Spots.push_back(glm::vec3(pos(mt), pos(mt), pos(mt)));
        }
      }

      if (ImGui::Button("Clear")) {
        Spots.clear();
        Models.clear();
      } 

      ImGui::NewLine();

      if (ImGui::CollapsingHeader("Cube Creator")) {
        ImGui::SliderFloat3("Cube Position", glm::value_ptr(pos), -20.0f, 20.0f);
        ImGui::SliderFloat3("Cube Size", glm::value_ptr(size), 0.0f, 10.0f);
        ImGui::SliderFloat3("Cube Axis", glm::value_ptr(axis), 0.0f, 1.0f);
        ImGui::SliderFloat("Cube Rotation", &rotate, 0.0f, 360.0f);
        if (ImGui::Button("Create ")) {
          glm::mat4 tmp = glm::mat4(1.0f);
          tmp = glm::translate(tmp, pos);
          tmp = glm::rotate(tmp, rotate, axis);
          tmp = glm::scale(tmp, size);
          uc_models.push_back(tmp);
        } 

        if (ImGui::Button("Delete Last ")) {
          if (uc_models.size() > 0) {
            uc_buf = uc_models[uc_models.size()-1];
            uc_models.pop_back();
          }
        }

        if (uc_buf != glm::mat4(1.0f)) {
          if (ImGui::Button("Undo")) {
            uc_models.push_back(uc_buf);
            uc_buf = glm::mat4(1.0f);
          }
        }
      }

      if (ImGui::CollapsingHeader("Sphere Creator")) {
        ImGui::SliderFloat3("Sphere Position", glm::value_ptr(pos), -100.0f, 100.0f);
        ImGui::SliderFloat3("Sphere Size", glm::value_ptr(size), 0.0f, 10.0f);
        ImGui::SliderFloat3("Sphere Axis", glm::value_ptr(axis), 0.0f, 1.0f);
        ImGui::SliderFloat("Sphere Rotation", &rotate, 0.0f, 360.0f);
        if (ImGui::Button("Create")) {
          glm::mat4 tmp = glm::mat4(1.0f);
          tmp = glm::translate(tmp, pos);
          tmp = glm::rotate(tmp, rotate, axis);
          tmp = glm::scale(tmp, size);
          us_models.push_back(tmp);
        } 
        if (ImGui::Button("Delete Last")) {
          if(us_models.size() > 0) {
            us_buf = us_models[us_models.size()-1];
            us_models.pop_back();
          }
        }
        if (us_buf != glm::mat4(1.0f)) {
          if (ImGui::Button("Undo")) {
            us_models.push_back(us_buf);
            us_buf = glm::mat4(1.0f);
          }
        }
      }
    ImGui::End();

    ImGui::Begin("Materials");

      ImGui::SliderFloat("Shininess", &map.shininess.value, 0.0f, 1024.0f);

      ImGui::NewLine();

      diffuse_path.resize(512);
      specular_path.resize(512);
      ImGui::InputText("Diffuse Map", &diffuse_path[0], 512);
      ImGui::InputText("Specular Map", &specular_path[0], 512);

      if (ImGui::Button("Load")) {
        {
          t_cube_diffuse.Destroy();
          GL::Image img(specular_path);
          if (img.log != ERR::SUCCESS) Log::err(img.log);
          t_cube_diffuse.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
          if (t_cube_diffuse.Log() != ERR::SUCCESS) Log::err(t_cube_diffuse.Log());
        }

        {
          t_cube_specular.Destroy();
          GL::Image img(diffuse_path);
          if (img.log != ERR::SUCCESS) Log::err(img.log);
          t_cube_specular.Generate(GL_TEXTURE_2D, GL_TEXTURE1, 0, img);
          if (t_cube_specular.Log() != ERR::SUCCESS) Log::err(t_cube_specular.Log());
        }
    }
      
       
    ImGui::End();

  }, 150, 100, 0, 0);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

void Game::Input(Keyboard& keyboard, Mouse& mouse, float frametime) {
  if (mouse.GetButton(GLFW_MOUSE_BUTTON_RIGHT)) {
    glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    Cam.InCursor(mouse.GetPositionX(), mouse.GetPositionY()); 

    if (keyboard.GetKey(GLFW_KEY_W)) {Cam.InMove(FORWARD, frametime);}
    if (keyboard.GetKey(GLFW_KEY_A)) {Cam.InMove(LEFT, frametime); }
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
  glClearColor(background_color.r, background_color.g, background_color.b, 1.0f);

  Cam.Update(AspectRatio());
  View.value = Cam.GetView();
  Projection.value = Cam.GetProjection();
  Model.value = glm::mat4(1.0f);
  ViewPos.value = Cam.GetPosition(); 

  if (lightOnHead) {
    slight.position.value = Cam.GetPosition();
    slight.direction.value = Cam.GetFront();
  }

  size_t i = 0;
  for (auto& m : Spots) {
    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, m);
    Model.value = glm::rotate(Model.value, (float)(glfwGetTime() * glm::length(m) * 0.25), glm::normalize(m));

    if (i < Models.size()) {
      Models[i] = Model.value;
    } else {
      Models.push_back(Model.value);
    }
    i++;
  } 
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
  Log::err(s_global.SetStructure(map));
  Log::err(s_global.SetStructure(dlight));
  Log::err(s_global.SetStructure(slight));
  for (int i = 0; i < 4; i++)   {
    Log::err(s_global.SetStructure(plight[i]));
  }

  for (auto& m : uc_models) {
    Model.value = m;
    Log::err(s_global.SetUniform(Model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  for (auto& m : Models) {
    Model.value = m;
    Log::err(s_global.SetUniform(Model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }
/*
  for (int i = -49; i < 50; i++) {
    for (int j = -49; j < 50; j++) {
      Model.value = glm::mat4(1.0f);
      Model.value = glm::translate(Model.value, glm::vec3(i, -10.0f, j));
      Log::err(s_global.SetUniform(Model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }
  }
*/
  a_cube.Unbind();

  ///////////////////////////////////////////////////////////////////////


  a_sphere.Bind();
  s_light.Use();
  s_light.SetUniform(Projection);
  s_light.SetUniform(View);

  if (!lightOnHead) {
    LightColor.value = slight.diffuse.value;
    Log::err(s_light.SetUniform(LightColor));
    Model.value = glm::mat4(1.0f);
    Model.value = glm::translate(Model.value, glm::vec3(slight.position.value));
    Log::err(s_light.SetUniform(Model));
    glDrawElements(GL_TRIANGLES, i_sphere.size(), GL_UNSIGNED_INT, &i_sphere[0]);
  } 



  for (int i = 0; i < 4; i++)   {
    LightColor.value = plight[i].diffuse.value;
    Log::err(s_light.SetUniform(LightColor));
    Model.value = glm::translate(glm::mat4(1.0f), plight[i].position.value);
    Model.value = glm::scale(Model.value, glm::vec3(0.25f));
    Log::err(s_light.SetUniform(Model));
    glDrawElements(GL_TRIANGLES, i_sphere.size(), GL_UNSIGNED_INT, &i_sphere[0]);   
  }

  for (auto& m : us_models) {
    Model.value = m;
    Log::err(s_light.SetUniform(Model));
    glDrawElements(GL_TRIANGLES, i_sphere.size(), GL_UNSIGNED_INT, &i_sphere[0]);   
  }

  a_sphere.Unbind();

  Interface.Run();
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
