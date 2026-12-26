#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>
#include "Exploration.h"
#include "Player.h"
#include "Move.h"
using namespace std;

const int MAX_EQUIPPED_MOVES = 4;
const int SUPER_MOVE_SLOT = MAX_EQUIPPED_MOVES + 1;

//differing functions 
void displayIntro() {
    cout << "============================================\n";
    cout << "       DRAGON BALL Z: A NEW WARRIOR\n";
    cout << "              MAJIN BUU SAGA\n";
    cout << "============================================\n";
    cout << "A few days before the world tournament.\n\n";
}

void createCharacter(Player& player) {
    cout << "Enter your Saiyan's name: ";
    getline(cin, player.name);

    if (player.name.empty()) {
        player.name = "Saiyan";
    }

    cout << "\nWelcome, " << player.name << "!\n";
    cout << "Race: Saiyan\n";
    cout << "Starting transformation: Super Saiyan 1\n";
    cout << "Starting Power Level: " << player.powerLevel << "\n";
    cout << "Starting Zeni: " << player.zeni << "\n";
    cout << "You already know the techniques listed as owned.\n";
}

// inventory and just players index
void displayStatus(Player& player) {
    cout << "\n============== CHARACTER STATUS ==============\n";
    cout << "Name: " << player.name << "\n";
    cout << "Race: " << player.race << "\n";
    cout << "Transformation: " << player.transformation << "\n";
    cout << "Health: " << player.health << "\n";
    cout << "Power Level: " << player.powerLevel << "\n";
    cout << "Zeni: " << player.zeni << "\n";

    cout << "\nTechniques:\n";
    if (player.techniques.empty()) {
        cout << "None\n";
    } else {
        for (size_t i = 0; i < player.techniques.size(); i++) {
            cout << "- " << player.techniques[i] << "\n";
        }
    }

    cout << "\nInventory:\n";
    if (player.inventory.empty()) {
        cout << "Empty\n";
    } else {
        for (size_t i = 0; i < player.inventory.size(); i++) {
            cout << "- " << player.inventory[i] << "\n";
        }
    }

    cout << "\nEquipment:\n";
    if (player.equipment.empty()) {
        cout << "None\n";
    } else {
        for (size_t i = 0; i < player.equipment.size(); i++) {
            cout << "- " << player.equipment[i];
            if (player.equipment[i] == player.equippedItem) {
                cout << " (equipped)";
            }
            cout << "\n";
        }
    }

    cout << "===============================================\n";
}

static bool isEquipped(const Player& player, const string& techniqueName) {
    if (player.superMove == techniqueName) {
        return true;
    }

    for (size_t i = 0; i < player.equippedMoves.size(); i++) {
        if (player.equippedMoves[i] == techniqueName) {
            return true;
        }
    }
    return false;
}

static bool readNumber(int& value) {
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
        return false;
    }
    return true;
}

static void printMoveLine(const Move& move) {
    cout << move.getName() << " [" << moveTypeName(move.getType()) << "]";
    if (move.getType() != UTILITY) {
        cout << " | Damage: " << move.getDamage();
    }
    cout << " | Ki: " << move.getKiCost();
    if (isSuperMove(move)) {
        cout << " (Super Move)";
    }
    cout << "\n";
}

static void equipHint() {
    cout << "Tip: Open the status menu (option 6) to equip it for battle.\n";
}

void showEquippedMoves(const Player& player) {
    for (int i = 0; i < MAX_EQUIPPED_MOVES; i++) {
        cout << i + 1 << ". ";
        if (i < (int)player.equippedMoves.size()) {
            printMoveLine(getMove(player.equippedMoves[i]));
        } else {
            cout << "(empty)\n";
        }
    }

    cout << SUPER_MOVE_SLOT << ". Super Move (unlocks at turn 3): ";
    if (player.superMove.empty()) {
        cout << "(empty)\n";
    } 
    else {
        printMoveLine(getMove(player.superMove));
    }
}

static void showTechniqueDetails(const Player& player) {
    cout << "\n============== TECHNIQUE DETAILS ==============\n";
    cout << "(* = equipped for battle)\n\n";

    for (size_t i = 0; i < player.techniques.size(); i++) {
        if (isEquipped(player, player.techniques[i])) {
            cout << "* ";
        } else {
            cout << "  ";
        }
        displayMove(getMove(player.techniques[i]));
        cout << "\n";
    }

    cout << "===============================================\n";
}

void equipMovesMenu(Player& player) {
    while (true) {
        cout << "\n============== EQUIP MOVES ==============\n";
        showEquippedMoves(player);
        cout << "\nChoose a slot to change (1-" << SUPER_MOVE_SLOT
             << "), or " << SUPER_MOVE_SLOT + 1 << " to go back.\n";
        cout << "Slot: ";

        int slot;
        if (!readNumber(slot)) {
            if (cin.eof()) return;
            continue;
        }
        if (slot == SUPER_MOVE_SLOT + 1) {
            return;
        }
        if (slot < 1 || slot > SUPER_MOVE_SLOT) {
            cout << "Please choose a valid slot.\n";
            continue;
        }

        // only techniques the player owns, has not equipped, and that fit this slot
        bool superSlot = (slot == SUPER_MOVE_SLOT);
        vector<string> available;
        for (size_t i = 0; i < player.techniques.size(); i++) {
            if (!isEquipped(player, player.techniques[i]) &&
                isSuperMove(getMove(player.techniques[i])) == superSlot) {
                available.push_back(player.techniques[i]);
            }
        }

        if (available.empty()) {
            if (superSlot) {
                cout << "\nYou have no other Super Moves yet. Teachers and the shop can help.\n";
            } else {
                cout << "\nYou have no other techniques to equip.\n";
            }
            continue;
        }

        cout << "\nAvailable techniques:\n";
        for (size_t i = 0; i < available.size(); i++) {
            cout << i + 1 << ". ";
            printMoveLine(getMove(available[i]));
        }
        cout << "0. Cancel\n";
        cout << "Choice: ";

        int pick;
        if (!readNumber(pick)) {
            if (cin.eof()) return;
            continue;
        }
        if (pick == 0) {
            continue;
        }
        if (pick < 1 || pick > (int)available.size()) {
            cout << "Please choose a valid technique.\n";
            continue;
        }

        string chosen = available[pick - 1];
        if (superSlot) {
            player.superMove = chosen;
            cout << "\nEquipped " << chosen << " as your Super Move.\n";
            continue;
        }
        size_t index = slot - 1;
        if (index < player.equippedMoves.size()) {
            player.equippedMoves[index] = chosen;
        } else {
            player.equippedMoves.push_back(chosen);
            index = player.equippedMoves.size() - 1;
        }
        cout << "\nEquipped " << chosen << " in slot " << index + 1 << ".\n";
    }
}

static void equipmentMenu(Player& player) {
    while (true) {
        cout << "\n============== EQUIPMENT ==============\n";
        cout << "Equipment slot: "
             << (player.equippedItem.empty() ? "(empty)" : player.equippedItem) << "\n\n";
        cout << "1. Equip item\n";
        cout << "2. Remove item\n";
        cout << "3. Back\n";
        cout << "Choice: ";

        int choice;
        if (!readNumber(choice)) {
            if (cin.eof()) return;
            continue;
        }

        if (choice == 1) {
            if (player.equipment.empty()) {
                cout << "\nYou don't own any equipment yet. Try Capsule Corp.\n";
                continue;
            }
            for (size_t i = 0; i < player.equipment.size(); i++) {
                cout << i + 1 << ". " << player.equipment[i] << "\n";
            }
            cout << "0. Cancel\nChoice: ";

            int pick;
            if (readNumber(pick) && pick >= 1 && pick <= (int)player.equipment.size()) {
                player.equippedItem = player.equipment[pick - 1];
                cout << "\nYou equipped the " << player.equippedItem << ".\n";
            }
        } else if (choice == 2) {
            player.equippedItem = "";
            cout << "\nYour equipment slot is now empty.\n";
        } else if (choice == 3) {
            return;
        } else {
            cout << "Please choose 1, 2 or 3.\n";
        }
    }
}

void viewTechniques(Player& player) {
    while (true) {
        cout << "\nStatus Menu\n";
        cout << "1. View technique details\n";
        cout << "2. Change equipped moves\n";
        cout << "3. Equipment\n";
        cout << "4. Back\n";
        cout << "Choice: ";

        int choice;
        if (!readNumber(choice)) {
            if (cin.eof()) return;
            continue;
        }

        if (choice == 1) {
            showTechniqueDetails(player);
        } else if (choice == 2) {
            equipMovesMenu(player);
        } else if (choice == 3) {
            equipmentMenu(player);
        } else if (choice == 4) {
            return;
        } else {
            cout << "Please choose 1, 2, 3 or 4.\n";
        }
    }
}

//this is how you get stronger stats
void training(Player& player) {
    if (player.trainingSessions >= 5) {
        cout << "\nYou've trained enough for today. Rest up!\n";
        return;
    }

    cout << "\nYou begin a training session.\n";
    cout << "You practice controlling your Super Saiyan energy.\n";

    cout << "You spar against a training dummy.\n";
    cout << "After training, you feel stronger.\n";

    player.powerLevel += 1000;
    player.zeni += 50;
    player.trainingSessions++;

    cout << "Power Level increased by 1000!\n";
    cout << "You earned 50 Zeni!\n";
    cout << "Training sessions used: " << player.trainingSessions << "/5\n";

}
// key location
void highSchool(Player& player) {
    int choice = 0;

    cout << "\n============================================\n";
    cout << "          ORANGE STAR HIGH SCHOOL\n";
    cout << "============================================\n";
    cout << "You arrive at Orange Star High School.\n";
    cout << "You see Gohan standing near the entrance.\n";

    cout << "\n1. Talk to Gohan\n";
    cout << "2. Ask Gohan to teach you Masenko\n";
    cout << "3. Ask Gohan to teach you Special Beam Cannon\n";
    cout << "4. Train with Gohan to unlock Super Saiyan 2\n";
    cout << "5. Return to the location menu\n";
    cout << "Choice: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
        return;
    }

    if (choice == 1) {
        cout << "\nGohan: Hey! I haven't seen you around before.\n";
        cout << "Gohan: It's nice to meet another Saiyan!\n";

        if (!player.gotGohanMoney) {
            cout << "Gohan gives you 25 Zeni to help you out.\n";
            player.zeni += 25;
            player.gotGohanMoney = true;
        } else {
            cout << "Gohan: Good to see you again!\n";
            cout << "He has already given you his spare Zeni.\n";
        }
    }
    else if (choice == 2 || choice == 3) {
        string technique;
        if (choice == 2) {
            technique = "Masenko";
        } else {
            technique = "Special Beam Cannon";
        }

        bool alreadyKnows = false;
        for (size_t i = 0; i < player.techniques.size(); i++) {
            if (player.techniques[i] == technique) {
                alreadyKnows = true;
            }
        }

        if (alreadyKnows) {
            cout << "\nYou already know " << technique << ".\n";
        }
        else if (player.powerLevel >= 12000) {
            player.techniques.push_back(technique);
            cout << "\nGohan teaches you " << technique << "!\n";
            equipHint();
        }
        else {
            cout << "\nGohan: Keep training. You'll need more power first.\n";
            cout << "You need a Power Level of at least 12,000.\n";
        }
    }
    else if (choice == 4) {
        if (player.transformation == "Super Saiyan 2") {
            cout << "\nGohan: You've already reached Super Saiyan 2. There is nothing more to unlock.\n";
        }
        else if (player.powerLevel >= 15000) {
            player.transformation = "Super Saiyan 2";
            cout << "\nGohan helps you unlock Super Saiyan 2!\n";
        } else {
            cout << "\nGohan: Keep training. Your Power Level must reach 15,000.\n";
        }
    }
    else if (choice == 5) {
        cout << "\nYou leave the school.\n";
    }
    else {
        cout << "\nThat is not a valid choice.\n";
    }
}
// another key location
void gokuHouse(Player& player) {
    int choice = 0;

    cout << "\n============================================\n";
    cout << "                GOKU'S HOUSE\n";
    cout << "============================================\n";

    if (!player.metGoku) {
        cout << "\nYou approach the house and meet Goku!\n\n";

        // this ASCII art was found on reddit in r/emoticons by edgavit.
        cout << R"(
                ／|
_____r"⌒　Ｚ__
＼　〈/ﾍVヽ〉／
　＜d ﾟ ｰﾟﾉ
　　<^､∀i>
　 (/7===i､)
　 〈　/　ｊ
　   i_/ﾞY_i
)";

        cout << "\nGoku: Hey! It's great to meet you!\n";
        cout << "Goku: I can help you get stronger.\n";
        player.metGoku = true;
    } else {
        cout << "\nGoku: Hey, welcome back!\n";
    }

    cout << "\n1. Train with Goku\n";
    cout << "2. Learn Instant Transmission\n";
    cout << "3. Learn Spirit Bomb\n";
    cout << "4. Learn Super Kamehameha\n";
    cout << "5. Return to location menu\n";
    cout << "Choice: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
        return;
    }

    if (choice == 1) {
        training(player);
    }
    else if (choice >= 2 && choice <= 4) {
        string newTechnique;

        if (choice == 2) {
            newTechnique = "Instant Transmission";
        } else if (choice == 3) {
            newTechnique = "Spirit Bomb";
        } else {
            newTechnique = "Super Kamehameha";
        }

        bool alreadyKnows = false;
        for (size_t i = 0; i < player.techniques.size(); i++) {
            if (player.techniques[i] == newTechnique) {
                alreadyKnows = true;
            }
        }

        if (alreadyKnows) {
            cout << "\nYou already know " << newTechnique << ".\n";
        }
        else if (player.powerLevel >= 12000) {
            player.techniques.push_back(newTechnique);
            cout << "\nGoku trains you. You learned " << newTechnique << "!\n";
            equipHint();
        }
        else {
            cout << "\nGoku: Let's train a little more before learning that.\n";
            cout << "You need a Power Level of at least 12,000.\n";
        }
    }
    else if (choice == 5) {
        cout << "\nYou leave Goku's house.\n";
    }
    else {
        cout << "\nThat is not a valid choice.\n";
    }
}
// exchange location
void capsuleCorp(Player& player) {
    int choice = 0;

    cout << "\n============================================\n";
    cout << "             CAPSULE CORPORATION\n";
    cout << "============================================\n";
    cout << "Bulma: Welcome to Capsule Corp!\n";
    cout << "Your Zeni: " << player.zeni << "\n";

    cout << "\n1. Buy Dragon Fist scroll - 200 Zeni\n";
    cout << "   A gold shining dragon of pure ki that can end a fight in a single blow.\n";
    cout << "2. Buy Full Power Kamehameha scroll - 250 Zeni\n";
    cout << "   A full force energy wave that can obliterate enemies.\n";
    cout << "3. Buy Stardust Breaker scroll - 400 Zeni\n";
    cout << "   A devastating attack that shatters all evil in its path.\n";
    cout << "4. Buy Saiyan Battle Armor - 150 Zeni\n";
    cout << "   Worn by Saiyan warriors to soak up heavy hits.\n";
    cout << "5. Buy a Senzu Bean - 75 Zeni\n";
    cout << "   A mystical bean with immense rejuvenating properties.\n";
    cout << "6. Talk to Vegeta about training\n";
    cout << "7. Return to location menu\n";
    cout << "Choice: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
        return;
    }

    if (choice >= 1 && choice <= 3) {
        string technique;
        int price;

        if (choice == 1) {
            technique = "Dragon Fist";
            price = 200;
        } else if (choice == 2) {
            technique = "Full Power Kamehameha";
            price = 250;
        } else {
            technique = "Stardust Breaker";
            price = 400;
        }

        bool alreadyKnows = false;
        for (size_t i = 0; i < player.techniques.size(); i++) {
            if (player.techniques[i] == technique) {
                alreadyKnows = true;
            }
        }

        if (alreadyKnows) {
            cout << "\nYou already know that technique.\n";
        }
        else if (player.zeni >= price) {
            player.zeni -= price;
            player.techniques.push_back(technique);
            cout << "\nYou purchased the " << technique << " scroll!\n";
            equipHint();
        }
        else {
            cout << "\nYou do not have enough Zeni.\n";
        }
    }
    else if (choice == 4) {
        bool owned = false;
        for (size_t i = 0; i < player.equipment.size(); i++) {
            if (player.equipment[i] == "Saiyan Battle Armor") owned = true;
        }

        if (owned) {
            cout << "\nYou already own Saiyan Battle Armor.\n";
        } else if (player.zeni >= 150) {
            player.zeni -= 150;
            player.equipment.push_back("Saiyan Battle Armor");
            cout << "\nYou purchased Saiyan Battle Armor!\n";
            equipHint();
        } else {
            cout << "\nYou do not have enough Zeni.\n";
        }
    }
    else if (choice == 5) {
        if (player.zeni >= 75) {
            player.zeni -= 75;
            player.inventory.push_back("Senzu Bean");
            cout << "\nYou purchased a Senzu Bean!\n";
        } else {
            cout << "\nYou do not have enough Zeni.\n";
        }
    }
    else if (choice == 6) {
        cout << "\nVegeta: Hmph. Don't expect me to go easy on you.\n";
        player.metVegeta = true;

        cout << "1. Learn Final Flash\n";
        cout << "2. Learn Barrier\n";
        cout << "3. Learn Big Bang Attack\n";
        cout << "4. Leave\n";
        cout << "Choice: ";

        int techniqueChoice;
        cin >> techniqueChoice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n";
            return;
        }

        string technique;
        if (techniqueChoice == 1) {
            technique = "Final Flash";
        } else if (techniqueChoice == 2) {
            technique = "Barrier";
        } else if (techniqueChoice == 3) {
            technique = "Big Bang Attack";
        } else {
            technique = "";
        }

        if (technique != "") {
            bool alreadyKnows = false;
            for (size_t i = 0; i < player.techniques.size(); i++) {
                if (player.techniques[i] == technique) {
                    alreadyKnows = true;
                }
            }

            if (alreadyKnows) {
                cout << "\nYou already know " << technique << ".\n";
            }
            else if (player.powerLevel >= 12000) {
                player.techniques.push_back(technique);
                cout << "\nVegeta teaches you " << technique << "!\n";
                equipHint();

            } else {
                cout << "\nVegeta: You're too weak. Train more first.\n";
                cout << "You need a Power Level of at least 12,000.\n";
            }
        }
    }
    else if (choice == 7) {
        cout << "\nYou leave Capsule Corporation.\n";
    }
    else {
        cout << "\nThat is not a valid choice.\n";
    }
}
// optional choices to get more zeni
void sideQuest(Player& player) {
    int choice = 0;

    cout << "\n============================================\n";
    cout << "                 SIDE QUESTS\n";
    cout << "============================================\n";

    if (player.completedSideQuest) {
        cout << "You have already completed the West City delivery quest.\n";
        return;
    }

    cout << "A shopkeeper in West City needs help finding a lost capsule.\n";
    cout << "1. Help the shopkeeper\n";
    cout << "2. Return without helping\n";
    cout << "Choice: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
        return;
    }

    if (choice == 1) {
        cout << "\nYou search the area and find the missing capsule.\n";
        cout << "The shopkeeper thanks you and gives you 75 Zeni.\n";

        player.zeni += 75;
        player.powerLevel += 500;
        player.completedSideQuest = true;

        cout << "Power Level increased by 500!\n";
        cout << "You earned 75 Zeni!\n";
    }
    else if (choice == 2) {
        cout << "\nYou decide to come back another time.\n";
    }
    else {
        cout << "\nThat is not a valid choice.\n";
    }
}

// would be the beginning of the story after the intro
void kameHouseOpening(Player& player) {
    cout << "\n============================================\n";
    cout << "                 KAME HOUSE\n";
    cout << "============================================\n";
    cout << "\nYou wake up inside Kame House.\n";
    cout << "Master Roshi walks over to you.\n\n";
    cout << "Roshi: You're finally awake!\n";
    cout << "Roshi: You should visit Orange Star High School.\n";
    cout << "Roshi: You can also visit Goku's house or Capsule Corp.\n";
    cout << "\nRoshi: Be careful. Something strange is happening.\n";
    cout << "Your adventure is about to begin, " << player.name << ".\n";
}
static void tournamentMoveCheck(Player& player) {
    cout << "\nBefore you leave, these are your equipped moves:\n";
    showEquippedMoves(player);
    cout << "\nChange them first?\n";
    cout << "1. Yes\n";
    cout << "2. No\n";
    cout << "Choice: ";

    int choice;
    if (readNumber(choice) && choice == 1) {
        equipMovesMenu(player);
    }
}

// where to pick everything
void locationMenu(Player& player) {
    int choice = 0;

    while (choice != 7) {
        cout << "\n============================================\n";
        cout << "                LOCATION MENU\n";
        cout << "============================================\n";
        cout << "1. Orange Star High School\n";
        cout << "2. Goku's House\n";
        cout << "3. Capsule Corporation\n";
        cout << "4. West City Side Quest\n";
        cout << "5. Train at Kame House\n";
        cout << "6. View Character Status / Inventory\n";
        cout << "7. Continue the Main Story\n";
        cout << "\nZeni: " << player.zeni;
        cout << " | Power Level: " << player.powerLevel << "\n";
        cout << "Where would you like to go? ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from 1 to 7.\n";
            continue;
        }

        switch (choice) {
            case 1:
                highSchool(player);
                break;
            case 2:
                gokuHouse(player);
                break;
            case 3:
                capsuleCorp(player);
                break;
            case 4:
                sideQuest(player);
                break;
            case 5:
                training(player);
                break;
            case 6:
                displayStatus(player);
                viewTechniques(player);
                break;
            case 7:
                if (!readyForTournament(player)) {
                    cout << "\nRoshi: You're not ready yet. Train more and meet Goku.\n";
                    choice = 0;   
                    } 
                    else {
                        tournamentMoveCheck(player);
                        cout << "\nYou head to the World Tournament the next day.\n";
                    }
                    break;
            default:
                cout << "\nInvalid choice. Please choose again.\n";
        }
    }
}

bool readyForTournament(const Player& player)
{
    return player.metGoku && player.powerLevel >= 12000;
}