//
//  Inventory.hpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <iostream>
#include <string>

class InventoryItem {
public:
  InventoryItem(const std::string &id, const std::string &name);

  virtual ~InventoryItem() = default;

  virtual const std::string &inventoryId() const = 0;
  virtual const std::string &name() const = 0;
  virtual std::string describe() const = 0;

protected:
  const std::string &getId() const;
  const std::string &getName() const;

private:
  std::string id_;
  std::string name_;
};

std::ostream &operator<<(std::ostream &out, const InventoryItem &item);
bool operator<(const InventoryItem &left, const InventoryItem &right);

class EnergyConsumer {
public:
  virtual ~EnergyConsumer() = default;

  virtual double dailyEnergy() const = 0;
};

#endif // !INVENTORY_HPP
