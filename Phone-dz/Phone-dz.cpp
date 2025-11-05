#include "phone.h"

int main() {
    PhoneBook book;
    book.loadAll();

    int choice = 1;
    while (choice != 0) {
        cout << "\n1. Add contact\n2. Show all\n3. Search by name\n4. Delete by name\n5. Save\n0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            char name[100];
            string home, work, mobile, info;
            cout << "Enter name: ";
            cin.getline(name, 100);
            cout << "Enter home phone: ";
            getline(cin, home);
            cout << "Enter work phone: ";
            getline(cin, work);
            cout << "Enter mobile phone: ";
            getline(cin, mobile);
            cout << "Enter additional info: ";
            getline(cin, info);
            Contact c(name, home, work, mobile, info);
            book.addContact(c);
        }
        else if (choice == 2) {
            book.showAll();
        }
        else if (choice == 3) {
            string name;
            cout << "Enter name to search: ";
            getline(cin, name);
            book.searchByName(name);
        }
        else if (choice == 4) {
            string name;
            cout << "Enter name to delete: ";
            getline(cin, name);
            book.deleteByName(name);
        }
        else if (choice == 5) {
            book.saveAll();
            cout << "Saved successfully." << endl;
        }
    }

    book.saveAll();
    cout << "Goodbye!" << endl;
    return 0;
}
