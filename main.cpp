//
//  main.cpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#include "Errors.hpp"
#include "Fleet.hpp"
#include "ModelSpec.hpp"
#include "Things.hpp"
#include "Transport.hpp"

#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>

std::shared_ptr<ModelSpec> getModelSpec(const std::string &modelName) {

  static std::map<std::string, std::shared_ptr<ModelSpec>> specs;

  std::map<std::string, std::shared_ptr<ModelSpec>>::iterator it;
  it = specs.find(modelName);

  if (it != specs.end()) {
    return it->second;
  }

  std::shared_ptr<ModelSpec> spec;
  spec = std::make_shared<ModelSpec>(modelName, "unknown");

  specs[modelName] = spec;
  return spec;
}

void checkExtraArguments(std::istringstream &input) {
  std::string extra;

  if (input >> extra) {
    throw InvalidArgumentError("too many command args");
  }
}

void processCommand(const std::string &line, Fleet &fleet) {
  std::istringstream input(line);

  std::string command;
  input >> command;

  if (command.empty()) {
    return;
  }

  if (command == "add") {
    std::string type;
    std::string id;
    std::string name;

    if (!(input >> type >> id >> name)) {
      throw InvalidArgumentError("error: invalid add command");
    }

    if (type == "scooter") {
      double energy;
      int score;

      if (!(input >> energy >> score)) {
        throw InvalidArgumentError("error: invalid scooter args");
      }

      checkExtraArguments(input);

      std::unique_ptr<Scooter> transport(
          new Scooter(id, name, energy, score, getModelSpec(name)));

      fleet.addTransport(std::move(transport));
    } else if (type == "bike") {
      int score;

      if (!(input >> score)) {
        throw InvalidArgumentError("error: invalid bike args");
      }

      checkExtraArguments(input);

      std::unique_ptr<Bike> transport(
          new Bike(id, name, score, getModelSpec(name)));

      fleet.addTransport(std::move(transport));
    } else if (type == "ebike") {
      double energy;
      int score;

      if (!(input >> energy >> score)) {
        throw InvalidArgumentError("error: invalid ebike args");
      }

      checkExtraArguments(input);

      std::unique_ptr<ElectricBike> transport(
          new ElectricBike(id, name, energy, score, getModelSpec(name)));

      fleet.addTransport(std::move(transport));
    } else if (type == "helmet") {
      checkExtraArguments(input);

      fleet.addItem(std::make_unique<Helmet>(id, name));
    } else if (type == "dock") {
      double energy;

      if (!(input >> energy)) {
        throw InvalidArgumentError("error: invalid dock args");
      }

      checkExtraArguments(input);

      fleet.addItem(std::make_unique<Dock>(id, name, energy));
    } else {
      throw InvalidArgumentError("error: unknowm item: " + type);
    }

    std::cout << "item added!!!! OK!!!!\n";
  } else if (command == "energy") {
    checkExtraArguments(input);
    fleet.showEnergy(std::cout);
  } else if (command == "analytics") {
    fleet.showAnalytics(std::cout);
  } else if (command == "novice") {
    checkExtraArguments(input);
    fleet.showNoviceTransport(std::cout);
  } else if (command == "list") {
    checkExtraArguments(input);
    fleet.list(std::cout);
  } else if (command == "focus") {
    std::string id;

    if (!(input >> id)) {
      throw InvalidArgumentError("error: missing item id");
    }
    checkExtraArguments(input);
    if (!fleet.focus(id)) {
      throw FleetError("error: item was not found");
    }

    std::cout << "success\n";
  } else if (command == "show_focus") {
    checkExtraArguments(input);
    fleet.showFocus(std::cout);
  } else if (command == "remove") {
    std::string id;

    if (!(input >> id)) {
      throw InvalidArgumentError("error: missing item ID");
    }
    checkExtraArguments(input);

    fleet.remove(id);
    std::cout << "success\n";
  } else if (command == "quit") {
    checkExtraArguments(input);
    return;
  } else {
    throw InvalidArgumentError("error: unknown command: " + command);
  }
}

int main() {
  Fleet fleet;
  std::string line;

  std::cout << "enter commands; you can type quit to exit\n";

  while (std::getline(std::cin, line)) {
    std::istringstream check(line);
    std::string command;
    check >> command;

    if (command == "quit") {
      break;
    }

    try {
      processCommand(line, fleet);
    } catch (const FleetError &error) {
      std::cout << "error: " << error.what() << '\n';
    } catch (const std::exception &error) {
      std::cout << "unexpected error: " << error.what() << '\n';
    }
  }

  return 0;
}
