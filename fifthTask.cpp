//
//  fifthTask.cpp
//  hw3
//
//  Created by user on 02.12.2026.
//

// комментарий - нейрослоп, извините пожалуйста. остальное не нейрослоп честное
// слово!!!

// Ресурс: принтер, который можно захватить и освободить.
// Расширение: PrinterGuard поддерживает досрочное освобождение ресурса
// с помощью метода release().
// Обычный и аварийный сценарии демонстрируют автоматическое освобождение
// ресурса при уничтожении стража, в том числе при возникновении исключения.

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

class BaseException : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

class ResourceBusyError : public BaseException {
public:
  using BaseException::BaseException;
};

class Printer {
public:
  Printer(std::string name) : name(name), is_busy(false) {};

  void acquire() {
    if (is_busy) {
      throw ResourceBusyError("Printer is already busy");
    }
    is_busy = true;
  }

  void release() { is_busy = false; }

  bool isFree() const { return !is_busy; }

  const std::string &getName() const { return name; }

private:
  bool is_busy;
  std::string name;
};

class PrinterGuard {
public:
  PrinterGuard(Printer &printer) : printer(printer), owns_resource(false) {
    printer.acquire();
    owns_resource = true;
    std::cout << "acquired " << printer.getName() << '\n';
  }

  ~PrinterGuard() noexcept {
    if (owns_resource) {
      printer.release();
      std::cout << "released " << printer.getName() << '\n';
    }
  }

  void use() {
    if (owns_resource) {
      std::cout << "using " << printer.getName() << '\n';
    }
  }

  void release() {
    if (owns_resource) {
      printer.release();
      owns_resource = false;
      std::cout << "released " << printer.getName() << '\n';
    }
  }

  PrinterGuard(const PrinterGuard &) = delete;
  PrinterGuard &operator=(const PrinterGuard &) = delete;

private:
  Printer &printer;
  bool owns_resource;
};

int main(int argc, const char *argv[]) {
  // 1 сценарий - нормальный выход
  Printer printer{"lab-printer"};

  {
    PrinterGuard guard(printer);
    guard.use();
  }

  if (printer.isFree())
    std::cout << "free" << '\n';

  // 2 сценарий - исключение
  try {
    {
      PrinterGuard guard(printer);
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception &e) {
    std::cout << "error: " << e.what() << '\n';
    if (printer.isFree())
      std::cout << "free" << '\n';
  }

  // 3 сценарий - досрочное освобождение ресурса

  {
    PrinterGuard guard(printer);
    guard.use();
    guard.release();

    if (printer.isFree()) {
      std::cout << "free inside scope\n";
    }
  }

  // единственный минус вайб состоит в том, что если будет вызван деструктор
  // самого принтера, то страж будет ссылаться на мусор, а это UB.. но вроде не
  // было задания такую ситуацию фиксить, так что оставлю так (( просто давайте
  // договоримся что принтер существует дольше стража и все

  return EXIT_SUCCESS;
}
