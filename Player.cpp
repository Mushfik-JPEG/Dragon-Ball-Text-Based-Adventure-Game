#include "Player.h"
using namespace std;

Player::Player(string characterName) {
        name = characterName;
        race = "Saiyan";
        transformation = "Super Saiyan 1";
        superMove = "";
        equippedItem = "";

        health = 100;
        maxHealth = 100;
        ki = 100;
        maxKi = 100;
        powerLevel = 10000;
        zeni = 100;

        trainingSessions = 0;
        gotGohanMoney = false;
        metGoku = false;
        metVegeta = false;
        completedSideQuest = false;
        hasDragonRadar = false;

        // all of these techiniques from our info doc which we got from dragon ball legends and dokkan.
        techniques.push_back("Kamehameha");
        techniques.push_back("Ki Blitz");
        techniques.push_back("Afterimages");
        techniques.push_back("Galick Gun");
        techniques.push_back("Destructo-Disc");
        techniques.push_back("Meteor Smash");
        techniques.push_back("Dragon Combo");
        techniques.push_back("Kick Rush");
        techniques.push_back("Solar Flare");

        inventory.push_back("Senzu Bean");

        equippedMoves.push_back("Kamehameha");
        equippedMoves.push_back("Ki Blitz");
        equippedMoves.push_back("Afterimages");
        equippedMoves.push_back("Galick Gun");
}
