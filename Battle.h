#ifndef BATTLE_H
#define BATTLE_H

#include <string>
#include <vector>
#include "Player.h"

// special rules for story fights
struct FightRules {
    int enemyHealthChange;                  // negative = weaker, positive = stronger
    int surviveRounds;                      // 0 means the enemy must be defeated
    std::vector<std::string> secretMoves;   // using one of these ends the fight
    std::string secretForm;                 // form needed for the secret ("" = any)
    bool secretUsed;                        // set by battle()

    FightRules() : enemyHealthChange(0), surviveRounds(0), secretUsed(false) {}
};

bool battle(Player& player, const std::string& enemyName, FightRules& rules);

// Runs one fight. Returns true if the player wins.
// enemyHealthChange makes the enemy weaker (negative) or stronger (positive).
bool battle(Player& player, const std::string& enemyName, int enemyHealthChange = 0);

#endif