//
//  ModelSpec.hpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#ifndef MODEL_SPEC_HPP
#define MODEL_SPEC_HPP

#include <string>

struct ModelSpec {
  std::string modelName;
  std::string manufacturer;

  ModelSpec(const std::string &modelName, const std::string &manufacturer)
      : modelName(modelName), manufacturer(manufacturer) {}
};

#endif
