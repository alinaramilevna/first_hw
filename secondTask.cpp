//
//  secondTask.cpp
//  hw3
//
//  Created by user on 01.12.2026.
//

// concept-requires: сделала проверку, что приходящие в Pair типы
// умеют сравниваться (нужно для поэлементного сравнения оператором == двух пар)
// и выводиться (нужно, очевидно, для вывода)

// свои методы - reversed() - возвращает пару с реверснутыми первым и вторым
// значениями contains(const& T value) проверяет, содержится ли value в этой
// паре (на любой позиции)

#include <concepts>
#include <iostream>
#include <sstream>
#include <string>

class ParseError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

template <typename T>
concept Printable =
    requires(std::ostream &out, const T &value) { out << value; };

template <typename T>
concept Comparable = requires(const T &a, const T &b) {
  { a == b } -> std::convertible_to<bool>;
};

template <typename T, typename V>
  requires(Printable<T> && Printable<V> && Comparable<T> && Comparable<V>)
class Pair {
public:
  T first;
  V second;

  Pair(T first, V second) : first(first), second(second) {}

  bool operator==(const Pair &other) const = default;

  friend std::ostream &operator<<(std::ostream &out, const Pair &p) {
    out << '(' << p.first << ", " << p.second << ')';
    return out;
  }

  Pair<V, T> reversed() const { return Pair<V, T>(second, first); }

  template <typename U> bool contains(const U &value) const {
    bool found = false;

    if constexpr (requires { value == first; }) {
      found = found || (value == first);
    }

    if constexpr (requires { value == second; }) {
      found = found || (value == second);
    }

    return found;
  }
};

void checkExtra(std::istringstream &iss) {
  std::string extra;

  if (iss >> extra) {
    throw ParseError("too many arguments");
  }
}

size_t readIndex(std::istringstream &iss, size_t size) {
  long long index;

  if (!(iss >> index)) {
    throw ParseError("invalid index");
  }

  if (index < 0 || static_cast<size_t>(index) >= size) {
    throw ParseError("index out of range");
  }

  return static_cast<size_t>(index);
}

void processQueries(std::vector<Pair<std::string, int>> &room,
                    std::vector<Pair<int, std::string>> &course) {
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
      if (command == "put") {
        std::string type_of_pair;

        if (!(iss >> type_of_pair)) {
          throw ParseError("no type of pair was typed");
        }

        if (type_of_pair == "room") {
          std::string name;
          int aud;

          if (!(iss >> name >> aud)) {
            throw ParseError("invalid room arguments");
          }

          checkExtra(iss);

          room.emplace_back(name, aud);
        } else if (type_of_pair == "course") {
          int slot;
          std::string title;

          if (!(iss >> slot >> title)) {
            throw ParseError("invalid course arguments");
          }

          checkExtra(iss);

          course.emplace_back(slot, title);
        } else {
          throw ParseError("unknown type of pair");
        }
      }

      else if (command == "print") {
        std::string type_of_pair;

        if (!(iss >> type_of_pair)) {
          throw ParseError("no type of pair was typed");
        }

        checkExtra(iss);

        if (type_of_pair == "room") {
          for (const auto &r : room) {
            std::cout << r << ' ';
          }

          std::cout << '\n';
        } else if (type_of_pair == "course") {
          for (const auto &c : course) {
            std::cout << c << ' ';
          }

          std::cout << '\n';
        } else {
          throw ParseError("unknown type of pair");
        }
      }

      else if (command == "find") {
        std::string type_of_pair;
        std::string name;

        if (!(iss >> type_of_pair >> name)) {
          throw ParseError("invalid find arguments");
        }

        checkExtra(iss);

        if (type_of_pair != "room") {
          throw ParseError("unknown type of pair");
        }

        bool found = false;

        for (const auto &r : room) {
          if (r.first == name) {
            std::cout << r << '\n';
            found = true;
            break;
          }
        }

        if (!found) {
          throw ParseError("pair not found");
        }
      }

      else if (command == "eq") {
        std::string type_of_pair;

        if (!(iss >> type_of_pair)) {
          throw ParseError("no type of pair was typed");
        }

        if (type_of_pair == "room") {
          size_t i = readIndex(iss, room.size());
          size_t j = readIndex(iss, room.size());

          checkExtra(iss);

          if (room[i] == room[j]) {
            std::cout << "equal\n";
          } else {
            std::cout << "not equal\n";
          }
        } else if (type_of_pair == "course") {
          size_t i = readIndex(iss, course.size());
          size_t j = readIndex(iss, course.size());

          checkExtra(iss);

          if (course[i] == course[j]) {
            std::cout << "equal\n";
          } else {
            std::cout << "not equal\n";
          }
        } else {
          throw ParseError("unknown type of pair");
        }
      }

      else if (command == "quit") {
        return;
      }

      else {
        throw ParseError("unknown command");
      }
    } catch (const std::runtime_error &e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}

int main(int argc, const char *argv[]) {
  // журнал с парами студент -> аудитория
  // извините что не классом журнала просто сильно лень делать такое
  std::vector<Pair<std::string, int>> room;
  // журнал с парами пара -> название предмета
  std::vector<Pair<int, std::string>> course;

  processQueries(room, course);

  return EXIT_SUCCESS;
}
