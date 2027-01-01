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
    moves.push_back(Move("Solar Flare", 0, 20, UTILITY, STUN, "A white blinding flash."));

    // taught by Gohan
    moves.push_back(Move("Masenko", 25, 15, KI_ATTACK, NO_EFFECT, "A quick ki wave fired from the forehead."));
    moves.push_back(Move("Special Beam Cannon", 55, 35, KI_ATTACK, NO_EFFECT, "A spiraling piercing ki beam."));

    // taught by Goku
    moves.push_back(Move("Instant Transmission", 0, 30, UTILITY, GUARANTEED_DODGE, "Teleport away. Always dodges the next attack."));
    moves.push_back(Move("Spirit Bomb", 90, 60, KI_ATTACK, NO_EFFECT, "A huge ball of gathered ki."));
    moves.push_back(Move("Super Kamehameha", 60, 35, KI_ATTACK, NO_EFFECT, "A Kamehameha with far more power behind it."));

    // taught by Vegeta
    moves.push_back(Move("Final Flash", 60, 35, KI_ATTACK, NO_EFFECT, "A electric golden beam of ki."));
    moves.push_back(Move("Barrier", 0, 15, UTILITY, BARRIER, "A shield of ki. Blocking takes much less damage."));
    moves.push_back(Move("Big Bang Attack", 55, 35, KI_ATTACK, NO_EFFECT, "A massive ki blast."));

    // sold at Capsule Corp
    moves.push_back(Move("Dragon Fist", 75, 40, PHYSICAL, NO_EFFECT, "A dragon of golden pure ki that bursts through the enemy."));
    moves.push_back(Move("Full Power Kamehameha", 80, 45, KI_ATTACK, NO_EFFECT, "A Kamehameha that combines a regular and a Super Kamehameha."));
    moves.push_back(Move("Stardust Breaker", 100, 85, KI_ATTACK, EVIL_BANE, "A prismatic ball of rainbow light."));

    // Vegito Moves
    moves.push_back(Move("Final Kamehameha", 100, 50, KI_ATTACK, NO_EFFECT, "A Kamehameha infused with both Goku and Vegeta's ki."));
    moves.push_back(Move("Vegito's Big Bang Attack", 60, 30, KI_ATTACK, NO_EFFECT, "A combined Big Bang Attack with devastating power."));
    moves.push_back(Move("Banshee Blast", 40, 20, KI_ATTACK, NO_EFFECT, "A barrage of ki blasts."));
    moves.push_back(Move("Spirit Sword", 50, 25, PHYSICAL, NO_EFFECT, "A sword of pure ki that strikes with both Goku and Vegeta's power."));

    // Goku & Vegeta's Unqiue Moves
    moves.push_back(Move("True Kamehameha", 80, 50, KI_ATTACK, NO_EFFECT, "A powerful Super Saiyan 3 Kamehameha."));
    moves.push_back(Move("Meteor Impact", 30, 15, PHYSICAL, NO_EFFECT, "Goku's rush attack."));
    moves.push_back(Move("Instant Transmission Crush", 40, 20, PHYSICAL, NO_EFFECT, "A quick teleporting combo."));
    moves.push_back(Move("Infinity Break", 35, 20, PHYSICAL, NO_EFFECT, "Vegeta's rush attack."));
    moves.push_back(Move("Hellzone Grenade", 50, 25, KI_ATTACK, NO_EFFECT, "A barrage of ki blasts that end in an explosion."));
    moves.push_back(Move("Vegeta's Final Flash", 70, 40, KI_ATTACK, NO_EFFECT, "Vegeta's mastered version of the Final Flash."));
    moves.push_back(Move("Vegeta's Big Bang Attack", 60, 30, KI_ATTACK, NO_EFFECT, "Vegeta's mastered version of the Big Bang Attack."));

    return moves;
}


bool isSuperMove(const Move& move) {
    return move.getKiCost() >= SUPER_MOVE_KI_COST;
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
    return Move();   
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
    if (isSuperMove(move)) {
        cout << " (Super Move)";
    }
    cout << "\n   " << move.getDescription() << "\n";
}