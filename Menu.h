
#pragma once
#include "SocialNetwork.h"
#include "FileManager.h"
#include "Analyzer.h"

class Menu {
private:
    SocialNetwork& network;
    FileManager fileManager;

   
    void handleAddUser();
    void handleRemoveUser();
    void handleConnect();
    void handleDisconnect();
    void handleShowFriends();
    void handleShortestPath();
    void handleSuggestFriends();
    void handleCommunities();
    void handleSearch();

public:
    Menu(SocialNetwork& network, const string& filename = "network.txt");

    void run(); 
    void printMainMenu();
};
