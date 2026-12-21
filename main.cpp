#include <iostream>
#include "Player.h"
#include "Exploration.h"
using namespace std;

int main() {
    displayIntro();

    Player player("");

    createCharacter(player);
    kameHouseOpening(player);
    locationMenu(player);

    cout << "\nThanks for playing Dragon Ball Z: A New Warrior!\n";
    cout << "Your progress is ready to continue into the battle section.\n";

    return 0;
}
