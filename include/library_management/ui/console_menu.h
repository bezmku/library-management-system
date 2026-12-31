#ifndef LIBRARY_MANAGEMENT_UI_CONSOLE_MENU_H
#define LIBRARY_MANAGEMENT_UI_CONSOLE_MENU_H

#include "library_management/library.h"

#include <iosfwd>
#include <string>

namespace library_management {

class ConsoleMenu {
private:
  Library &library;
  std::istream &input;
  std::ostream &output;
  std::string statusMessage(OperationStatus status) const;
  void addBook();


  bool readLine(const std::string &prompt, std::string &value);
  bool readInteger(const std::string &prompt, int minimum, int maximum,
                   int &value);
  void showMainMenu() const;

public:
  ConsoleMenu(Library &library, std::istream &input, std::ostream &output);

  // Runs the menu until the user chooses to exit or input ends.
  void run();
};

} // namespace library_management

#endif