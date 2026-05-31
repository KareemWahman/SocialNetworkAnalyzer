
#pragma once
#include "SocialNetwork.h"

class FileManager {

private:

    string filename;

public:

    FileManager(const string& filename = "network.txt");

    
    void save(SocialNetwork& network);

    
    void load(SocialNetwork& network);

    string getFilename() const;
};
