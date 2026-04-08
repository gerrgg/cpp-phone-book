// contact.cpp
#include "contact.h"
#include <iostream>

Contact::Contact() {}

Contact::Contact(const std::string& first,
                 const std::string& last,
                 const std::string& phone,
                 const std::string& email)
  : firstName(first), lastName(last), phone(phone), email(email) {}

std::string Contact::getFirstName() const {
  return firstName;
}

std::string Contact::getLastName() const {
  return lastName;
}

std::string Contact::getPhone() const {
  return phone;
}

std::string Contact::getEmail() const {
  return email;
}

void Contact::setFirstName(const std::string& value) {
  firstName = value;
}

void Contact::setLastName(const std::string& value) {
  lastName = value;
}

void Contact::setPhone(const std::string& value) {
  phone = value;
}

void Contact::setEmail(const std::string& value) {
  email = value;
}

