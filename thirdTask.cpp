//
//  thirdTask.cpp
//  hw3
//
//  Created by user on 01.12.2026.
//

// комментарий ниже навайбкожен, код писала сама!! честно лень расписывать
// извините пожалуйста

// Copy-assignment реализован через copy-and-swap:
// создаётся временная копия, затем объекты обмениваются содержимым.
//
// Move-assignment реализован через move-and-swap:
// создаётся временный объект перемещением из источника,
// затем он обменивается с объектом-получателем.
//
// При move a a объект сохраняет прежнее содержимое:
// самоперемещение проверяется и игнорируется.

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Draft {
public:
  Draft() : data(nullptr), size(0), capacity(0) {};

  ~Draft() { delete[] data; };

  Draft(const Draft &other) {
    size = other.size;
    capacity = other.capacity;

    if (other.data == nullptr) {
      data = nullptr;
    } else {
      data = new char[capacity];

      for (size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
      }
      data[size] = '\0';
    }
  }

  Draft &operator=(const Draft &other) {
    Draft copy{other};
    swap(*this, copy);
    return *this;
  }

  Draft(Draft &&other) noexcept {
    capacity = std::exchange(other.capacity, 0);
    size = std::exchange(other.size, 0);
    data = std::exchange(other.data, nullptr);
  }

  Draft &operator=(Draft &&other) noexcept {
    if (this == &other) {
      return *this;
    }

    Draft temp(std::move(other));
    swap(*this, temp);

    return *this;
  }

  void append(const char *s) {
    if (s == nullptr) {
      throw std::invalid_argument("Null pointer");
    }

    std::string copy(s);
    size_t len = copy.size();

    if (len == 0) {
      return;
    }

    if (size + 1 + len > capacity) {
      size_t new_capacity = capacity;
      if (new_capacity == 0) {
        new_capacity = 1;
      }

      while (size + len + 1 > new_capacity) {
        new_capacity *= 2;
      }

      char *temp = new char[new_capacity];

      for (size_t i = 0; i < size; ++i) {
        temp[i] = data[i];
      }

      for (size_t i = size; i < size + len; ++i) {
        temp[i] = copy[i - size];
      }
      size += len;
      temp[size] = '\0';

      delete[] data;
      data = temp;
      capacity = new_capacity;
    } else {

      for (size_t i = size; i < size + len; ++i) {
        data[i] = copy[i - size];
      }
      size += len;
      data[size] = '\0';
    }
  }

  void append(const std::string &s) { append(s.c_str()); }

  void clear() {
    if (size == 0) {
      return;
    }
    size = 0;
    data[0] = '\0';
  }

  friend std::ostream &operator<<(std::ostream &out, const Draft &d) {
    if (d.size == 0) {
      out << "(empty)";
    } else {
      for (size_t i = 0; i < d.size; ++i) {
        out << d.data[i];
      }
    }
    return out;
  }

  size_t getSize() const { return size; }
  size_t getCapacity() const { return capacity; }

private:
  friend void swap(Draft &a, Draft &b) noexcept {
    std::swap(a.data, b.data);
    std::swap(a.size, b.size);
    std::swap(a.capacity, b.capacity);
  }

  char *data;
  size_t size;
  size_t capacity;
};

void processQueries() {
  std::map<std::string, Draft> drafts;

  for (std::string line; std::getline(std::cin, line);) {

    if (line.empty()) {
      continue;
    }

    std::istringstream iss(line);
    std::string command;

    if (!(iss >> command))
      continue;

    try {

      if (command == "new") {
        std::string name;

        if (!(iss >> name)) {
          throw std::invalid_argument("no name was given");
        }

        if (drafts.find(name) != drafts.end()) {
          drafts[name] = Draft();
        } else {
          drafts[name].clear();
        }

        std::string extra;
        if (iss >> extra) {
          throw std::invalid_argument("extra arguments for new was given");
        }

      } else if (command == "append") {
        std::string name;
        std::string s;

        if (!(iss >> name >> s)) {
          throw std::invalid_argument("invalid argument for append");
        }

        std::string extra;
        if (iss >> extra) {
          throw std::invalid_argument("extra arguments for append was given");
        }

        if (drafts.find(name) != drafts.end()) {
          drafts[name].append(s);
        } else {
          throw std::invalid_argument("draft does not exist");
        }

      } else if (command == "copy") {
        std::string dst;
        std::string src;

        if (!(iss >> dst >> src)) {
          throw std::invalid_argument("invalid argument for copy");
        }

        if (drafts.find(dst) != drafts.end() &&
            drafts.find(src) != drafts.end()) {
          drafts[dst] = drafts[src];
        } else {
          // извините лень расписывать случаи про каждый драфт не существующий
          // пусть юзер сам разбирается
          throw std::invalid_argument("draft does not exist");
        }

        std::string extra;
        if (iss >> extra) {
          throw std::invalid_argument("extra arguments for copy was given");
        }
      } else if (command == "move") {
        std::string dst;
        std::string src;

        if (!(iss >> dst >> src)) {
          throw std::invalid_argument("invalid argument for move");
        }

        if (drafts.find(dst) != drafts.end() &&
            drafts.find(src) != drafts.end()) {
          drafts[dst] = std::move(drafts[src]);
        } else {
          // извините лень расписывать случаи про каждый драфт не существующий
          // пусть юзер сам разбирается
          throw std::invalid_argument("draft does not exist");
        }

        std::string extra;
        if (iss >> extra) {
          throw std::invalid_argument("extra arguments for move was given");
        }

      } else if (command == "show") {
        std::string name;

        if (!(iss >> name)) {
          throw std::invalid_argument("invalid argument for show");
        }

        std::string extra;
        if (iss >> extra) {
          throw std::invalid_argument("extra arguments for show was given");
        }

        if (drafts.find(name) != drafts.end()) {
          std::cout << drafts[name] << '\n';
        } else {
          throw std::invalid_argument("draft does not exist");
        }

      } else if (command == "quit") {
        std::string extra;
        if (iss >> extra) {
          throw std::invalid_argument("extra arguments for quit was given");
        }

        return;
      } else {
        throw std::invalid_argument("invalid command");
      }

    } catch (const std::exception &e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}

int main(int argc, const char *argv[]) {
  processQueries();
  return EXIT_SUCCESS;
}
