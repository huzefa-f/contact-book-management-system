#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

// Structure to store contact information
struct Contact {
    int id;
    string name;
    string phone;
    string email;
    string address;
};

// Class to manage the contact book
class ContactBook {
private:
    vector<Contact> contacts;
    int nextID;
    const string FILENAME = "contacts.txt";
    
public:
    ContactBook() : nextID(1) {
        loadContacts();
    }
    
    ~ContactBook() {
        saveContacts();
    }
    
    // Load contacts from file
    void loadContacts() {
        ifstream file(FILENAME);
        if (!file.is_open()) {
            return; // File doesn't exist yet
        }
        
        Contact c;
        while (file >> c.id) {
            file.ignore(); // Ignore newline after ID
            getline(file, c.name);
            getline(file, c.phone);
            getline(file, c.email);
            getline(file, c.address);
            contacts.push_back(c);
            if (c.id >= nextID) {
                nextID = c.id + 1;
            }
        }
        file.close();
        
        cout << "Loaded " << contacts.size() << " contacts from file.\n";
    }
    
    // Save contacts to file
    void saveContacts() {
        ofstream file(FILENAME);
        if (!file.is_open()) {
            cout << "Error: Could not save contacts!\n";
            return;
        }
        
        for (const auto& c : contacts) {
            file << c.id << "\n"
                 << c.name << "\n"
                 << c.phone << "\n"
                 << c.email << "\n"
                 << c.address << "\n";
        }
        file.close();
    }
    
    // Add a new contact
    void addContact() {
        Contact c;
        c.id = nextID++;
        
        cout << "\n========== ADD NEW CONTACT ==========\n";
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, c.name);
        
        cout << "Enter Phone Number: ";
        getline(cin, c.phone);
        
        cout << "Enter Email: ";
        getline(cin, c.email);
        
        cout << "Enter Address: ";
        getline(cin, c.address);
        
        contacts.push_back(c);
        
        cout << "\n✓ Contact added successfully! (ID: " << c.id << ")\n";
    }
    
    // Display all contacts
    void displayAllContacts() {
        if (contacts.empty()) {
            cout << "\nNo contacts in the phone book.\n";
            return;
        }
        
        cout << "\n" << string(110, '=') << "\n";
        cout << left << setw(6) << "ID"
             << setw(25) << "Name"
             << setw(18) << "Phone"
             << setw(30) << "Email"
             << setw(30) << "Address" << "\n";
        cout << string(110, '=') << "\n";
        
        for (const auto& c : contacts) {
            cout << left << setw(6) << c.id
                 << setw(25) << c.name.substr(0, 23)
                 << setw(18) << c.phone.substr(0, 16)
                 << setw(30) << c.email.substr(0, 28)
                 << setw(30) << c.address.substr(0, 28) << "\n";
        }
        
        cout << string(110, '=') << "\n";
        cout << "Total Contacts: " << contacts.size() << "\n";
    }
    
    // Search contact by name
    void searchByName() {
        if (contacts.empty()) {
            cout << "\nNo contacts available to search.\n";
            return;
        }
        
        string searchName;
        cout << "\nEnter name to search: ";
        cin.ignore();
        getline(cin, searchName);
        
        // Convert to lowercase for case-insensitive search
        transform(searchName.begin(), searchName.end(), searchName.begin(), ::tolower);
        
        bool found = false;
        cout << "\n========== SEARCH RESULTS ==========\n";
        
        for (const auto& c : contacts) {
            string contactName = c.name;
            transform(contactName.begin(), contactName.end(), contactName.begin(), ::tolower);
            
            if (contactName.find(searchName) != string::npos) {
                displayContactDetails(c);
                found = true;
            }
        }
        
        if (!found) {
            cout << "No contacts found with that name.\n";
        }
    }
    
    // Search contact by phone
    void searchByPhone() {
        if (contacts.empty()) {
            cout << "\nNo contacts available to search.\n";
            return;
        }
        
        string searchPhone;
        cout << "\nEnter phone number to search: ";
        cin.ignore();
        getline(cin, searchPhone);
        
        bool found = false;
        cout << "\n========== SEARCH RESULTS ==========\n";
        
        for (const auto& c : contacts) {
            if (c.phone.find(searchPhone) != string::npos) {
                displayContactDetails(c);
                found = true;
            }
        }
        
        if (!found) {
            cout << "No contacts found with that phone number.\n";
        }
    }
    
    // Display single contact details
    void displayContactDetails(const Contact& c) {
        cout << "\n" << string(50, '-') << "\n";
        cout << "ID      : " << c.id << "\n";
        cout << "Name    : " << c.name << "\n";
        cout << "Phone   : " << c.phone << "\n";
        cout << "Email   : " << c.email << "\n";
        cout << "Address : " << c.address << "\n";
        cout << string(50, '-') << "\n";
    }
    
    // Edit/Update contact
    void editContact() {
        if (contacts.empty()) {
            cout << "\nNo contacts available to edit.\n";
            return;
        }
        
        int id;
        cout << "\nEnter Contact ID to edit: ";
        cin >> id;
        
        auto it = find_if(contacts.begin(), contacts.end(),
                         [id](const Contact& c) { return c.id == id; });
        
        if (it == contacts.end()) {
            cout << "\nContact with ID " << id << " not found!\n";
            return;
        }
        
        cout << "\n========== CURRENT CONTACT INFO ==========\n";
        displayContactDetails(*it);
        
        cout << "\n========== ENTER NEW INFORMATION ==========\n";
        cout << "(Press Enter to keep current value)\n\n";
        
        cin.ignore();
        
        string input;
        
        cout << "New Name [" << it->name << "]: ";
        getline(cin, input);
        if (!input.empty()) it->name = input;
        
        cout << "New Phone [" << it->phone << "]: ";
        getline(cin, input);
        if (!input.empty()) it->phone = input;
        
        cout << "New Email [" << it->email << "]: ";
        getline(cin, input);
        if (!input.empty()) it->email = input;
        
        cout << "New Address [" << it->address << "]: ";
        getline(cin, input);
        if (!input.empty()) it->address = input;
        
        cout << "\n✓ Contact updated successfully!\n";
    }
    
    // Delete contact
    void deleteContact() {
        if (contacts.empty()) {
            cout << "\nNo contacts available to delete.\n";
            return;
        }
        
        int id;
        cout << "\nEnter Contact ID to delete: ";
        cin >> id;
        
        auto it = find_if(contacts.begin(), contacts.end(),
                         [id](const Contact& c) { return c.id == id; });
        
        if (it == contacts.end()) {
            cout << "\nContact with ID " << id << " not found!\n";
            return;
        }
        
        cout << "\n========== CONTACT TO DELETE ==========\n";
        displayContactDetails(*it);
        
        char confirm;
        cout << "\nAre you sure you want to delete this contact? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            contacts.erase(it);
            cout << "\n✓ Contact deleted successfully!\n";
        } else {
            cout << "\nDeletion cancelled.\n";
        }
    }
    
    // Sort contacts alphabetically by name
    void sortContacts() {
        if (contacts.empty()) {
            cout << "\nNo contacts to sort.\n";
            return;
        }
        
        sort(contacts.begin(), contacts.end(),
             [](const Contact& a, const Contact& b) {
                 string nameA = a.name;
                 string nameB = b.name;
                 transform(nameA.begin(), nameA.end(), nameA.begin(), ::tolower);
                 transform(nameB.begin(), nameB.end(), nameB.begin(), ::tolower);
                 return nameA < nameB;
             });
        
        cout << "\n✓ Contacts sorted alphabetically by name!\n";
    }
    
    // Count total contacts
    int getTotalContacts() const {
        return contacts.size();
    }
};

// Display main menu
void displayMenu() {
    cout << "\n";
    cout << "===========================================\n";
    cout << "     CONTACT BOOK / PHONE DIRECTORY       \n";
    cout << "===========================================\n";
    cout << "  1. Add New Contact                       \n";
    cout << "  2. Display All Contacts                  \n";
    cout << "  3. Search Contact by Name                \n";
    cout << "  4. Search Contact by Phone               \n";
    cout << "  5. Edit Contact                          \n";
    cout << "  6. Delete Contact                        \n";
    cout << "  7. Sort Contacts (A-Z)                   \n";
    cout << "  8. Show Contact Count                    \n";
    cout << "  0. Exit                                  \n";
    cout << "===========================================\n";
    cout << "Enter your choice: ";
}

int main() {
    ContactBook phoneBook;
    int choice;
    
    cout << "\n";
    cout << "===========================================\n";
    cout << "    Welcome to Contact Book Manager!      \n";
    cout << "===========================================\n";
    
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                phoneBook.addContact();
                break;
            case 2:
                phoneBook.displayAllContacts();
                break;
            case 3:
                phoneBook.searchByName();
                break;
            case 4:
                phoneBook.searchByPhone();
                break;
            case 5:
                phoneBook.editContact();
                break;
            case 6:
                phoneBook.deleteContact();
                break;
            case 7:
                phoneBook.sortContacts();
                break;
            case 8:
                cout << "\nTotal Contacts: " << phoneBook.getTotalContacts() << "\n";
                break;
            case 0:
                cout << "\n===========================================\n";
                cout << "  Saving contacts and exiting...          \n";
                cout << "  Thank you for using Contact Book!       \n";
                cout << "===========================================\n";
                break;
            default:
                cout << "\n✗ Invalid choice! Please try again.\n";
        }
        
        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}