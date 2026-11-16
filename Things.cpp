//
//  Things.cpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#include "Things.hpp"
#include "Errors.hpp"

#include <cmath>



Helmet::Helmet(const std::string &id, const std::string &name)
    : InventoryItem(id, name) {}

const std::string &Helmet::inventoryId() const { return getId(); }

const std::string &Helmet::name() const { return getName(); }

std::string Helmet::describe() const { return "Helmet: " + name(); }


Dock::Dock(const std::string &id, const std::string &name, double dailyEnergy)
    : InventoryItem(id, name), dailyEnergy_(dailyEnergy) {
  if (!std::isfinite(dailyEnergy) || dailyEnergy < 0) {
    throw InvalidArgumentError("Daily energy must be non-negative");
  }
}

const std::string &Dock::inventoryId() const { return getId(); }

const std::string &Dock::name() const { return getName(); }

std::string Dock::describe() const { return "Dock: " + name(); }

double Dock::dailyEnergy() const { return dailyEnergy_; }
