#include "Application.hpp"

/////////////////////////////////////////////////////////////////////
/// Callbacks

void CursorPositionCallback(GLFWwindow* wnd, double x, double y) {
  auto* input = static_cast<InputData*>(glfwGetWindowUserPointer(wnd));
  input->mouse_.SetPosition(x, y);
}

void CursorButtonsCallback(GLFWwindow* wnd, int button, int action, int mods) {
  auto* input = static_cast<InputData*>(glfwGetWindowUserPointer(wnd));
  if (action == GLFW_PRESS || action == GLFW_REPEAT) {
    input->mouse_.SetButton(button, true);
  }
  else {
    input->mouse_.SetButton(button, false);
  }
}

void KeyboardCallback(GLFWwindow* wnd, int key, int scancode, int action, int mods) {
  auto* input = static_cast<InputData*>(glfwGetWindowUserPointer(wnd));
  if (action == GLFW_PRESS || action == GLFW_REPEAT) {
    input->keyboard_.SetKey(key, true);
  } else {
    input->keyboard_.SetKey(key, false); 
  }
}

/////////////////////////////////////////////////////////////////////
/// Definitions

Application::Application() {};
Application::~Application() {};

void Application::Start() {
  window_.Initialize(460);
  window_.Create("Janela", 800, 600, nullptr, nullptr);
  glfwSetCursorPosCallback(window_, CursorPositionCallback);
  glfwSetMouseButtonCallback(window_, CursorButtonsCallback);
  glfwSetKeyCallback(window_, KeyboardCallback);
  glfwSetWindowUserPointer(window_, &input_);
}

void Application::Loop() {
  clock_.Run();
  if (clock_.Tick(0.5f)) window_.SetTitle(std::string("FPS: " + std::to_string(clock_.FPS()) + " | MS: " + std::to_string(clock_.Frametime())));
  window_.Refresh();
}

void Application::End() {
    window_.Destroy();
}

void Application::Run() {
  Start();
  Initialize();
  while (!window_.ShouldClose()) {
    Input(input_.keyboard_, input_.mouse_, clock_.Frametime());
    Processing(clock_.Frametime());
    Rendering();

    Loop();

    if (close_all_) {
      break;
    }
  }
  Release();
  End();
}

float Application::AspectRatio() {
  return window_.GetAspect();
}

GLFWwindow* Application::GetWindow() {
  return window_;
}

void Application::Close() {
  close_all_ = true;
}
