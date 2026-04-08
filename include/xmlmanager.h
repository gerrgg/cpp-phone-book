#ifndef XML_MANAGER_H
#define XML_MANAGER_H

#include <string>
#include <vector>
#include "contact.h"
#include "tinyxml2.h"

class XmlManager {
public:
  XmlManager(const std::string& filename);
  void create();
  void save(const std::vector<Contact>& contacts);
  std::vector<Contact> load();

private:
  std::string filename;
  std::string path;

  tinyxml2::XMLElement* createElement(
    tinyxml2::XMLDocument& doc,
    const std::string& key,
    const std::string& value
  );

  std::string getChildText(
    const tinyxml2::XMLElement* parent,
    const char* tagName
  );
};

#endif