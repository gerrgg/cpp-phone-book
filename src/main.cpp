#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "contact.h"
#include "xmlmanager.h"

int showStartupMenu() {
  int choice = 0;

  while (true) {
    std::cout << "\n=== Phonebook Manager ===\n";
    std::cout << "1. Create new phonebook\n";
    std::cout << "2. Load existing phonebook\n";
    std::cout << "3. Quit\n";
    std::cout << "Choose an option: ";

    std::cin >> choice;

    if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Invalid input. Enter a number.\n";
      continue;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice >= 1 && choice <= 3) {
      return choice;
    }

    std::cout << "Please choose 1, 2, or 3.\n";
  }
}

std::string promptForFilename(const std::string& actionText) {
  std::string filename;

  while (true) {
    std::cout << actionText;
    std::getline(std::cin, filename);

    if (filename.empty()) {
      std::cout << "Filename cannot be empty.\n";
      continue;
    }

    return filename;
  }
}

void listContacts(const std::vector<Contact>& contacts) {
  if (contacts.empty()) {
    std::cout << "No contacts found.\n";
    return;
  }

  for (size_t i = 0; i < contacts.size(); ++i) {
    const Contact& c = contacts[i];

    std::cout << i + 1 << ". "
              << c.getFirstName() << " "
              << c.getLastName() << " | "
              << c.getPhone() << " | "
              << c.getEmail() << "\n";
  }
}

void addContact(std::vector<Contact>& contacts) {
  std::string first;
  std::string last;
  std::string phone;
  std::string email;

  std::cout << "First name: ";
  std::getline(std::cin, first);

  std::cout << "Last name: ";
  std::getline(std::cin, last);

  std::cout << "Phone: ";
  std::getline(std::cin, phone);

  std::cout << "Email: ";
  std::getline(std::cin, email);

  contacts.push_back(Contact(first, last, phone, email));
  std::cout << "Contact added.\n";
}

bool editContact(std::vector<Contact>& contacts) {
  if (contacts.empty()) {
    std::cout << "No contacts to edit.\n";
    return false;
  }

  listContacts(contacts);

  int choice = 0;
  std::cout << "Enter the contact number to edit: ";
  std::cin >> choice;

  if (std::cin.fail()) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input.\n";
    return false;
  }

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  if (choice < 1 || choice > static_cast<int>(contacts.size())) {
    std::cout << "That contact number does not exist.\n";
    return false;
  }

  Contact& current = contacts[choice - 1];

  std::string first;
  std::string last;
  std::string phone;
  std::string email;

  std::cout << "Press enter to keep the current value.\n";

  std::cout << "First name [" << current.getFirstName() << "]: ";
  std::getline(std::cin, first);
  if (first.empty()) first = current.getFirstName();

  std::cout << "Last name [" << current.getLastName() << "]: ";
  std::getline(std::cin, last);
  if (last.empty()) last = current.getLastName();

  std::cout << "Phone [" << current.getPhone() << "]: ";
  std::getline(std::cin, phone);
  if (phone.empty()) phone = current.getPhone();

  std::cout << "Email [" << current.getEmail() << "]: ";
  std::getline(std::cin, email);
  if (email.empty()) email = current.getEmail();

  contacts[choice - 1] = Contact(first, last, phone, email);

  std::cout << "Contact updated.\n";
  return true;
}

bool deleteContact(std::vector<Contact>& contacts) {
  if (contacts.empty()) {
    std::cout << "No contacts to delete.\n";
    return false;
  }

  listContacts(contacts);

  int choice = 0;
  std::cout << "Enter the contact number to delete: ";
  std::cin >> choice;

  if (std::cin.fail()) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input.\n";
    return false;
  }

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  if (choice < 1 || choice > static_cast<int>(contacts.size())) {
    std::cout << "That contact number does not exist.\n";
    return false;
  }

  const Contact& c = contacts[choice - 1];
  std::cout << "Deleted: "
            << c.getFirstName() << " "
            << c.getLastName() << "\n";

  contacts.erase(contacts.begin() + (choice - 1));
  return true;
}

void printMainMenu(const std::string& currentFile, bool dirty) {
  std::cout << "\n=== Phonebook: " << currentFile << ".xml ===\n";
  std::cout << "Unsaved changes: " << (dirty ? "yes" : "no") << "\n";
  std::cout << "1. List contacts\n";
  std::cout << "2. Add contact\n";
  std::cout << "3. Edit contact\n";
  std::cout << "4. Delete contact\n";
  std::cout << "5. Save\n";
  std::cout << "6. Quit\n";
  std::cout << "Choose an option: ";
}

int main() {
  int startupChoice = showStartupMenu();

  std::string currentFile;
  std::vector<Contact> contacts;

  if (startupChoice == 1) {
    currentFile = promptForFilename("Enter a name for the new phonebook: ");

    XmlManager storage(currentFile);
    storage.save(contacts);

    std::cout << "Created " << currentFile << ".xml\n";
  } else if (startupChoice == 2) {
    currentFile = promptForFilename("Enter the file name to load: ");

    XmlManager storage(currentFile);
    contacts = storage.load();

    std::cout << "Loaded " << contacts.size()
              << " contact(s) from " << currentFile << ".xml\n";
  } else {
    std::cout << "Goodbye.\n";
    return 0;
  }

  bool running = true;
  bool dirty = false;

  while (running) {
    int choice = 0;

    printMainMenu(currentFile, dirty);
    std::cin >> choice;

    if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Invalid input. Enter a number.\n";
      continue;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    switch (choice) {
      case 1:
        listContacts(contacts);
        break;

      case 2:
        addContact(contacts);
        dirty = true;
        break;

      case 3:
        if (editContact(contacts)) {
          dirty = true;
        }
        break;

      case 4:
        if (deleteContact(contacts)) {
          dirty = true;
        }
        break;

      case 5: {
        XmlManager storage(currentFile);
        storage.save(contacts);
        dirty = false;
        std::cout << "Saved " << currentFile << ".xml\n";
        break;
      }

      case 6:
        if (dirty) {
          char answer;

          std::cout << "You have unsaved changes. Save before quitting? (y/n): ";
          std::cin >> answer;
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

          if (answer == 'y' || answer == 'Y') {
            XmlManager storage(currentFile);
            storage.save(contacts);
            std::cout << "Saved " << currentFile << ".xml\n";
          }
        }

        running = false;
        break;

      default:
        std::cout << "Please choose 1, 2, 3, 4, 5, or 6.\n";
        break;
    }
  }

  std::cout << "Goodbye.\n";
  return 0;
}