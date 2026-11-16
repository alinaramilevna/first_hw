//
//  Things.hpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#ifndef THINGS_HPP
#define THINGS_HPP

#include "Inventory.hpp"

class Helmet : public InventoryItem {
public:
  Helmet(const std::string &id, const std::string &name);

  const std::string &inventoryId() const override;
  const std::string &name() const override;
  std::string describe() const override;
};

class Dock : public InventoryItem, public EnergyConsumer {
public:
  Dock(const std::string &id, const std::string &name, double dailyEnergy);

  const std::string &inventoryId() const override;
  const std::string &name() const override;
  std::string describe() const override;
  double dailyEnergy() const override;

private:
  double dailyEnergy_;
};

#endif // !THINGS_HPP
