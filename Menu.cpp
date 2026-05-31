
#include <iostream>
#include "Menu.h"
#include <limits>

using namespace std;

Menu::Menu(SocialNetwork& network, const string& filename)
    : network(network), fileManager(filename) {
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void Menu::printMainMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "       SOCIAL NETWORK ANALYZER          \n";
    cout << "========================================\n";
    cout << "  [1]  Add User                         \n";
    cout << "  [2]  Remove User                      \n";
    cout << "  [3]  Connect Two Users                \n";
    cout << "  [4]  Disconnect Two Users             \n";
    cout << "  [5]  Show All Users                   \n";
    cout << "  [6]  Show Friends of a User           \n";
    cout << "  [7]  Show Full Network                \n";
    cout << "----------------------------------------\n";
    cout << "  [8]  Shortest Path Between 2 Users    \n";
    cout << "  [9]  Friend Suggestions               \n";
    cout << "  [10] Detect Communities               \n";
    cout << "  [11] Influence Rank                   \n";
    cout << "  [12] Search User by Name              \n";
    cout << "----------------------------------------\n";
    cout << "  [13] Save Network                     \n";
    cout << "  [14] Load Network                     \n";
    cout << "  [0]  Exit                             \n";
    cout << "========================================\n";
    cout << "  Choice: ";
}

void Menu::run() {

    fileManager.load(network);

    int choice;
    do {
        printMainMenu();
        cin >> choice;
        clearInput();

        switch (choice) {
        case 1:  handleAddUser();        break;
        case 2:  handleRemoveUser();     break;
        case 3:  handleConnect();        break;
        case 4:  handleDisconnect();     break;
        case 5:  network.showAllUsers(); break;
        case 6:  handleShowFriends();    break;
        case 7:  network.displayGraph(); break;
        case 8:  handleShortestPath();   break;
        case 9:  handleSuggestFriends(); break;
        case 10: handleCommunities();    break;
        case 11: Analyzer::printInfluenceRank(network); break;
        case 12: handleSearch();         break;
        case 13: fileManager.save(network); break;
        case 14: fileManager.load(network); break;
        case 0:
            fileManager.save(network);
            cout << "\nGoodbye! Network saved.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}

void Menu::handleAddUser() {
    string name;
    int age;
    cout << "  Enter name: ";
    getline(cin, name);
    cout << "  Enter age: ";
    cin >> age;
    clearInput();
    int id = network.addPerson(name, age);
    cout << "  User added with ID: " << id << "\n";
}

void Menu::handleRemoveUser() {
    network.showAllUsers();
    int id;
    cout << "  Enter User ID to remove: ";
    cin >> id;
    clearInput();
    network.removeUser(id);
}

void Menu::handleConnect() {
    network.showAllUsers();
    int id1, id2;
    double weight;
    cout << "  Enter first User ID: ";
    cin >> id1;
    cout << "  Enter second User ID: ";
    cin >> id2;
    cout << "  Enter connection strength (0.1 - 1.0): ";
    cin >> weight;
    clearInput();
    network.connect(id1, id2, weight);
}

void Menu::handleDisconnect() {
    network.showAllUsers();
    int id1, id2;
    cout << "  Enter first User ID: ";
    cin >> id1;
    cout << "  Enter second User ID: ";
    cin >> id2;
    clearInput();
    network.disconnect(id1, id2);
}

void Menu::handleShowFriends() {
    network.showAllUsers();
    int id;
    cout << "  Enter User ID: ";
    cin >> id;
    clearInput();
    network.showFriends(id);
}

void Menu::handleShortestPath() {
    network.showAllUsers();
    int id1, id2;
    cout << "  From User ID: ";
    cin >> id1;
    cout << "  To User ID: ";
    cin >> id2;
    clearInput();

    cout << "\n  [Shortest Path - hops]\n  ";
    Analyzer::printPath(network, Analyzer::shortestPath(network, id1, id2));

    cout << "\n  [Shortest Path - weighted (Dijkstra)]\n  ";
    Analyzer::printPath(network, Analyzer::dijkstra(network, id1, id2));
}

void Menu::handleSuggestFriends() {
    network.showAllUsers();
    int id;
    cout << "  Enter User ID: ";
    cin >> id;
    clearInput();

    auto suggestions = Analyzer::suggestFriends(network, id);
    User* u = network.getUser(id);
    if (u) cout << "\n  Suggestions for " << u->getName() << ":\n";

    if (suggestions.empty()) {
        cout << "  No suggestions available.\n";
        return;
    }
    for (auto& [sugId, count] : suggestions) {
        User* sug = network.getUser(sugId);
        if (sug)
            cout << "  - " << sug->getName()
            << " (" << count << " mutual friends)\n";
    }
}

void Menu::handleCommunities() {
    auto communities = Analyzer::detectCommunities(network);
    cout << "\n  Found " << communities.size() << " community/communities:\n";
    int c = 1;
    for (auto& community : communities) {
        cout << "  Community " << c++ << " (" << community.size() << " members): ";
        for (int id : community) {
            User* u = network.getUser(id);
            if (u) cout << u->getName() << " ";
        }
        cout << "\n";
    }
}

void Menu::handleSearch() {
    string name;
    cout << "  Enter name to search: ";
    getline(cin, name);

    bool found = false;
    for (auto& [id, user] : network.getAllUsers()) {
        if (user.getName().find(name) != string::npos) {
            user.display();
            found = true;
        }
    }
    if (!found) cout << "  No user found with name '" << name << "'.\n";
}
