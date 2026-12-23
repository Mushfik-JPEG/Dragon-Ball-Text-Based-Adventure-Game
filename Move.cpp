#include <iostream>
#include <vector>
#include "Move.h"
using namespace std;

Move::Move() {
    name = "Unknown";
    damage = 0;
    kiCost = 0;
    type = PHYSICAL;
    effect = NO_EFFECT;
    description = "";
}

Move::Move(string moveName, int moveDamage, int moveKiCost, MoveType moveType, MoveEffect moveEffect, string moveDescription) {
    name = moveName;
    damage = moveDamage;
    kiCost = moveKiCost;
    type = moveType;
    effect = moveEffect;
    description = moveDescription;
}

string Move::getName() const { return name; }
int Move::getDamage() const { return damage; }
int Move::getKiCost() const { return kiCost; }
MoveType Move::getType() const { return type; }
MoveEffect Move::getEffect() const { return effect; }
string Move::getDescription() const { return description; }

// Every move in the game lives in this one list.
// To rebalance a move, change its numbers here.
static vector<Move> buildMoveList() {
    vector<Move> moves;

    // starting techniques
    moves.push_back(Move("Kamehameha", 35, 20, KI_ATTACK, NO_EFFECT, "A basic wave of ki."));
    moves.push_back(Move("Ki Blitz", 20, 10, KI_ATTACK, NO_EFFECT, "A rapid barrage of ki blasts."));
    moves.push_back(Move("Afterimages", 0, 15, UTILITY, DOUBLE_PREDICTION, "Move so fast you leave images behind. Two chances to dodge."));
    moves.push_back(Move("Galick Gun", 40, 25, KI_ATTACK, NO_EFFECT, "A powerful purple beam of ki."));
    moves.push_back(Move("Destructo-Disc", 45, 30, KI_ATTACK, NO_EFFECT, "A razor-sharp disc of ki."));
    moves.push_back(Move("Meteor Smash", 25, 5, PHYSICAL, NO_EFFECT, "A heavy blow followed by acrushing downward strike."));
    moves.push_back(Move("Dragon Combo", 30, 10, PHYSICAL, NO_EFFECT, "A fast chain of punches and kicks."));
    moves.push_back(Move("Kick Rush", 15, 0, PHYSICAL, NO_EFFECT, "A flurry of over-arching kicks."));
    moves.push_back(Move("Solar Flare", 0, 10, UTILITY, STUN, "A white blinding flash."));

    // taught by Gohan
    moves.push_back(Move("Masenko", 30, 15, KI_ATTACK, NO_EFFECT, "A quick ki blast fired from the forehead."));
    moves.push_back(Move("Special Beam Cannon", 55, 30, KI_ATTACK, NO_EFFECT, "A piercing spiral of ki."));

    // taught by Goku
    moves.push_back(Move("Instant Transmission", 0, 30, UTILITY, GUARANTEED_DODGE, "Teleport away. Always dodges the next attack."));
    moves.push_back(Move("Spirit Bomb", 90, 60, KI_ATTACK, NO_EFFECT, "A huge ball of gathered energy."));
    moves.push_back(Move("Super Kamehameha", 60, 35, KI_ATTACK, NO_EFFECT, "A Kamehameha with far more power behind it."));

    // taught by Vegeta
    moves.push_back(Move("Final Flash", 70, 40, KI_ATTACK, NO_EFFECT, "A brilliant, devastating beam."));
    moves.push_back(Move("Barrier", 0, 15, UTILITY, BARRIER, "A shield of ki. Blocking takes much less damage."));
    moves.push_back(Move("Spirit Sword", 45, 20, KI_ATTACK, NO_EFFECT, "A blade of ki."));

    // sold at Capsule Corp
    moves.push_back(Move("Dragon Fist", 75, 45, PHYSICAL, NO_EFFECT, "A dragon of pure ki that bursts through the enemy."));
    moves.push_back(Move("Full Power Kamehameha", 70, 45, KI_ATTACK, NO_EFFECT, "A full force energy wave."));
    moves.push_back(Move("Stardust Breaker", 60, 70, KI_ATTACK, EVIL_BANE, "A forbidden technique. Evil cannot withstand it."));

    return moves;
}

bool moveExists(const string& name) {
    static vector<Move> moves = buildMoveList();
    for (size_t i = 0; i < moves.size(); i++) {
        if (moves[i].getName() == name) {
            return true;
        }
    }
    return false;
}

Move getMove(const string& name) {
    static vector<Move> moves = buildMoveList();
    for (size_t i = 0; i < moves.size(); i++) {
        if (moves[i].getName() == name) {
            return moves[i];
        }
    }
    return Move();   // not found: a harmless "Unknown" move
}

string moveTypeName(MoveType type) {
    if (type == PHYSICAL) return "Physical";
    if (type == KI_ATTACK) return "Ki";
    return "Utility";
}

void displayMove(const Move& move) {
    cout << move.getName() << " [" << moveTypeName(move.getType()) << "]";
    if (move.getType() == UTILITY) {
        cout << " | Ki: " << move.getKiCost();
    } else {
        cout << " | Damage: " << move.getDamage() << " | Ki: " << move.getKiCost();
    }
    cout << "\n   " << move.getDescription() << "\n";
}