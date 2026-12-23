#include <iostream>
#include "Battle.h"
#include "Move.h"
using namespace std;

void battleSection(Player& player) {
    // temporary test output so we can confirm the new Player fields work
    cout << "\n[Battle section placeholder]\n";
    cout << "Health: " << player.health << "/" << player.maxHealth << "\n";
    cout << "Ki: " << player.ki << "/" << player.maxKi << "\n";
    
    cout << "Equipped moves:\n";
    for (size_t i = 0; i < player.equippedMoves.size(); i++) {
        cout << i + 1 << ". ";
        displayMove(getMove(player.equippedMoves[i]));
    }

    for (size_t i = 0; i < player.techniques.size(); i++) {
        if (!moveExists(player.techniques[i])) {
            cout << "WARNING: no move data for " << player.techniques[i] << "\n";
        }
    }
}