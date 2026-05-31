
#include <string>
#pragma once

using namespace std;    

class User {
private:
    int id;
    string name;
    int age;

public:
   
    User();
    User(int id, const string& name, int age);

    int getId() const;
    string getName() const;
    int getAge() const;

    void setName(const string& name);
    void setAge(int age);

   
    void display() const;

   
    bool operator==(const User& other) const;

};
