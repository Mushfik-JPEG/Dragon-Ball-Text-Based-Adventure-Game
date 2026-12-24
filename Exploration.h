#ifndef EXPLORATION_H
#define EXPLORATION_H

#include "Player.h"

void displayIntro();
void createCharacter(Player& player);
void displayStatus(Player& player);
void viewTechniques(Player& player);
void showEquippedMoves(const Player& player);
void equipMovesMenu(Player& player);
void training(Player& player);
void highSchool(Player& player);
void gokuHouse(Player& player);
void capsuleCorp(Player& player);
void sideQuest(Player& player);
void kameHouseOpening(Player& player);
void locationMenu(Player& player);
bool readyForTournament(const Player& player);

#endif
