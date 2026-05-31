
#include <iostream>
#include "User.h"

User::User() : id(0), name("Unknown"), age(0) {}

User::User(int id, const string& name, int age)
    : id(id), name(name), age(age) {}

int User::getId() const { return id; }
string User::getName() const { return name; }
int User::getAge() const { return age; }

void User::setName(const string& name) { this->name = name; }
void User::setAge(int age) { this->age = age; }

void User::display() const {
    cout << "[User] ID: " << id 
        << " | Name: " << name 
        << " | Age: " << age << "\n";
}

bool User::operator==(const User& other) const {
    return this->id == other.id;
}
