#include "SocialNetwork.h"
#include "Menu.h"

int main() {
    SocialNetwork network("My Network");
	Menu menu(network, "network.txt"); // Load data from file
    menu.run();
    return 0;
}
