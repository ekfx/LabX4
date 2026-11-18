#pragma once

#include <glad/glad.h>
#include <string>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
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
  Constant() {};
};

// I will let this with glm, because therent any chance of that be different than vec3 and float.
// Soon I will create a simple concept to require classes that have xyz, xyzw and others.
struct Material {
  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> shininess;

  void UpdateNames(int index = -1) {
    ambient.identifier    = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^specular));
    shininess.identifier  = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^shininess));
  }
};

struct Light {
  // a practical light only uses color and intensity

  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> position, direction;  // position or direction
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> constant, linear, quadratic, cutOff, cutIn;

  void UpdateNames(int index = -1) {
    position.identifier   = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^position));
    direction.identifier  = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^direction));
    ambient.identifier    = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^specular));

    constant.identifier   = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^constant));
    linear.identifier     = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^linear));
    quadratic.identifier  = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^quadratic));
    cutOff.identifier     = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^cutOff));
    cutIn.identifier      = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^cutIn));
  }
};

struct LightingMap {
  std::string identifier; // instance identifier
  GL::Uniform<int>        diffuse, specular;  // sampler2D
  GL::Uniform<float>      shininess;

  void UpdateNames(int index = -1) {
    diffuse.identifier    = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^specular));
    shininess.identifier  = identifier + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + std::string(Identifier(^^shininess));
}};

inline std::string NameAttributes(const std::string& name_1, const std::string& name_2, int index) {
  return name_1 + ((index == -1) ? "." : "[" + std::to_string(index) + "].") + name_2;
}


} // namespace GL
