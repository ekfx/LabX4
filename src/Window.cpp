#include "Window.hpp"

void WND::framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
  glViewport(0, 0, width, height);
  WIDTH = static_cast<float>(width);
  HEIGHT = static_cast<float>(height);
  ASPECT_RATIO = static_cast<float>(width) / static_cast<float>(height);
}

void WND::scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
  SCROLL_X_OFFSET = xoffset;
  SCROLL_Y_OFFSET = yoffset;
}

void WND::keyboard_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
  if (action == GLFW_PRESS || action == GLFW_REPEAT)
    KEYS.setBit(key, true);
  else
    KEYS.setBit(key, false);
}

void WND::mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
  if (action == GLFW_PRESS || action == GLFW_REPEAT)
    KEYS.setBit(button, true);
  else
    KEYS.setBit(button, false);
}

int WND::Init() { // created to put hints before window creation
  int stat = glfwInit();
  if (stat == GLFW_TRUE) { // it already call glfwTerminate if went wrong
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPENGL_MAJOR_VERSION);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPENGL_MINOR_VERSION);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
    return stat;
  } else {
    return stat;
  }
}

void WND::Create(const std::string &title, const int &width, const int &height)
{ 
  if (glfwInit() == GLFW_TRUE) {  // checks if the init has been successfull
    PTR = glfwCreateWindow((int)width, (int)height, title.c_str(), nullptr, nullptr);
    WIDTH = width;
    HEIGHT = height;
    ASPECT_RATIO = width / height;
   
    if (PTR == nullptr)
    {
      Log::err(ERR::FAILED_CREATE_WINDOW);
    }
   
    glfwMakeContextCurrent(PTR);
    glfwSetKeyCallback(PTR, keyboard_callback);
    glfwSetMouseButtonCallback(PTR, mouse_button_callback);
    glfwSetFramebufferSizeCallback(PTR, framebuffer_size_callback);
    glfwSetScrollCallback(PTR, scroll_callback);
   
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
      Log::err(ERR::FAILED_LOAD_GL_LOADER);
    }
  } else {
    Log::err(ERR::FAILED_INITIALIZE_WINDOW);
  }
}

void WND::Destroy() { 
  glfwTerminate(); 
}

void WND::Routine()
{
  glfwGetCursorPos(PTR, &CURSOR_X, &CURSOR_Y);
  glfwSwapBuffers(PTR);
  glfwPollEvents();

  if (TIME.Tick(UPDATE_TITLE_INTERVAL))
  {
    glfwSetWindowTitle(PTR, std::string("FPS: " + std::to_string((int)TIME.FPS()) + " | FT: " + std::to_string(TIME.Frametime())).c_str());
  }
  TIME.Run();
  FRAMETIME = TIME.Frametime();
}

void WND::Loop(const std::function<void()> &renderCallback)
{
  while (!glfwWindowShouldClose(PTR))
  {
    renderCallback();
    Routine();
  }
}

void WND::Close() {
  glfwSetWindowShouldClose(PTR, GLFW_TRUE);
}

GLFWwindow *&WND::Get() { return PTR; }
