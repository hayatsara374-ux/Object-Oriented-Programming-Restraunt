#pragma once
#include <iostream>
#include <string>
using namespace std;

//abstract class
class Person {
protected:
    string name;
    int contact;
public:
    Person() : name(""), contact(0) {}
    void setName(const string& n) {
        name = n;
    }
    void setContact(int c) {
        contact = c;
    }
    string getName() const {
        return name;
    }
    int getContact() const {
        return contact;
    }

    virtual void display() const = 0; //pure virtual function
    virtual ~Person() = default;
};