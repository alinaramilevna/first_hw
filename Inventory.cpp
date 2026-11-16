//
//  Inventory.cpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#include "Inventory.hpp"
#include "Errors.hpp"

InventoryItem::InventoryItem(const std::string &id, const std::string &name)
    : id_(id), name_(name) {

  if (id.empty()) {
    throw InvalidArgumentError("inventory id cannot be empty");
  }
}

const std::string &InventoryItem::getId() const { return id_; }

const std::string &InventoryItem::getName() const { return name_; }

std::ostream &operator<<(std::ostream &out, const InventoryItem &item) {
  out << item.inventoryId() << " " << item.name();
  return out;
}

bool operator<(const InventoryItem &left, const InventoryItem &right) {
  return left.inventoryId() < right.inventoryId();
}
