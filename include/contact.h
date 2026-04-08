// contact.h
#ifndef CONTACT_H
#define CONTACT_H

#include <string>

class Contact {
public:
  Contact();
  Contact(const std::string& first,
          const std::string& last,
          const std::string& phone,
          const std::string& email);

  std::string getFirstName() const;
  std::string getLastName() const;
  std::string getPhone() const;
  std::string getEmail() const;

  void setFirstName(const std::string& value);
  void setLastName(const std::string& value);
  void setPhone(const std::string& value);
  void setEmail(const std::string& value);
  void print();

private:
  std::string firstName;
  std::string lastName;
  std::string phone;
  std::string email;
};

#endif