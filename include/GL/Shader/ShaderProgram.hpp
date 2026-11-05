#pragma once

#include <glad/glad.h>
#include <glm/matrix.hpp>
#include <glm/vec4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <type_traits>
#include <meta>
#include <iostream>

#include "ShaderData.hpp"
#include "Errors.hpp"

template<class T>
concept GPU_DATA = 
    requires(T t) // constant and uniform
    { 
      {t.location}; 
      {t.value}; 
    } || 
    requires(T t) // material
    { 
      {t.identifier}; 
      {t.ambient}; 
      {t.diffuse}; 
      {t.specular}; 
      {t.shininess}; 
    } ||
    requires(T t) // light
    { 
      {t.identifier}; 
      {t.ambient}; 
      {t.diffuse}; 
      {t.specular};
      {t.position};   
      {t.direction}; 
      {t.constant}; 
      {t.linear}; 
      {t.quadratic};
      {t.cutoff};
    } ||
    requires(T t) // LightingMap
    { 
      {t.identifier}; 
      {t.diffuse}; 
      {t.specular};
      {t.shininess}; 
    };

namespace GL {

class Shader {
private:
  GLuint      id;    
  ERR         log;
  std::string infoLog;

public:
  Shader();
  ~Shader();

  void Use() { glUseProgram(id);}

  void Attach(GLuint ids);
  ERR Link();
  void Detach(GLuint ids);

  template<GPU_DATA T>
  ERR SetUniform(const T& data);

  template<GPU_DATA T>
  ERR GetUniform(T& data);

  operator GLuint&() { return id; }

  const std::string& Info() noexcept { return infoLog; }
  const ERR& Error()        noexcept { return log; }

  Shader& operator=(const Shader&) = delete;
  Shader(const Shader&) = delete;
};

Shader::Shader() 
{
  id = glCreateProgram();
}

Shader::~Shader() 
{
  if (id != 0) 
    glDeleteProgram(id);
}

void Shader::Attach(GLuint ids) {
  glAttachShader(id, ids);
}

ERR Shader::Link() {
  glLinkProgram(id);

  int success;
  glGetProgramiv(id, GL_LINK_STATUS, &success);
  if (!success) {
    char ibuffer[2048];
    glGetProgramInfoLog(id, 2048, NULL, ibuffer);
    infoLog = std::string(ibuffer);
    return ERR::SHADER_LINK_ERROR;
  } else {
    return ERR::SUCCESS;
  }
}

void Shader::Detach(GLuint ids) {
  glDetachShader(id, ids);
}

template<GPU_DATA T>
inline ERR Shader::SetUniform(const T& data) {
  if constexpr (std::is_same_v<T, GL::LightingMap>) {
    if (SetUniform(data.diffuse)    != ERR::SUCCESS ||
        SetUniform(data.specular)   != ERR::SUCCESS ||
        SetUniform(data.shininess)  != ERR::SUCCESS) 
    { 
      return ERR::STRUCT_NOT_FOUND_TO_SET; 
    } else {
      return ERR::SUCCESS;
    }  
  } else if constexpr (std::is_same_v<T, GL::Light>) {
    if (SetUniform(data.position)   != ERR::SUCCESS ||
        SetUniform(data.direction)  != ERR::SUCCESS ||
        SetUniform(data.ambient)    != ERR::SUCCESS ||
        SetUniform(data.diffuse)    != ERR::SUCCESS ||
        SetUniform(data.specular)   != ERR::SUCCESS ||
        SetUniform(data.constant)   != ERR::SUCCESS ||
        SetUniform(data.linear)     != ERR::SUCCESS ||
        SetUniform(data.quadratic)  != ERR::SUCCESS ||
        SetUniform(data.cutoff)     != ERR::SUCCESS) 
    { 
      return ERR::STRUCT_NOT_FOUND_TO_SET; 
    } else {
      return ERR::SUCCESS;
    }

  } else if constexpr (std::is_same_v<T, GL::Material>) {
    if (SetUniform(data.ambient)    != ERR::SUCCESS ||
        SetUniform(data.diffuse)    != ERR::SUCCESS ||
        SetUniform(data.specular)   != ERR::SUCCESS ||
        SetUniform(data.shininess)  != ERR::SUCCESS ) 
    { 
      return ERR::STRUCT_NOT_FOUND_TO_SET; 
    } else {
      return ERR::SUCCESS;
    }
  } else {

    if (data.location == -1) {
      return ERR::UNIFORM_NOT_FOUND_TO_SET;
    }
    
    if constexpr (std::is_integral_v<decltype(data.value)>)
    {
      glUniform1i(data.location, data.value);
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_floating_point_v<decltype(data.value)>)
    {
      glUniform1f(data.location, data.value);
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::vec4>)
    {
      glUniform4fv(data.location, 1, glm::value_ptr(data.value));
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::vec3>)
    {
      glUniform3fv(data.location, 1, glm::value_ptr(data.value));
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_same_v< decltype(data.value) ,glm::vec2>)
    {
      glUniform2fv(data.location, 1, glm::value_ptr(data.value));
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::mat4>)
    {
      glUniformMatrix4fv(data.location, 1, GL_FALSE, glm::value_ptr(data.value));
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::mat3>)
    {
      glUniformMatrix3fv(data.location, 1, GL_FALSE, glm::value_ptr(data.value));
      return ERR::SUCCESS;
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::mat2>)
    {
      glUniformMatrix2fv(data.location, 1, GL_FALSE, glm::value_ptr(data.value));
      return ERR::SUCCESS;
    } else {
      return ERR::NOT_SUPPORTED_UNIFORM_TYPE;
    }
  }  
}

template<GPU_DATA T>
inline ERR Shader::GetUniform(T& data) {
  if constexpr (std::is_same_v<T, GL::LightingMap>) {
    if (GetUniform(data.diffuse)    != ERR::SUCCESS ||
        GetUniform(data.specular)   != ERR::SUCCESS ||
        GetUniform(data.shininess)  != ERR::SUCCESS) 
    { 
      return ERR::STRUCT_NOT_FOUND_TO_GET; 
    } else {
      return ERR::SUCCESS;
    }  
  } else if constexpr (std::is_same_v<T, GL::Light>) {
    if (GetUniform(data.position)   != ERR::SUCCESS ||
        GetUniform(data.direction)  != ERR::SUCCESS ||
        GetUniform(data.ambient)    != ERR::SUCCESS ||
        GetUniform(data.diffuse)    != ERR::SUCCESS ||
        GetUniform(data.specular)   != ERR::SUCCESS ||
        GetUniform(data.constant)   != ERR::SUCCESS ||
        GetUniform(data.linear)     != ERR::SUCCESS ||
        GetUniform(data.quadratic)  != ERR::SUCCESS ||
        GetUniform(data.cutoff)     != ERR::SUCCESS) 
    { 
      return ERR::STRUCT_NOT_FOUND_TO_GET; 
    } else {
      return ERR::SUCCESS;
    }  
  } else if constexpr (std::is_same_v<T, GL::Material>) {

    if (GetUniform(data.ambient)    != ERR::SUCCESS ||
        GetUniform(data.diffuse)    != ERR::SUCCESS ||
        GetUniform(data.specular)   != ERR::SUCCESS ||
        GetUniform(data.shininess)  != ERR::SUCCESS ) 
    { 
      return ERR::STRUCT_NOT_FOUND_TO_GET; 
    } else {
      return ERR::SUCCESS;
    }
  } else {

    GLint loc = glGetUniformLocation(id, data.identifier.c_str());
    if (loc == -1) {
      return ERR::UNIFORM_NOT_FOUND_TO_GET;
    } else {
      data.location = loc;
      return ERR::SUCCESS;
    }
  }
}
    
};
