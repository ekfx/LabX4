#pragma once

#define STB_IMAGE_IMPLEMENTATION
#include <stbi/stb_image.h>
#include <filesystem>
#include <string>
#include "Errors.hpp"

namespace GL
{

struct Image
{
  int width;
  int height;
  int channels;
  unsigned char *data;
  ERR log;

  Image(const std::string &location)
  {
    std::filesystem::path path = location;
    path.make_preferred();
    data = stbi_load(path.string().c_str(), &width, &height, &channels, 4);
  
    if (!data)
    {
      log = ERR::FAILED_TO_LOAD_IMAGE;
    }
    else
    {
      log = ERR::SUCCESS;
    }
  }

  ~Image()
  {
    if (data)
    {
      stbi_image_free(data);
    }
 
  }
};

}; // namespace IMAGE
