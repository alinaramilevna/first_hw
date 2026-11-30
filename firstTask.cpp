//
//  A.cpp
//  hw3
//
//  Created by user on 30.11.2026.
//

// Своя команда - avg
// Выводит средний балл по всем добавленным && неудаленным лабораторным
// Если на момент запроса в журнале пусто - бросает исключение StateError

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// базовый класс
class BaseException : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

// дети
template <typename Tag> class TypedLabError : public BaseException {
public:
  using BaseException::BaseException;
};

struct ParseTag {};
struct RangeTag {};
struct StateTag {};

using ParseError = TypedLabError<ParseTag>;
using RangeError = TypedLabError<RangeTag>;
using StateError = TypedLabError<StateTag>;

class Laboratory {
public:
  Laboratory(int id, int score) : id(id), score(score) {
    if (score > 10 || score < 0) {
      throw RangeError("score out of range");
    }
  }

  int getId() const { return id; }
  int getScore() const { return score; }

private:
  int id;
  int score;
};

std::ostream &operator<<(std::ostream &out, const Laboratory &l) {
  out << l.getId() << ':' << l.getScore();
  return out;
}

class LaboratoryJournal {
public:
  void add(Laboratory lab) { journal.push_back(lab); }

  void add(int id, int score) { journal.emplace_back(id, score); }

  void undo() {
    if (journal.empty()) {
      throw StateError("nothing to undo");
    }
    journal.pop_back();
  }

  double getAvgScore() {

    if (journal.empty()) {
      throw StateError("journal is empty");
    }

    double s = 0;
    for (auto l : journal) {
      s += static_cast<double>(l.getScore());
    }
    return s / journal.size();
  }

  auto begin() const { return journal.begin(); }
  auto end() const { return journal.end(); }
  bool empty() const { return journal.empty(); }

private:
  std::vector<Laboratory> journal;
};

void processQueries() {
  LaboratoryJournal journal;

  for (std::string line; std::getline(std::cin, line);) {

    if (line.empty()) {
      continue;
    }

    std::istringstream iss(line);
    std::string command;
    // iss >> command;

    if (!(iss >> command))
      continue;

    try {

      if (command == "add") {

        int id;
        int score;

        if (!(iss >> id >> score)) {
          throw ParseError("invalid arguments for add");
        }

        std::string extra;
        if (iss >> extra) {
          throw ParseError("too many arguments for add");
        }

        journal.add(id, score);

      } else if (command == "undo") {

        std::string extra;
        if (iss >> extra) {
          throw ParseError("undo takes no arguments");
        }

        journal.undo();

      } else if (command == "list") {

        std::string extra;
        if (iss >> extra) {
          throw ParseError("list takes no arguments");
        }

        if (journal.empty()) {
          std::cout << "(empty)\n";
        } else {
          for (auto lab : journal) {
            std::cout << lab << ' ';
          }
          std::cout << '\n';
        }
      } else if (command == "avg") {

        std::string extra;
        if (iss >> extra) {
          throw ParseError("avg takes no arguments");
        }

        std::cout << journal.getAvgScore() << '\n';

      } else if (command == "stop") {
        return;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const BaseException &e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
}

int main(int argc, const char *argv[]) {
  processQueries();
  return EXIT_SUCCESS;
}
