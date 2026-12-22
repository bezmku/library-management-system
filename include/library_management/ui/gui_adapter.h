#ifndef LIBRARY_MANAGEMENT_UI_GUI_ADAPTER_H
#define LIBRARY_MANAGEMENT_UI_GUI_ADAPTER_H

#include "library_management/library.h"

namespace library_management {

// Framework-neutral bridge: GUI code talks to the same application facade
// as the console and does not own repositories or service implementations.
class GuiAdapter {
private:
  Library &library;

public:
  explicit GuiAdapter(Library &library);

  Library &application();
};

} // namespace library_management

#endif