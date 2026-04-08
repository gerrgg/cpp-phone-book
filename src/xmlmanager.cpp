// xmlmanager.cpp
#include "xmlmanager.h"
#include "tinyxml2.h"
#include <iostream>

XmlManager::XmlManager(const std::string& filenameInput) : filename(filenameInput){
  path = "xml/" + filename + ".xml";
  
  // create root
  root = doc.NewElement("Phonebook");
  doc.InsertFirstChild(root);
}


tinyxml2::XMLElement* XmlManager::createElement(const std::string& key,
                                                const std::string& value) {
  tinyxml2::XMLElement* el = doc.NewElement(key.c_str());
  el->SetText(value.c_str());
  return el;
}



void XmlManager::save(const std::vector<Contact>& contacts){
  // loop vector
  for (const Contact& contact : contacts) {
    // new entryqq
    tinyxml2::XMLElement* entry = doc.NewElement("contact");
    entry->InsertEndChild(createElement("first", contact.getFirstName()));
    entry->InsertEndChild(createElement("last", contact.getLastName()));
    entry->InsertEndChild(createElement("phone", contact.getPhone()));
    entry->InsertEndChild(createElement("email", contact.getEmail()));
    root->InsertEndChild(entry);
  }

  // write file
  doc.SaveFile(path.c_str());
}

std::string XmlManager::getChildText(const tinyxml2::XMLElement* parent, const char* tagName) {
  if (!parent) return "";

  const tinyxml2::XMLElement* child = parent->FirstChildElement(tagName);
  if (!child || !child->GetText()) return "";

  return child->GetText();
}

std::vector<Contact> XmlManager::load(){
  std::vector<Contact> contacts;

  doc.LoadFile(path.c_str());
  
  for (tinyxml2::XMLElement* el = root->FirstChildElement("contact");
    el != nullptr;
    el = el->NextSiblingElement("contact")) {

      // read fields from el
      // create object
      std::string first = getChildText(el, "first");
      std::string last = getChildText(el, "last");
      std::string phone = getChildText(el, "phone");
      std::string email = getChildText(el, "email");

      contacts.push_back(Contact(first, last, phone, email));
    }

  return contacts;
}



