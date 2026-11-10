#pragma once

#include <fstream>
#include <sstream>
#include <vector>
#include <filesystem>
#include <meta>
#include <glm/vec3.hpp>
#include "Errors.hpp"

inline std::string Load(const std::filesystem::path &path, ERR& log) noexcept
{
  std::ifstream file;

  if (!std::filesystem::exists(path))
  {
    log = ERR::FILE_DONT_EXISTS;
    return "";
  }

  file.open(path);
  if (file.is_open())
  {
    std::stringstream target_t{};
    target_t << file.rdbuf();

    if (target_t.str().empty())
    {
      log = ERR::EMPTY_STRING;
      return "";
    }
    else
    {
      log = ERR::SUCCESS;
      return target_t.str();
    }
  }
  else
  {
    log = ERR::FAILED_OPEN_FILE;
    return "";
  }
  file.close();
}

inline consteval std::string_view Identifier(std::meta::info target) {
  return std::meta::identifier_of(target);
}

template<typename T>
inline unsigned long long FindElement(const std::vector<T>& array, T target, T box) {
    bool has_found = false;
    unsigned long long bot = 0;
    unsigned long long top = array.size()-1;
    unsigned long long guess = top / 2;
    
    while (!has_found) {
        if (array[guess] <= target + box && array[guess] >= target - box) {
            has_found = true;
        } else {
            if (target > array[guess]) {
                bot = guess;
                guess = bot + ((top - bot) / 2) + 1;
            } else {
                top = guess;
                guess = (top / 2);
            }
        }
    }
    return guess;
}


template<typename T>
inline std::vector<unsigned long long> FindNearElements(const std::vector<T>& array, const T& target, const T& box) {
    bool has_found = false;
    unsigned long long bot = 0;
    unsigned long long top = array.size()-1;
    unsigned long long guess = top / 2;
    std::vector<unsigned long long> founds;
    while (!has_found) {
        if (array[guess] <= target + box && array[guess] >= target - box) {
            has_found = true;
            founds.push_back(guess);
            auto midu = guess;
            auto midd = guess;
            
            while (true) {
                midu++;
                if (array[midu] <= target + box && array[midu] >= target - box) {
                    founds.push_back(midu);
                } else {
                    break;
                }
            }
            
            while (true) {
                midd--;
                if (array[midd] <= target + box && array[midd] >= target - box) {
                    founds.push_back(midd);
                } else {
                    break;
                }
            }
        } else {
            if (target > array[guess]) {
                bot = guess;
                guess = bot + ((top - bot) / 2) + 1;
            } else {
                top = guess;
                guess = (top / 2);
            }
        }
    }
    return founds;
}
