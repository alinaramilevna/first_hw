//
//  Transport.hpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#ifndef TRANSPORT_HPP
#define TRANSPORT_HPP

#include "Inventory.hpp"
#include "ModelSpec.hpp"
#include <memory>

class Transport : public InventoryItem {
public:
  Transport(const std::string &id, const std::string &name, int noviceScore,
            std::shared_ptr<ModelSpec> modelSpec = nullptr);

  int noviceScore() const;

  const std::shared_ptr<ModelSpec> &modelSpec() const;

private:
  int noviceScore_;
  std::shared_ptr<ModelSpec> modelSpec_;
};

class Scooter : public Transport, public EnergyConsumer {
public:
  Scooter(const std::string &id, const std::string &name, double dailyEnergy,
          int noviceScore, std::shared_ptr<ModelSpec> modelSpec);

  const std::string &inventoryId() const override;
  const std::string &name() const override;
  std::string describe() const override;
  double dailyEnergy() const override;

private:
  double dailyEnergy_;
};

class Bike : public Transport {
public:
  Bike(const std::string &id, const std::string &name, int noviceScore,
       std::shared_ptr<ModelSpec> modelSpec = nullptr);

  const std::string &inventoryId() const override;
  const std::string &name() const override;
  std::string describe() const override;
};

class ElectricBike : public Transport, public EnergyConsumer {
public:
  ElectricBike(const std::string &id, const std::string &name,
               double dailyEnergy, int noviceScore,
               std::shared_ptr<ModelSpec> modelSpec = nullptr);

  const std::string &inventoryId() const override;
  const std::string &name() const override;
  std::string describe() const override;
  double dailyEnergy() const override;

private:
  double dailyEnergy_;
};

#endif
