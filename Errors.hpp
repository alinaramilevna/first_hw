//
//  Errors.hpp
//  task2c
//
//  Created by user on 10.11.2026.
//
//

#ifndef ERRORS_HPP
#define ERRORS_HPP

#include <stdexcept>

class FleetError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

class InvalidArgumentError : public FleetError {
public:
  using FleetError::FleetError;
};

class InspectionError : public FleetError {
public:
  using FleetError::FleetError;
};

#endif // !ERRORS_HPP
