

#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

FileManager::FileManager(const string& filename)
    : filename(filename) {}

string FileManager::getFilename() const { return filename; }

void FileManager::save(SocialNetwork& network) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not save to " << filename << "\n";
        return;
    }

    
    file << "USERS\n";
    for (auto& [id, user] : network.getAllUsers()) {
        file << user.getId() << "," << user.getName() << "," << user.getAge() << "\n";
    }

    
    file << "EDGES\n";
    for (auto& [id, neighbors] : network.getAllUsers()) {
        for (auto& [neighborId, weight] : network.getNeighbors(id)) {
			if (id < neighborId) {// Avoid duplicate edges in undirected graph
                file << id << "," << neighborId << "," << weight << "\n";
            }
        }
    }

    file.close();
    cout << "Network saved to '" << filename << "' successfully .\n"; //
}


void FileManager::load(SocialNetwork& network) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "No saved network found. Starting fresh.\n";
        return;
    }

    string line, section;
    int maxId = 0;

    while (getline(file, line)) {
        if (line == "USERS") { section = "USERS"; continue; }
        if (line == "EDGES") { section = "EDGES"; continue; }
        if (line.empty()) continue;

        stringstream ss(line);
        string token;

        if (section == "USERS") {
            int id, age;
           string name;
            getline(ss, token, ','); id = stoi(token);
            getline(ss, name, ',');
            getline(ss, token, ','); age = stoi(token);
            network.addUser(User(id, name, age));
            if (id > maxId) maxId = id;
        }
        else if (section == "EDGES") {
            int id1, id2;
            double weight;
            getline(ss, token, ','); id1 = stoi(token);
            getline(ss, token, ','); id2 = stoi(token);
            getline(ss, token, ','); weight = stod(token);
            network.addEdge(id1, id2, weight);
        }
    }

    file.close();
    cout << "Network loaded from '" << filename << "' successfully.\n";
}
