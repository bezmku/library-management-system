#ifndef LIBRARY_MANAGEMENT_DOMAIN_MEMBER_H
#define LIBRARY_MANAGEMENT_DOMAIN_MEMBER_H

#include <string>

namespace library_management {

class Member {
private:
  std::string id;
  std::string name;
  std::string contact;

public:
  Member();
  Member(const std::string &id, const std::string &name,
         const std::string &contact);

  const std::string &getId() const;
  const std::string &getName() const;
  const std::string &getContact() const;

  void setName(const std::string &name);
  void setContact(const std::string &contact);
};

} // namespace library_management

#endif