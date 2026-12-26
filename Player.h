#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

class Player {
public:
    std::string name;
    std::string race;
    std::string transformation;
    int health;
    int maxHealth;
    int ki;
    int maxKi;
    int powerLevel;
    int zeni;
    int trainingSessions;
    bool gotGohanMoney;
    bool metGoku;
    bool metVegeta;
    bool completedSideQuest;
    bool hasDragonRadar;

    std::string storyPath;
    bool stoppedBuuRebirth;
    bool defeatedBuuEarly;

    std::vector<std::string> techniques;
    std::vector<std::string> inventory;
    std::vector<std::string> equipment;
    std::vector<std::string> equippedMoves;
    std::string superMove;
    std::string equippedItem;

    Player(std::string characterName);
};

#endif
