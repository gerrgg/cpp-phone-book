// xmlmanager.cpp
#include "xmlmanager.h"
#include "tinyxml2.h"
#include <iostream>

XmlManager::XmlManager(const std::string& filenameInput)
  : filename(filenameInput) {
  path = "xml/" + filename + ".xml";
}


tinyxml2::XMLElement* XmlManager::createElement(
  tinyxml2::XMLDocument& doc,
  const std::string& key,
  const std::string& value
) {
  tinyxml2::XMLElement* el = doc.NewElement(key.c_str());
  el->SetText(value.c_str());
  return el;
}



void XmlManager::save(const std::vector<Contact>& contacts) {
  tinyxml2::XMLDocument doc;

  tinyxml2::XMLElement* root = doc.NewElement("Phonebook");
  doc.InsertFirstChild(root);

  for (const Contact& contact : contacts) {
    tinyxml2::XMLElement* entry = doc.NewElement("contact");

    entry->InsertEndChild(createElement(doc, "first", contact.getFirstName()));
    entry->InsertEndChild(createElement(doc, "last", contact.getLastName()));
    entry->InsertEndChild(createElement(doc, "phone", contact.getPhone()));
    entry->InsertEndChild(createElement(doc, "email", contact.getEmail()));

    root->InsertEndChild(entry);
  }

  doc.SaveFile(path.c_str());
}

std::string XmlManager::getChildText(const tinyxml2::XMLElement* parent, const char* tagName) {
  if (!parent) return "";

  const tinyxml2::XMLElement* child = parent->FirstChildElement(tagName);
  if (!child || !child->GetText()) return "";

  return child->GetText();
}

std::vector<Contact> XmlManager::load() {
  std::vector<Contact> contacts;
  tinyxml2::XMLDocument doc;

  if (doc.LoadFile(path.c_str()) != tinyxml2::XML_SUCCESS) {
    return contacts;
  }

  tinyxml2::XMLElement* root = doc.FirstChildElement("Phonebook");
  if (!root) {
    return contacts;
  }

  for (tinyxml2::XMLElement* el = root->FirstChildElement("contact");
       el != nullptr;
       el = el->NextSiblingElement("contact")) {

    std::string first = getChildText(el, "first");
    std::string last = getChildText(el, "last");
    std::string phone = getChildText(el, "phone");
    std::string email = getChildText(el, "email");

    contacts.push_back(Contact(first, last, phone, email));
  }

  return contacts;
}


