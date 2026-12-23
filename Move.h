#ifndef MOVE_H
#define MOVE_H

#include <string>

enum MoveType { PHYSICAL, KI_ATTACK, UTILITY };

enum MoveEffect {
    NO_EFFECT,
    DOUBLE_PREDICTION,   // Afterimages: two chances to guess the enemy's attack
    GUARANTEED_DODGE,    // Instant Transmission: always dodges
    BARRIER,             // Barrier: reduces damage when blocking
    STUN,                // Solar Flare: enemy loses its next attack
    EVIL_BANE            // Stardust Breaker: instantly defeats evil enemies
};

class Move {
private:
    std::string name;
    int damage;
    int kiCost;
    MoveType type;
    MoveEffect effect;
    std::string description;

public:
    Move();
    Move(std::string moveName, int moveDamage, int moveKiCost,
         MoveType moveType, MoveEffect moveEffect, std::string moveDescription);

    std::string getName() const;
    int getDamage() const;
    int getKiCost() const;
    MoveType getType() const;
    MoveEffect getEffect() const;
    std::string getDescription() const;
};

bool moveExists(const std::string& name);
Move getMove(const std::string& name);
std::string moveTypeName(MoveType type);
void displayMove(const Move& move);

#endif