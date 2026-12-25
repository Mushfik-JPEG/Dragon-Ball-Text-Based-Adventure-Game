#ifndef BATTLE_H
#define BATTLE_H

#include <string>
#include "Player.h"

// Runs one fight. Returns true if the player wins.
bool battle(Player& player, const std::string& enemyName);

void battleSection(Player& player);

#endif