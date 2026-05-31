

#pragma once
#include "Graph.h"

class SocialNetwork : public Graph {
private:
    string networkName;
    int nextId; 

public:

    SocialNetwork(const string& name = "My Network");

    int addPerson(const string& name, int age);
    void connect(int userId1, int userId2, double weight = 1.0);
    void disconnect(int userId1, int userId2);

    void showUser(int userId);
    void showAllUsers();
    void showFriends(int userId);


    string getName() const;
    void showStats();
};
