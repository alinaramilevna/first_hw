//
//  Fleet.cpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#include "Fleet.hpp"
#include "Errors.hpp"

#include <iostream>
#include <utility>

Fleet::Fleet() = default;

int Fleet::findItem(const std::string &id) const {
  for (std::size_t i = 0; i < items_.size(); ++i) {
    if (items_[i]->inventoryId() == id) {
      return static_cast<int>(i);
    }
  }

  return -1;
}

void Fleet::addItem(std::unique_ptr<InventoryItem> item) {
  if (!item) {
    throw InvalidArgumentError("cant add empty item");
  }

  if (findItem(item->inventoryId()) != -1) {
    throw FleetError("this id already taken by another item");
  }

  std::shared_ptr<FocusHandle> handle(new FocusHandle);
  handle->item = item.get();

  focusHandles_.push_back(handle);

  try {
    items_.add(std::move(item));
  } catch (...) {
    focusHandles_.pop_back();
    throw;
  }
}

void Fleet::addTransport(std::unique_ptr<Transport> transport) {
  if (!transport) {
    throw InvalidArgumentError("cant add an empty transport");
  }

  serviceCenter_.inspect(*transport);

  addItem(std::move(transport));
}

void Fleet::list(std::ostream &out) {
  // Сортируем предметы по ID.
  for (std::size_t i = 0; i < items_.size(); ++i) {
    for (std::size_t j = i + 1; j < items_.size(); ++j) {
      if (*items_[j] < *items_[i]) {
        std::swap(items_[i], items_[j]);
        std::swap(focusHandles_[i], focusHandles_[j]);
      }
    }
  }

  for (std::size_t i = 0; i < items_.size(); ++i) {
    out << *items_[i] << '\n';
  }
}

void Fleet::showEnergy(std::ostream &out) const {
  double totalEnergy = 0;

  for (std::size_t i = 0; i < items_.size(); ++i) {
    const EnergyConsumer *consumer =
        dynamic_cast<const EnergyConsumer *>(items_[i].get());

    if (consumer != nullptr) {
      totalEnergy += consumer->dailyEnergy();
    }
  }

  out << "total daily energy: " << totalEnergy << '\n';
}

// та самая креативная часть
// по команде analitycs будем выводить краткую сводочку - аналитику по парку

void Fleet::showAnalytics(std::ostream &out) const {
  std::size_t transportCount = 0;
  std::size_t energyConsumerCount = 0;
  std::size_t noviceCount = 0;

  double totalEnergy = 0.0;
  double maxEnergy = -1.0;

  const InventoryItem *maxEnergyItem = nullptr;

  for (std::size_t i = 0; i < items_.size(); ++i) {
    const InventoryItem *item = items_[i].get();

    const Transport *transport = dynamic_cast<const Transport *>(item);

    if (transport != nullptr) {
      ++transportCount;

      if (transport->noviceScore() >= cNoviceThreshold) {
        ++noviceCount;
      }
    }

    const EnergyConsumer *consumer = dynamic_cast<const EnergyConsumer *>(item);

    if (consumer != nullptr) {
      ++energyConsumerCount;

      double energy = consumer->dailyEnergy();
      totalEnergy += energy;

      if (energy > maxEnergy) {
        maxEnergy = energy;
        maxEnergyItem = item;
      }
    }
  }

  out << "Fleet analytics:";

  out << "total inventory items: " << items_.size() << '\n';
  out << "transport vehicles: " << transportCount << '\n';
  out << "energy consumers: " << energyConsumerCount << '\n';

  out << "total daily energy consumption: " << totalEnergy << '\n';

  if (energyConsumerCount > 0) {
    out << "average daily energy consumption: "
        << totalEnergy / energyConsumerCount << '\n';
  } else {
    out << "average daily energy consumption: 0\n";
  }

  out << "novice-friendly vehicles: " << noviceCount << '\n';

  if (maxEnergyItem != nullptr) {
    out << "most energy-consuming item: " << *maxEnergyItem << " (" << maxEnergy
        << " kWh/day)\n";
  } else {
    out << "most energy-consuming item: none\n";
  }

  out << "\n";
}

void Fleet::showNoviceTransport(std::ostream &out) const {
  for (std::size_t i = 0; i < items_.size(); ++i) {
    const Transport *transport =
        dynamic_cast<const Transport *>(items_[i].get());

    if (transport != nullptr && transport->noviceScore() >= cNoviceThreshold) {
      out << *transport << '\n';
    }
  }
}

void Fleet::remove(const std::string &id) {
  int index = findItem(id);

  if (index == -1) {
    throw FleetError("item was not found");
  }

  focusHandles_.erase(focusHandles_.begin() + index);
  items_.remove(static_cast<std::size_t>(index));
}

bool Fleet::focus(const std::string &id) {
  int index = findItem(id);

  if (index == -1) {
    return false;
  }

  focused_ = focusHandles_[static_cast<std::size_t>(index)];
  hasFocused_ = true;

  return true;
}

void Fleet::showFocus(std::ostream &out) const {
  if (!hasFocused_) {
    out << "no focused item\n";
    return;
  }

  std::shared_ptr<FocusHandle> handle;
  handle = focused_.lock();

  if (!handle) {
    out << "expired\n";
    return;
  }

  out << *handle->item << '\n';
}
