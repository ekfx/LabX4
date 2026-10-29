#pragma once

#include <glad/glad.h>
#include <string>
#include <glm/vec3.hpp>
#include "Utility.hpp"

namespace GL {
template<class T>
struct Uniform {
  std::string identifier;
  GLint       location;
  T           value;
};

template<class T>
struct Constant { // constant location
  GLint location;
  T     value;

  Constant(GLint loc) : location(loc) {}
};

// I will let this with glm, because therent any chance of that be different than vec3 and float.
// Soon I will create a simple concept to require classes that have xyz, xyzw and others.
struct Material {
  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> shininess;

  void UpdateNames() {
    ambient.identifier    = identifier + '.' + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));
    shininess.identifier  = identifier + '.' + std::string(Identifier(^^shininess));
  }
};

struct Light {
  // a practical light only uses color and intensity

  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> position, ambient, diffuse, specular;

  void UpdateNames() {
    position.identifier  = identifier + '.' + std::string(Identifier(^^position));
    ambient.identifier    = identifier + '.' + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));
  }
};

struct LightingMap {
  std::string identifier; // instance identifier
  GL::Uniform<int>        diffuse, specular;  // sampler2D
  GL::Uniform<float>      shininess;

  void UpdateNames() {
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));
    shininess.identifier  = identifier + '.' + std::string(Identifier(^^shininess));
  }};


} // namespace GL
