#include <iostream>
#include <vector>
#include <filesystem>
#include "contact.h"
#include "xmlmanager.h"

// int testCreate(){
//   std::vector<Contact> contacts{};
//   std::string filename = "default";

//   std::cout << "make contacts..." << std::endl;
//   Contact c("bob", "bast", "555-555-5555", "gtv@aaol.com");
//   Contact co("sally", "ia", "555-555-5555", "qqwwf@zxc.com");
//   Contact con("tim", "neeeli", "555-555-5555", "jhg@qwe.com");

//   std::cout << "push to vector..." << std::endl;
//   contacts.push_back(c);
//   contacts.push_back(co);
//   contacts.push_back(con);

//   std::cout << "create xml file..." << std::endl;
//   XmlManager storage(filename);

//   std::cout << "save xml file..." << std::endl;
//   storage.save(contacts);
// }

// int testLoad(std::string path){
  
// }

int main(){
  std::string path = "xml/default.xml";
  
  XmlManager storage("default");
  std::vector<Contact> contacts = storage.load();

  for (const auto& c : contacts) {
    std::cout << c.getFirstName() << " "
              << c.getLastName() << " | "
              << c.getPhone() << " | "
              << c.getEmail() << "\n";
  }

  Contact con("greg", "base", "555-2222-5555", "aaxx@qwe.com");
  contacts.push_back(con);

  storage.save(contacts);
  

  // std::cout << "load contacts..." << std::endl;
  //  if (std::filesystem::exists(path)) {
  //     std::cout << "File exists!" << std::endl;
  //     testLoad(path);
  // } else {
  //     std::cout << "File does not exist." << std::endl;
  //     testCreate();
  // }


  return 1;
}
