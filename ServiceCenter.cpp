//
//  ServiceCenter.cpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#include "ServiceCenter.hpp"
#include "Errors.hpp"

#include <cctype>
#include <string>

void ServiceCenter::inspect(const Transport &transport) const {
  std::string transportName = transport.name();

  for (int i = 0; i < static_cast<int>(transportName.size()); i++) {
    transportName[i] = static_cast<char>(
        std::tolower(static_cast<unsigned char>(transportName[i])));
  }

  if (transportName.find("broken") != std::string::npos) {
    throw InspectionError("transport didnt pass inspection :( VSO PLOHO : " +
                          transport.name());
  }
}
