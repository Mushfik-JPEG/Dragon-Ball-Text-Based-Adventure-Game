#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Exploration.h"
#include "Story.h"
using namespace std;

int main() {
    srand(time(0));

    displayIntro();

    Player player("");

    createCharacter(player);
    kameHouseOpening(player);
    locationMenu(player);

    battleSection(player);

    cout << "\nThanks for playing Dragon Ball Z: A New Warrior!\n";

    return 0;
}