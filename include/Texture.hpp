#pragma once

#include <glad/glad.h>
#include "Errors.hpp"
#include "Log.hpp"

template <typename T>
concept IMAGE = requires(const T &obj) {
  { obj.width };
  { obj.height };
  { obj.channels };
  { obj.data };
};

namespace GL
{
class Texture
{
private:
  GLuint id;
  int slot;
  int target;
  ERR log;

  void Generate(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data);

public:
  int Slot();

  void Activate();
  void Bind();
  void Unbind();
  void Destroy();

  template <IMAGE T>
  Texture(const int &texture_target, const int &texture_slot, const int &depth, T &img);
  Texture(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data);
  Texture();
  ~Texture();

  template <IMAGE T>
  void Generate(const int &texture_target, const int &texture_slot, const int &depth, T &img);

  ERR Log();
  
};
} // namespace GL
