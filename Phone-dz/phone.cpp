#include "phone.h"

Contact::Contact() {
    name = nullptr;
}

Contact::Contact(const char* n, const string& home, const string& work,
    const string& mobile, const string& info) {
    int len = 0;
    while (n[len] != '\0') len++;
    name = new char[len + 1];
    for (int i = 0; i <= len; i++) name[i] = n[i];

    homePhone = home;
    workPhone = work;
    mobilePhone = mobile;
    additionalInfo = info;
}

Contact::Contact(const Contact& other) {
    if (other.name) {
        int len = 0;
        while (other.name[len] != '\0') len++;
        name = new char[len + 1];
        for (int i = 0; i <= len; i++) name[i] = other.name[i];
    }
    else name = nullptr;

    homePhone = other.homePhone;
    workPhone = other.workPhone;
    mobilePhone = other.mobilePhone;
    additionalInfo = other.additionalInfo;
}

Contact& Contact::operator=(const Contact& other) {
    if (this != &other) {
        delete[] name;
        if (other.name) {
            int len = 0;
            while (other.name[len] != '\0') len++;
            name = new char[len + 1];
            for (int i = 0; i <= len; i++) name[i] = other.name[i];
        }
        else name = nullptr;

        homePhone = other.homePhone;
        workPhone = other.workPhone;
        mobilePhone = other.mobilePhone;
        additionalInfo = other.additionalInfo;
    }
    return *this;
}

Contact::~Contact() {
    delete[] name;
}

void Contact::show() const {
    cout << "Name: " << name << endl;
    cout << "Home phone: " << homePhone << endl;
    cout << "Work phone: " << workPhone << endl;
    cout << "Mobile phone: " << mobilePhone << endl;
    cout << "Additional info: " << additionalInfo << endl;
    cout << "----------------------------" << endl;
}

void Contact::saveToFile(ofstream& out) const {
    out << name << endl;
    out << homePhone << endl;
    out << workPhone << endl;
    out << mobilePhone << endl;
    out << additionalInfo << endl;
}

void Contact::loadFromFile(ifstream& in) {
    string temp;
    if (!getline(in, temp)) return;

    delete[] name;
    int len = temp.size();
    name = new char[len + 1];
    for (int i = 0; i < len; i++) name[i] = temp[i];
    name[len] = '\0';

    getline(in, homePhone);
    getline(in, workPhone);
    getline(in, mobilePhone);
    getline(in, additionalInfo);
}

PhoneBook::PhoneBook() {
    contacts = nullptr;
    size = 0;
}

PhoneBook::~PhoneBook() {
    delete[] contacts;
}

void PhoneBook::addContact(const Contact& c) {
    Contact* newArr = new Contact[size + 1];
    for (int i = 0; i < size; i++) newArr[i] = contacts[i];
    newArr[size] = c;
    delete[] contacts;
    contacts = newArr;
    size++;
}

void PhoneBook::showAll() const {
    if (size == 0) {
        cout << "Phone book is empty." << endl;
        return;
    }
    for (int i = 0; i < size; i++)
        contacts[i].show();
}

void PhoneBook::searchByName(const string& name) const {
    for (int i = 0; i < size; i++) {
        string temp = contacts[i].getName();
        if (temp == name) {
            contacts[i].show();
            return;
        }
    }
    cout << "Contact not found." << endl;
}

void PhoneBook::deleteByName(const string& name) {
    if (size == 0) return;
    int index = -1;
    for (int i = 0; i < size; i++) {
        string temp = contacts[i].getName();
        if (temp == name) {
            index = i;
            break;
        }
    }
    if (index == -1) return;

    Contact* newArr = new Contact[size - 1];
    int j = 0;
    for (int i = 0; i < size; i++) {
        if (i != index) {
            newArr[j] = contacts[i];
            j++;
        }
    }
    delete[] contacts;
    contacts = newArr;
    size--;
}

void PhoneBook::saveAll() const {
    ofstream out("phonebook.txt");
    out << size << endl;
    for (int i = 0; i < size; i++)
        contacts[i].saveToFile(out);
    out.close();
}

void PhoneBook::loadAll() {
    ifstream in("phonebook.txt");
    if (!in.is_open()) return;

    in >> size;
    in.ignore();
    delete[] contacts;
    contacts = new Contact[size];
    for (int i = 0; i < size; i++)
        contacts[i].loadFromFile(in);
    in.close();
}
