//
//  Fleet.hpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#ifndef FLEET_HPP
#define FLEET_HPP

#include "Inventory.hpp"
#include "Registry.hpp"
#include "ServiceCenter.hpp"
#include "Transport.hpp"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

class Fleet {
public:
  Fleet();

  void addItem(std::unique_ptr<InventoryItem> item);
  void addTransport(std::unique_ptr<Transport> transport);

  void list(std::ostream &out);

  void showEnergy(std::ostream &out) const;
  void showAnalytics(std::ostream &out) const;
  void showNoviceTransport(std::ostream &out) const;

  void remove(const std::string &id);

  bool focus(const std::string &id);
  void showFocus(std::ostream &out) const;

private:
  struct FocusHandle {
    InventoryItem *item;
  };

  static constexpr std::size_t cCapacity = 1000;
  static constexpr int cNoviceThreshold = 6;

  Registry<std::unique_ptr<InventoryItem>, cCapacity> items_;

  ServiceCenter serviceCenter_;

  std::vector<std::shared_ptr<FocusHandle>> focusHandles_;
  std::weak_ptr<FocusHandle> focused_;
  bool hasFocused_ = false;

  int findItem(const std::string &id) const;
};

#endif
