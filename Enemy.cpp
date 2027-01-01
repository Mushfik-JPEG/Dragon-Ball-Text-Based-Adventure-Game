#include <cstdlib>
#include "Enemy.h"
using namespace std;

Enemy::Enemy(string enemyName, int enemyHealth, int enemyAttack, bool isEvilEnemy,
             int accuracy, int survivalRounds,
             string physical, string ki, string heavy) {
    name = enemyName;
    health = enemyHealth;
    maxHealth = enemyHealth;
    attackPower = enemyAttack;
    evil = isEvilEnemy;
    hintAccuracy = accuracy;
    roundsToSurvive = survivalRounds;
    physicalName = physical;
    kiName = ki;
    heavyName = heavy;

    // standard warnings shared by the goons
    physicalHint = name + " clenches his fists...";
    kiHint = "Ki gathers in " + name + "'s palm...";
    heavyHint = name + " powers up for something big...";
}

void Enemy::setHints(string physical, string ki, string heavy) {
    physicalHint = physical;
    kiHint = ki;
    heavyHint = heavy;
}

string Enemy::getName() const { return name; }
int Enemy::getHealth() const { return health; }
int Enemy::getMaxHealth() const { return maxHealth; }
bool Enemy::isEvil() const { return evil; }
int Enemy::getRoundsToSurvive() const { return roundsToSurvive; }

void Enemy::takeDamage(int amount) {
    health -= amount;
    if (health < 0) {
        health = 0;
    }
}

void Enemy::boost(int amount) {
    health += amount;
    maxHealth += amount;
}

void Enemy::healFull() {
    health = maxHealth;
}

bool Enemy::isDefeated() const {
    return health <= 0;
}

int Enemy::chooseAttack() const {
    return rand() % 3 + 1;
}

string Enemy::getTelegraph(int actualAttack, bool alwaysTrue) const {
    int shown = actualAttack;

    // sometimes the enemy fakes you out and shows a different attack
    if (!alwaysTrue && rand() % 100 >= hintAccuracy) {
        shown = (actualAttack - 1 + (rand() % 2 + 1)) % 3 + 1;
    }

    if (shown == PHYSICAL_ATTACK) return physicalHint;
    if (shown == KI_BLAST_ATTACK) return kiHint;
    return heavyHint;
}

string Enemy::getAttackName(int attackType) const {
    if (attackType == PHYSICAL_ATTACK) return physicalName;
    if (attackType == KI_BLAST_ATTACK) return kiName;
    return heavyName;
}

int Enemy::getDamageFor(int attackType) const {
    if (attackType == HEAVY_ATTACK) {
        return attackPower * 3 / 2;
    }
    return attackPower;
}

// name, health, attack, evil, hint accuracy, rounds to survive, three attacks
Enemy* createEnemy(const string& enemyName) {
    if (enemyName == "Spopovich")
        return new Enemy("Spopovich", 90, 12, true, 85, 0, "Body Slam", "Ki Shot", "Crushing Grip");
    if (enemyName == "Yamu")
        return new Enemy("Yamu", 80, 10, true, 85, 0, "Quick Jab", "Ki Burst", "Diving Kick");
    if (enemyName == "Pui Pui")
        return new Enemy("Pui Pui", 120, 14, true, 80, 0, "Rapid Punches", "Ki Barrage", "Gravity Strike");
    if (enemyName == "Yakon")
        return new Enemy("Yakon", 150, 16, true, 75, 0, "Claw Slash", "Tongue Lash", "Devouring Charge");
    if (enemyName == "Dabura") {
        Enemy* dabura = new Enemy("Dabura", 260, 20, true, 70, 0, "Sword Slash", "Evil Flame", "Stone Spit");
        dabura->setHints("Dabura draws his sword and tightens his grip...",
                         "Dark flames flicker around Dabura's hand...",
                         "Dabura takes a deep breath, and his cheeks swell...");
        return dabura;
    }
    if (enemyName == "Majin Buu") {
        Enemy* buu = new Enemy("Majin Buu", 400, 22, true, 65, 0, "Belly Bounce", "Innocence Cannon", "Angry Explosion");
        buu->setHints("Majin Buu puffs out his belly and giggles...",
                      "Majin Buu's antenna begins to glow pink...",
                      "Steam pours from the holes in Majin Buu's head...");
        return buu;
    }
    if (enemyName == "Super Buu") {
        Enemy* buu = new Enemy("Super Buu", 500, 24, true, 60, 0, "Stretch Punch", "Vanishing Beam", "Human Extinction Attack");
        buu->setHints("Super Buu cracks his knuckles and stretches his arms...",
                      "Super Buu points a single finger at you...",
                      "Super Buu throws his head back as the sky turns pink...");
        return buu;
    }
    if (enemyName == "Buutenks") {
        Enemy* buu = new Enemy("Buutenks", 650, 28, true, 60, 0, "Gotenks Rush", "Galactic Donut", "Super Ghost Attack");
        buu->setHints("Buutenks bounces on his toes, grinning like a child...",
                      "A ring of light spins above Buutenks' finger...",
                      "Buutenks takes a huge breath and puffs out his cheeks...");
        return buu;
    }
    if (enemyName == "Buuhan") {
        Enemy* buu = new Enemy("Buuhan", 800, 28, true, 60, 0, "Crushing Elbow", "Special Beam Cannon", "Planet Buster");
        buu->setHints("Buuhan drops into Gohan's fighting stance...",
                      "Buuhan puts two fingers to his forehead...",
                      "Buuhan raises one hand, and the ground begins to crack...");
        return buu;
    }
    if (enemyName == "Kid Buu") {
        Enemy* buu = new Enemy("Kid Buu", 1000, 32, true, 55, 0, "Wild Rush", "Vanishing Ball", "Planet Burst");
        buu->setHints("Kid Buu beats his chest and shrieks...",
                      "A small pink light forms in Kid Buu's hand...",
                      "Kid Buu raises both arms high, laughing...");
        return buu;
    }
    return nullptr;
}