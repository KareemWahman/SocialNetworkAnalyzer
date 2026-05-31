
#include <iostream>
#include "SocialNetwork.h"

SocialNetwork::SocialNetwork(const string& name)
    : networkName(name), nextId(1) {}

int SocialNetwork::addPerson(const string& name, int age) {
    User newUser(nextId, name, age);
    addUser(newUser);
    return nextId++; 
}

void SocialNetwork::connect(int userId1, int userId2, double weight) {
    addEdge(userId1, userId2, weight);
}

void SocialNetwork::disconnect(int userId1, int userId2) {
    removeEdge(userId1, userId2);
}

void SocialNetwork::showUser(int userId) {
    User* user = getUser(userId);
    if (user) user->display();
    else cout << "User not found.\n";
}

void SocialNetwork::showAllUsers() {
    cout << "\n===== All Users in " << networkName << " =====\n";
    for (auto& [id, user] : getAllUsers()) {
        user.display();
    }
    cout << "=====================================\n";
}

void SocialNetwork::showFriends(int userId) {
    User* user = getUser(userId);
    if (!user) { cout << "User not found.\n"; return; }

    cout << "\nFriends of " << user->getName() << ":\n";
    auto neighbors = getNeighbors(userId);
    if (neighbors.empty()) {
        cout << "  No friends yet.\n";
        return;
    }
    for (auto& [neighborId, weight] : neighbors) {
        User* neighbor = getUser(neighborId);
        if (neighbor)
            cout << "  - " << neighbor->getName()
                 << " (strength: " << weight << ")\n";
    }
}

string SocialNetwork::getName() const {
    return networkName;
}

void SocialNetwork::showStats() {
    cout << "\n===== Network Stats =====\n";
    cout << "Network : " << networkName << "\n";
    cout << "Users   : " << getUserCount() << "\n";
    cout << "=========================\n";
}
