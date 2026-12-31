#ifndef ENEMY_H
#define ENEMY_H

#include <string>

// attack types used by the prediction minigame
const int PHYSICAL_ATTACK = 1;
const int KI_BLAST_ATTACK = 2;
const int HEAVY_ATTACK = 3;

class Enemy {
private:
    std::string name;
    int health;
    int maxHealth;
    int attackPower;
    bool evil;              // Stardust Breaker only works on evil enemies
    int hintAccuracy;       // % chance the telegraph tells the truth
    int roundsToSurvive;    // 0 means the player has to defeat this enemy
    std::string physicalName;
    std::string kiName;
    std::string heavyName;
    std::string physicalHint;
    std::string kiHint;
    std::string heavyHint;

public:
    Enemy(std::string enemyName, int enemyHealth, int enemyAttack, bool isEvilEnemy,
          int accuracy, int survivalRounds,
          std::string physical, std::string ki, std::string heavy);

    std::string getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    bool isEvil() const;
    int getRoundsToSurvive() const;

    // bosses use this to replace the standard goon warnings
    void setHints(std::string physical, std::string ki, std::string heavy);

    void takeDamage(int amount);
    void healFull();
    void boost(int amount);      // gives the enemy extra health
    bool isDefeated() const;

    int chooseAttack() const;                       // random 1, 2 or 3
    std::string getTelegraph(int actualAttack, bool alwaysTrue = false) const;
    std::string getAttackName(int attackType) const;
    int getDamageFor(int attackType) const;
};

// Creates an enemy with new. Whoever calls this must delete it.
// Returns nullptr if the name is not in the list.
Enemy* createEnemy(const std::string& enemyName);

#endif