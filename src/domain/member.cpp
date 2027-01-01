#include "library_management/domain/member.h"
namespace library_management {
Member::Member() {}
Member::Member(const std::string &id, const std::string &name,
               const std::string &contact)
    : id(id), name(name), contact(contact) {}
const std::string &Member::getId() const { return id; }
const std::string &Member::getName() const { return name; }
const std::string &Member::getContact() const { return contact; }
void Member::setName(const std::string &name) { this->name = name; }
void Member::setContact(const std::string &contact) { this->contact = contact; }
} // namespace library_management
