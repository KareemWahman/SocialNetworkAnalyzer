
#include "Graph.h"
#include <iostream>
#include <algorithm>

void Graph::addUser(const User& user) {
    if (userExists(user.getId())) {
        cout << "User ID " << user.getId() << " already exists.\n";
        return;
    }
    users[user.getId()] = user;
    adjList[user.getId()] = {}; 
    cout << "User '" << user.getName() << "' added successfully.\n";
}

void Graph::removeUser(int userId) {
    if (!userExists(userId)) {
        cout << "User ID " << userId << " not found.\n";
        return;
    }

    
    for (auto& [id, neighbors] : adjList) {
        neighbors.erase(
            remove_if(neighbors.begin(), neighbors.end(),
                [userId](const pair<int,double>& p){ return p.first == userId; }),
            neighbors.end()
        );
    }
    adjList.erase(userId);
    users.erase(userId);
    cout << "User ID " << userId << " removed.\n";
}

void Graph::addEdge(int userId1, int userId2, double weight) {
    if (!userExists(userId1) || !userExists(userId2)) {
       cout << "One or both users not found.\n";
        return;
    }
    if (areConnected(userId1, userId2)) {
        cout << "These users are already connected.\n";
        return;
    }
  
    adjList[userId1].push_back({userId2, weight});
    adjList[userId2].push_back({userId1, weight});
    edges.push_back(Edge(userId1, userId2, weight));
    cout << "Connection added between "
         << users[userId1].getName() << " and "
         << users[userId2].getName() << ".\n";
}

void Graph::removeEdge(int userId1, int userId2) {


    auto removeFrom = [](vector<std::pair<int,double>>& vec, int target) {
        vec.erase(
            remove_if(vec.begin(), vec.end(),
                [target](const pair<int,double>& p){ return p.first == target; }),
            vec.end()
        );
    };

    removeFrom(adjList[userId1], userId2);
    removeFrom(adjList[userId2], userId1);
    cout << "Connection removed.\n";
}

bool Graph::areConnected(int userId1, int userId2) const {
    if (adjList.find(userId1) == adjList.end()) return false;
    for (auto& [neighbor, weight] : adjList.at(userId1)) {
        if (neighbor == userId2) return true;
    }
    return false;
}

vector<std::pair<int, double>> Graph::getNeighbors(int userId) const {
    if (adjList.find(userId) == adjList.end()) return {};
    return adjList.at(userId);
}

User* Graph::getUser(int userId) {
    if (!userExists(userId)) return nullptr;
    return &users[userId];
}

bool Graph::userExists(int userId) const {
    return users.find(userId) != users.end();
}

void Graph::displayGraph() const {
    cout << "\n===== Network Graph =====\n";
    for (auto& [id, user] : users) {
        cout << user.getName() << " (ID:" << id << ") --> ";
        for (auto& [neighborId, weight] : adjList.at(id)) {
           cout << users.at(neighborId).getName()
                      << "(" << weight << ") ";
        }
        cout << "\n";
    }
    cout << "=========================\n";
}

int Graph::getUserCount() const {
    return users.size();
}

const unordered_map<int, User>& Graph::getAllUsers() const {
    return users;
}
