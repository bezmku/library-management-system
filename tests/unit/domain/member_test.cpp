#include "library_management/domain/member.h"

#include <iostream>

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void testDefaultMember() {
  library_management::Member member;
  expect(member.getId().empty(), "default ID is empty");
  expect(member.getName().empty(), "default name is empty");
  expect(member.getContact().empty(), "default contact is empty");
}

void testConstructionAndEditing() {
  library_management::Member member("M-1", "Beza Mitiku", "beza@example.com");
  expect(member.getId() == "M-1", "constructor stores ID");
  expect(member.getName() == "Beza Mitiku", "constructor stores name");
  expect(member.getContact() == "beza@example.com",
         "constructor stores contact");

  member.setName("Beza M.");
  member.setContact("beza@university.example");
  expect(member.getId() == "M-1", "editing details preserves ID");
  expect(member.getName() == "Beza M.", "name setter updates the name");
  expect(member.getContact() == "beza@university.example",
         "contact setter updates the contact");
}

} // namespace

int main() {
  testDefaultMember();
  testConstructionAndEditing();

  if (failures != 0) {
    std::cerr << failures << " member test(s) failed\n";
    return 1;
  }
  std::cout << "All member tests passed\n";
  return 0;
}