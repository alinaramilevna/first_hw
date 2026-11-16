//
//  Transport.cpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#include "Transport.hpp"
#include "Errors.hpp"
#include "ModelSpec.hpp"
#include <cmath>
#include <utility>

Transport::Transport(const std::string &id, const std::string &name,
                     int noviceScore, std::shared_ptr<ModelSpec> modelSpec)
    : InventoryItem(id, name), noviceScore_(noviceScore),
      modelSpec_(modelSpec ? std::move(modelSpec)
                           : std::make_shared<ModelSpec>(name, "Unknown")) {
  if (noviceScore < 1 || noviceScore > 10) {
    throw InvalidArgumentError("novice score must be between 1 and 10");
  }
}

int Transport::noviceScore() const { return noviceScore_; }

const std::shared_ptr<ModelSpec> &Transport::modelSpec() const {
  return modelSpec_;
}



Scooter::Scooter(const std::string &id, const std::string &name,
                 double dailyEnergy, int noviceScore,
                 std::shared_ptr<ModelSpec> modelSpec)
    : Transport(id, name, noviceScore, modelSpec), dailyEnergy_(dailyEnergy) {
  if (!std::isfinite(dailyEnergy) || dailyEnergy < 0) {
    throw InvalidArgumentError("Daily energy must be non-negative");
  }
}

const std::string &Scooter::inventoryId() const { return getId(); }

const std::string &Scooter::name() const { return getName(); }

std::string Scooter::describe() const { return "Scooter: " + name(); }

double Scooter::dailyEnergy() const { return dailyEnergy_; }

//----- велосипед

Bike::Bike(const std::string &id, const std::string &name, int noviceScore,
           std::shared_ptr<ModelSpec> modelSpec)
    : Transport(id, name, noviceScore, modelSpec) {}

const std::string &Bike::inventoryId() const { return getId(); }

const std::string &Bike::name() const { return getName(); }

std::string Bike::describe() const { return "Bike: " + name(); }


ElectricBike::ElectricBike(const std::string &id, const std::string &name,
                           double dailyEnergy, int noviceScore,
                           std::shared_ptr<ModelSpec> modelSpec)
    : Transport(id, name, noviceScore, modelSpec), dailyEnergy_(dailyEnergy) {
  if (!std::isfinite(dailyEnergy) || dailyEnergy < 0) {
    throw InvalidArgumentError("energy must be positive or 0");
  }
}

const std::string &ElectricBike::inventoryId() const { return getId(); }

const std::string &ElectricBike::name() const { return getName(); }

std::string ElectricBike::describe() const {
  return "electric bike: " + name();
}

double ElectricBike::dailyEnergy() const { return dailyEnergy_; }
