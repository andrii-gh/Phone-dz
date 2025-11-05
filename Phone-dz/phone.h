#pragma once
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Contact {
    char* name;
    string homePhone;
    string workPhone;
    string mobilePhone;
    string additionalInfo;

public:
    Contact();
    Contact(const char* n, const string& home, const string& work,
        const string& mobile, const string& info);
    Contact(const Contact& other);
    Contact& operator=(const Contact& other);
    ~Contact();

    inline const char* getName() const { return name; }

    void show() const;
    void saveToFile(ofstream& out) const;
    void loadFromFile(ifstream& in);
};

class PhoneBook {
    Contact* contacts;
    int size;

public:
    PhoneBook();
    ~PhoneBook();

    void addContact(const Contact& c);
    void showAll() const;
    void searchByName(const string& name) const;
    void deleteByName(const string& name);
    void saveAll() const;
    void loadAll();
};


