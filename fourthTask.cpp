//
//  fourthTask.cpp
//  hw3
//
//  Created by user on 01.12.2026.
//

// Дополнительная команда: filter_priority p
// Фильтрует запросы по priority (очень нетривиально)

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

class Request {
public:
  Request(int id, int course, int priority)
      : id(id), course(course), priority(priority) {};

  friend std::ostream &operator<<(std::ostream &out, const Request &r) {
    out << r.id << ':' << r.course << ':' << r.priority;
    return out;
  }

  int getId() const { return id; }
  int getCourse() const { return course; }
  int getPriority() const { return priority; }

private:
  int id;
  int course;
  int priority;
};

// класс чтобы узнавать относится ли экземпляр Request к определенному курсу
class IsCourse {
public:
  IsCourse(int course) : course(course) {};

  bool operator()(const Request &request) const {
    return course == request.getCourse();
  }

private:
  int course;
};

class IsPriorityMoreOrEqual {
public:
  IsPriorityMoreOrEqual(int priority) : priority(priority) {};

  bool operator()(const Request &request) const {
    return priority <= request.getPriority();
  }

private:
  int priority;
};

void applyFilter(std::vector<Request> &requests,
                 const std::function<bool(const Request &)> &predicate) {
  auto it = std::remove_if(
      requests.begin(), requests.end(),
      [&predicate](const Request &request) { return !predicate(request); });
  requests.erase(it, requests.end());
}

void processQueries() {
  std::vector<Request> requests;

  for (std::string line; std::getline(std::cin, line);) {

    if (line.empty()) {
      continue;
    }

    std::istringstream iss(line);
    std::string command;

    if (!(iss >> command)) {
      continue;
    }

    try {
      if (command == "filter_course") {
        int c;

        if (!(iss >> c)) {

          throw std::invalid_argument("invalid course");
        }

        IsCourse course{c};
        applyFilter(requests, course);

      } else if (command == "sort_priority") {
        std::sort(requests.begin(), requests.end(),
                  [](const Request &a, const Request &b) {
                    return a.getPriority() > b.getPriority();
                  });
      } else if (command == "print") {
        if (requests.empty()) {
          std::cout << "(empty)" << '\n';
        } else {
          for (const auto &request : requests) {
            std::cout << request << ' ';
          }
          std::cout << '\n';
        }
      } else if (command == "add") {
        int id;
        int course;
        int priority;

        if (!(iss >> id >> course >> priority)) {
          throw std::invalid_argument("invalid request");
        }

        requests.emplace_back(id, course, priority);

      } else if (command == "quit") {
        return;
      } else if (command == "filter_priority") {
        int c;

        if (!(iss >> c)) {
          throw std::invalid_argument("invalid priority");
        }

        IsPriorityMoreOrEqual priority{c};
        applyFilter(requests, priority);

      } else {
        throw std::runtime_error("invalid command");
      }
    } catch (std::exception &e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}

int main(int argc, const char *argv[]) {
  processQueries();
  return EXIT_SUCCESS;
}
