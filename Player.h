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
    int powerLevel;
    int zeni;
    int trainingSessions;
    bool gotGohanMoney;
    bool metGoku;
    bool metVegeta;
    bool completedSideQuest;
    bool hasDragonRadar;

    std::vector<std::string> techniques;
    std::vector<std::string> inventory;
    std::vector<std::string> equipment;

    Player(std::string characterName);
};

#endif
