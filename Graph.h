
#pragma once
#include "User.h"
#include "Edge.h"
#include <unordered_map>
#include <vector>


class Graph {
protected:

    unordered_map<int, vector<pair<int, double>>> adjList;
    unordered_map<int, User> users;
    vector<Edge> edges;

public:
    
    void addUser(const User& user);

    void removeUser(int userId);

    void addEdge(int userId1, int userId2, double weight = 1.0);

    void removeEdge(int userId1, int userId2);

    bool areConnected(int userId1, int userId2) const;

    vector<pair<int, double>> getNeighbors(int userId) const;

    User* getUser(int userId);

    bool userExists(int userId) const;

    void displayGraph() const;

    int getUserCount() const;

    const unordered_map<int, User>& getAllUsers() const;

};
