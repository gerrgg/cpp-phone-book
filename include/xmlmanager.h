// xmlmanager.h
#ifndef XML_MANAGER_H
#define XML_MANAGER_H

#include <string>
#include <vector>
#include "contact.h"
#include "tinyxml2.h"

class XmlManager{
public:
  XmlManager(const std::string& filename);
  void create();
  void save(const std::vector<Contact>& contacts);
  tinyxml2::XMLElement* createElement(const std::string& key,
                                    const std::string& value);
  std::vector<Contact> load();
  std::string getChildText(const tinyxml2::XMLElement* parent, const char* tagName);

private:
  std::string filename;
  std::string path;
  tinyxml2::XMLDocument doc;
  tinyxml2::XMLElement* root;
};

#endif