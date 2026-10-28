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

  void Generate(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data)
  {
    target = texture_target;
    slot = texture_slot;

    glActiveTexture(slot);
    glGenTextures(1, &id);
    glBindTexture(target, id);

    glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_REPEAT);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    if (target == GL_TEXTURE_2D)
    {
      glTexImage2D(target, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(target);
      log = ERR::SUCCESS;
    }
    else if (target == GL_TEXTURE_3D)
    {
      glTexImage3D(target, 0, GL_RGBA, width, height, depth, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
      glGenerateMipmap(target);
      log = ERR::SUCCESS;
    }
    else
    {
      log = ERR::NOT_SUPPORTED_TEXTURE_TARGET;
    }
  }

public:
  int Slot() {
    return (slot - GL_TEXTURE0);
  }

  void Activate()
  {
    glActiveTexture(slot);
  } 

  void Bind()
  {
    glBindTexture(target, id);
  }

  void Unbind()
  {
    glBindTexture(target, 0);
  }

  Texture(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data)
  {
    Generate(texture_target, texture_slot, width, height, depth, data);
  }

  template <IMAGE T>
  Texture(const int &texture_target, const int &texture_slot, const int &depth, T &img)
  {
    Generate(texture_target, texture_slot, img.width, img.height, depth, img.data);
  }

  Texture() {};

  template <IMAGE T>
  void Generate(const int &texture_target, const int &texture_slot, const int &depth, T &img)
  {
    Generate(texture_target, texture_slot, img.width, img.height, depth, img.data);
  }

  ERR Log() { 
    return log; 
  }


  ~Texture()
  {
    if (id != 0) glDeleteTextures(1, &id);
  }
};
} // namespace GL
