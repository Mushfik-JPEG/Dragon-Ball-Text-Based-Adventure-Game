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
    std::string secretForm;                 // form needed for secretMoves ("" = any)
    std::string anyFormMove;                // ends the fight in any form
    std::string boostedMove;                // this move hits harder...
    std::string boostedForm;                // ...while in this form
    int boostMultiplier;
    bool stopAtHalf;                        // fight ends at half enemy health
    bool enemyHeals;                        // enemy heals fully every turn
    bool trueFirstHint;                     // the first warning never lies
    bool scriptedLoss;                      // player is meant to lose after surviveRounds
    std::string startForm;                  // form the fighter starts in ("" = Base)
    bool noCharge;                          // Ki cannot be charged
    int kiDrain;                            // Ki lost after every turn
    bool endWhenKiLow;                      // phase ends when Ki runs out
    bool endBelowHalf;                      // phase ends below half health
    bool secretUsed;                        // set by battle()

    FightRules() : enemyHealthChange(0), surviveRounds(0), boostMultiplier(1),
                   stopAtHalf(false), enemyHeals(false), trueFirstHint(false),
                   scriptedLoss(false), noCharge(false), kiDrain(0),
                   endWhenKiLow(false), endBelowHalf(false), secretUsed(false) {}
};

bool battle(Player& player, const std::string& enemyName, FightRules& rules);

// A story fight where fighters take turns and the enemy cannot be beaten
// (except by rules.anyFormMove). It ends when the phase's condition is met
// or every fighter is down.
void tagBattle(std::vector<Player*>& team, const std::string& enemyName, FightRules& rules);

// Runs one fight. Returns true if the player wins.
// enemyHealthChange makes the enemy weaker (negative) or stronger (positive).
bool battle(Player& player, const std::string& enemyName, int enemyHealthChange = 0);

#endif