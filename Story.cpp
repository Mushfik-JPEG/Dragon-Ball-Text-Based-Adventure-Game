#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>
#include "Story.h"
#include "Battle.h"
#include "Exploration.h"
using namespace std;

static int readNumber(int low, int high) {
    int choice;
    while (true) {
        cout << "> ";
        cin >> choice;
        if (cin.eof()) {
            exit(0);
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else if (choice >= low && choice <= high) {
            return choice;
        }
        cout << "Please enter a number from " << low << " to " << high << ".\n";
    }
}

// shows one page at a time, with Back inside the same scene
static void showPages(const vector<string>& pages) {
    size_t page = 0;
    while (page < pages.size()) {
        cout << "\n" << pages[page] << "\n";
        cout << "1. Continue";
        if (page > 0) cout << "   2. Back";
        cout << "\n";

        if (readNumber(1, page > 0 ? 2 : 1) == 1) {
            page++;
        } else {
            page--;
        }
    }
}

static int askChoice(const string& question, const vector<string>& options) {
    cout << "\n" << question << "\n";
    for (size_t i = 0; i < options.size(); i++) {
        cout << i + 1 << ". " << options[i] << "\n";
    }
    return readNumber(1, options.size());
}

static void fullHeal(Player& player) {
    player.health = player.maxHealth;
    player.ki = player.maxKi;
}

static void eatSenzuBean(Player& player) {
    for (size_t i = 0; i < player.inventory.size(); i++) {
        if (player.inventory[i] == "Senzu Bean") {
            player.inventory.erase(player.inventory.begin() + i);
            fullHeal(player);
            cout << "\nHealth and Ki fully restored!\n";
            return;
        }
    }
    cout << "\nYou have no Senzu Beans.\n";
}

static void restStop(Player& player) {
    while (true) {
        cout << "\n=============== REST STOP ===============\n";
        cout << "HP " << player.health << "/" << player.maxHealth
             << "   Ki " << player.ki << "/" << player.maxKi << "\n";
        cout << "1. Continue\n2. Status, moves and equipment\n3. Eat a Senzu Bean\n";

        int choice = readNumber(1, 3);
        if (choice == 1) return;
        if (choice == 2) {
            displayStatus(player);
            viewTechniques(player);
        } else {
            eatSenzuBean(player);
        }
    }
}

// repeats a fight until the player wins; returns false if they quit
static bool storyFight(Player& player, const string& enemyName, int enemyHealthChange = 0) {
    while (!battle(player, enemyName, enemyHealthChange)) {
        if (askChoice("Try the fight again?", {"Yes", "Quit"}) == 2) {
            return false;
        }
        fullHeal(player);
    }
    return true;
}

static void arrivalScene(const Player& player) {
    showPages({
        "The stadium shakes with the roar of the crowd. Banners snap in the wind\n"
        "above the World Martial Arts Tournament, and you can feel strong energy\n"
        "from every direction.",

        "Gohan: " + player.name + "! You made it. I was starting to think Master Roshi\n"
        "       let you sleep in.\n"
        "Goku: Hey, you've been training. I can tell. Don't hold back out there, okay?",

        "Vegeta: Hmph. Another Saiyan hopeful. Try not to embarrass the rest of us."
    });

    int answer = askChoice("How do you answer Vegeta?",
                           {"\"Watch me.\"", "\"I'm here to learn.\"", "Say nothing."});
    if (answer == 1) cout << "\nVegeta: We'll see.\n";
    else if (answer == 2) cout << "\nVegeta: Then learn quickly.\n";
    else cout << "\nVegeta: At least you know when to be quiet.\n";
}

static bool tournamentFights(Player& player) {
    showPages({
        "Before your match, two strangers block the hallway. One is huge, with veins\n"
        "bulging across his scalp. The other is lean and grinning.\n"
        "Both have a strange M on their foreheads.",

        "Yamu: So many strong ones in one place. Master will be pleased.\n"
        "Spopovich: Energy... give it to us.",

        "A quiet young man with white hair steps beside you. He calls himself Shin.\n"
        "His tall, stern attendant, Kibito, stands close behind.\n"
        "Shin: These two serve a wizard named Babidi. If they collect enough energy,\n"
        "      something terrible will wake."
    });

    int headStart = 0;
    if (askChoice("What do you do?", {"Attack right away.", "Ask Shin what he means."}) == 1) {
        headStart = -20;    // you move first
        cout << "\nYou strike before Spopovich is ready!\n";
    } else {
        showPages({"Shin: Babidi is trying to wake a monster called Majin Buu.\n"
                   "      Long ago, it nearly destroyed everything."});
    }

    if (!storyFight(player, "Spopovich", headStart)) return false;
    if (!storyFight(player, "Yamu")) return false;

    showPages({"Kibito: Hold still. I can restore your strength, but do not expect this\n"
               "        after every fight."});
    fullHeal(player);
    cout << "Health and Ki restored!\n";
    restStop(player);
    return true;
}

static bool shipFights(Player& player) {
    showPages({
        "Yamu drags himself into the sky, clutching a device that glows with\n"
        "stolen energy.\n"
        "Gohan: We can't let him deliver that!\n"
        "Shin: Follow him, but stay low. He will lead us to Babidi.",

        "The trail ends at a crater in the wilderness. A round hatch sits half\n"
        "buried in the earth.",

        "Babidi: Visitors! How rude of you not to knock. Come down, come down.\n"
        "        My fighters are so very bored."
    });

    if (askChoice("Who enters first?", {"You lead the way.", "Let Vegeta go first."}) == 2) {
        cout << "\nVegeta: Hiding behind me already? Fine.\n";
        cout << "You save your strength and recover 20 health.\n";
        player.health += 20;
        if (player.health > player.maxHealth) player.health = player.maxHealth;
    }

    showPages({"Pui Pui: You feel heavy yet? This room is my home. You're only visiting."});
    if (!storyFight(player, "Pui Pui")) return false;
    restStop(player);

    showPages({"The floor twists, and the walls fade into total darkness.\n"
               "Goku: Careful, " + player.name + ". That thing eats light. Think before you power up."});

    int yakonBonus = 0;
    if (askChoice("Transform in the dark?", {"Stay in base form.", "Power up anyway."}) == 2) {
        yakonBonus = 30;
        cout << "\nYakon drinks in your light and grows stronger!\n";
    }
    if (!storyFight(player, "Yakon", yakonBonus)) return false;
    restStop(player);
    return true;
}

static void vegetaChoice(Player& player) {
    showPages({
        "Yakon falls. For a moment, no one speaks. Then Vegeta grabs his head and\n"
        "drops to one knee.",

        "Babidi: There it is. Such a lovely dark corner in your heart. Let me in!\n"
        "Gohan: Vegeta, fight it!\n"
        "Vegeta: Why should I? I've waited years for this.",

        "When he stands, the M is burned into his forehead. His eyes are fixed on Goku.\n"
        "Vegeta: Kakarot. You and I. Now. Refuse, and I start with the crowd.",

        "Goku: ...All right, Vegeta. " + player.name + ", I could use someone watching my back.\n"
        "Shin: No! If Buu wakes, it's over. Gohan and I must stop Babidi,\n"
        "      and we need you."
    });

    // this choice is made once, with no going back
    int path = askChoice("Where do you go?",
                         {"Stay with Goku and face Majin Vegeta.",
                          "Go with Gohan and Shin to stop Babidi."});
    player.storyPath = (path == 1) ? "Goku" : "Gohan";
}

// returns false if the story is over (secret ending or the player quit)
static bool eggChamber(Player& player) {
    showPages({
        "Goku and Vegeta streak into the distance. You follow Gohan, Shin and Kibito\n"
        "down through the hatch.\n"
        "Gohan: We end this before Babidi gets the energy he needs.\n"
        "Shin: The egg is on the lowest floor. If it opens, I doubt anyone can stop\n"
        "      what comes out.",

        "A huge pink shell sits in the middle of the room, breathing steam. Dabura\n"
        "stands in front of it, sword drawn. Babidi peers out from behind him.",

        "Babidi: You're just in time to meet my new pet!\n"
        "Dabura: You will not take one step closer."
    });

    FightRules rules;
    rules.surviveRounds = 3;
    rules.secretForm = "Super Saiyan 2";
    rules.secretMoves = {"Full Power Kamehameha"};
    rules.anyFormMove = "Stardust Breaker";

    if (askChoice("Who do you help?", {"Fight Dabura beside Gohan.", "Protect Shin."}) == 1) {
        rules.enemyHealthChange = -40;
        cout << "\nGohan: Together, then!\n";
    } else {
        player.ki += 30;
        if (player.ki > player.maxKi) player.ki = player.maxKi;
        cout << "\nShin: Thank you. Take some of my energy. (+30 Ki)\n";
    }

    while (!battle(player, "Dabura", rules)) {
        if (askChoice("Try the fight again?", {"Yes", "Quit"}) == 2) {
            return false;
        }
        fullHeal(player);
    }

    if (rules.secretUsed) {
        player.stoppedBuuRebirth = true;
        showPages({
            "Your attack tears past Dabura and strikes the shell. It splits apart, and\n"
            "the pink steam fades into nothing. Majin Buu will never be born.",

            "Shin: You did it... " + player.name + ", you have saved us all."
        });
        cout << "\n============ SECRET ENDING ============\n";
        return false;
    }
    return true;
}

static void worldOfTheKais(Player& player) {
    showPages({
        "The needle on Babidi's device hits full. The shell cracks, and pink steam\n"
        "fills the chamber.\n"
        "Babidi: Buu! Wake up, Buu!",

        "Shin: It's too late. Kibito, get us out of here!\n"
        "Gohan: We can't just leave!\n"
        "Kibito: We can, and we will. Take my hand.",

        "The air is still and the grass is the wrong color. An ancient Kai squints at\n"
        "you and Gohan from beside a great stone.\n"
        "Elder Kai: So you want to be stronger. Sit down, sit still, and don't complain."
    });

    if (askChoice("How do you spend the wait?",
                  {"Spar with Gohan while he waits.", "Sit and focus."}) == 1) {
        player.powerLevel += 500;
        cout << "\nPower Level increased by 500!\n";
    } else {
        player.ki = player.maxKi;
        cout << "\nYour Ki is full.\n";
    }

    if (player.transformation == "Super Saiyan 2") {
        player.transformation = "Ultimate";
        cout << "\nYou have gained the Ultimate form!\n";
    } else {
        player.transformation = "Super Saiyan 2";
        cout << "\nYou have unlocked Super Saiyan 2!\n";
    }

    showPages({
        "Elder Kai: That was already inside you. All I did was open the door.",

        "Elder Kai pulls the earrings off his own ears and tosses one to Shin and one\n"
        "to Kibito.\n"
        "Elder Kai: You two are no use as you are. Put these on.\n"
        "Kibito: Ancestor, what do they do?",

        "Before anyone answers, the two are yanked together in a flash of light. One\n"
        "figure stands there, with Shin's face and Kibito's shoulders.\n"
        "Kibito Kai: We... I feel much stronger.\n"
        "Elder Kai: Good. Did I mention it's permanent?"
    });
    restStop(player);
}

static void leaveForEarth(const Player& player) {
    showPages({
        "Kibito Kai stares into the crystal ball, and the color drains from his face.\n"
        "Down on Earth, Buu has changed. He is taller, leaner and no longer playing.",

        "Kibito Kai: He's calling for someone strong to fight him. If nobody answers,\n"
        "            he'll destroy the planet.\n"
        "Kibito Kai: There is something else. Vegeta gave his life trying to stop Buu.",

        "Gohan: Piccolo is down there. Goten and Trunks too. We have to go now.\n"
        "Elder Kai: Now? You young people never say thank you. Do you know how long\n"
        "           it's been since I danced like that?\n"
        "Gohan: Thank you. Really. Can we go?",

        "Elder Kai: Hmph. And you, " + player.name + ". New power is like new shoes. Don't\n"
        "           run until you know how they fit.\n"
        "Kibito Kai: Stand close. I can put you right in front of him.\n"
        "Kibito Kai: I wish I could do more. Please, come back alive.",

        "The sacred world disappears. You land in a field of broken stone, and Buu is\n"
        "already smiling at you.\n"
        "Super Buu: You ran away. Good. I like it when they come back.\n"
        "Gohan: Ready, " + player.name + "? Together this time."
    });
}

static void gohanPath(Player& player) {
    if (!eggChamber(player)) return;
    worldOfTheKais(player);
    leaveForEarth(player);
    cout << "\n============ END OF CHAPTER 2 ============\n";
}

void battleSection(Player& player) {
    fullHeal(player);
    arrivalScene(player);
    if (!tournamentFights(player)) return;
    if (!shipFights(player)) return;
    vegetaChoice(player);

    cout << "\nYou chose the " << player.storyPath << " path.\n";
    cout << "============ END OF CHAPTER 1 ============\n";

    if (player.storyPath == "Gohan") {
        gohanPath(player);
    } else {
        cout << "The Goku path is coming soon.\n";
    }
}