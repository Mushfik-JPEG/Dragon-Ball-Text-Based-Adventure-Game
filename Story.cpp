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
    rules.surviveRounds = 4;
    rules.boostedMove = "Full Power Kamehameha";
    rules.boostedForm = "Super Saiyan 2";
    rules.boostMultiplier = 2;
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

static bool gohanPath(Player& player) {
    if (!eggChamber(player)) return false;
    worldOfTheKais(player);
    leaveForEarth(player);
    cout << "\n============ END OF CHAPTER 2 ============\n";
    return true;
}

// repeats a story fight until it ends; returns false if the player quits
static bool fightWithRules(Player& player, const string& enemyName, FightRules& rules) {
    while (!battle(player, enemyName, rules)) {
        if (askChoice("Try the fight again?", {"Yes", "Quit"}) == 2) {
            return false;
        }
        fullHeal(player);
    }
    return true;
}

static bool duelWithDabura(Player& player) {
    showPages({
        "The crowd and the ship are far behind. Goku and Vegeta face each other\n"
        "across a barren wasteland. A red-skinned figure steps out from the rocks\n"
        "and draws his sword.",

        "Dabura: Master Babidi does not like fair fights.\n"
        "Vegeta: Stay out of my way, demon. Kakarot is mine.\n"
        "Goku: " + player.name + ", keep Dabura off my back!"
    });

    FightRules rules;
    rules.stopAtHalf = true;
    if (askChoice("How do you face Dabura?", {"Charge him.", "Guard and watch."}) == 1) {
        rules.enemyHealthChange = -40;
        cout << "\nYou strike first!\n";
    } else {
        rules.trueFirstHint = true;
        cout << "\nYou study the way he moves.\n";
    }
    return fightWithRules(player, "Dabura", rules);
}

// returns false if the story is over (secret ending or the player quit)
static bool vegetasStand(Player& player) {
    showPages({
        "A deep rumble rolls across the land. In the distance, pink smoke pours\n"
        "into the sky.\n"
        "Babidi: All that lovely energy from your little fight. Thank you so much!",

        "You turn to look for only a moment. It is a moment too long, and Dabura's\n"
        "blade finds your side.\n"
        "Goku: Hey! Your fight's with me now.",

        "One blast, and Dabura is gone. Goku kneels beside you and snaps his last\n"
        "Senzu Bean in two.\n"
        "Goku: Half for you, half for Vegeta. We're going to need you both."
    });
    fullHeal(player);
    cout << "Health and Ki restored!\n";

    showPages({"Vegeta: This is my mess. You can help, or you can get out of the way."});

    FightRules rules;
    rules.surviveRounds = 3;
    rules.enemyHeals = true;
    rules.anyFormMove = "Stardust Breaker";
    if (!fightWithRules(player, "Majin Buu", rules)) return false;

    if (rules.secretUsed) {
        player.defeatedBuuEarly = true;
        showPages({
            "The light tears through Majin Buu, and this time nothing grows back.\n"
            "Not one scrap of pink remains.",

            "Vegeta: ...You did that? Hmph. Don't expect me to thank you."
        });
        cout << "\n============ SECRET ENDING ============\n";
        return false;
    }
    return true;
}

static void finalExplosion(Player& player) {
    showPages({
        "Nothing you throw at Buu lasts. Every wound closes, and he laughs.\n"
        "Vegeta: " + player.name + ". Take the others and go."
    });

    if (askChoice("How do you answer?", {"\"I'm not leaving you.\"", "\"Make it count.\""}) == 1) {
        cout << "\nVegeta: You don't get a say.\n";
    } else {
        cout << "\nVegeta: I always do.\n";
    }

    showPages({
        "Vegeta spreads his arms. The light swallows the wasteland, and then there\n"
        "is silence.",

        "Piccolo: Can you hear me? Buu is not finished. Get to Kami's Lookout, now!"
    });
}

static void kamisLookout(Player& player) {
    showPages({"Goku: Vegeta bought us time. Let's not waste it. Show me how far you've come."});

    if (player.transformation == "Super Saiyan 2") {
        player.transformation = "Super Saiyan 3";
        cout << "\nGoku teaches you Super Saiyan 3!\n";
        showPages({"Goku: You're ready. Hold on tight, because this one drains you fast."});
    } else {
        player.transformation = "Super Saiyan 2";
        cout << "\nGoku teaches you Super Saiyan 2!\n";
        showPages({"Goku: One step at a time. This will still make a big difference."});
    }
    restStop(player);
}

static bool gokuPath(Player& player) {
    if (!duelWithDabura(player)) return false;
    if (!vegetasStand(player)) return false;
    finalExplosion(player);
    kamisLookout(player);
    cout << "\n============ END OF CHAPTER 2 ============\n";
    return true;
}

// a Buu fight where Stardust Breaker always gives the secret ending.
// returns false if the story is over
static bool buuFight(Player& player, const string& enemyName, FightRules& rules) {
    rules.anyFormMove = "Stardust Breaker";
    if (!fightWithRules(player, enemyName, rules)) return false;

    if (rules.secretUsed) {
        player.defeatedBuuEarly = true;
        showPages({
            "The light tears through Buu, and only the evil burns away. Everyone he\n"
            "swallowed tumbles out, unharmed.",

            "Gohan: " + player.name + "... you actually did it. It's over."
        });
        cout << "\n============ SECRET ENDING ============\n";
        return false;
    }
    return true;
}

// Goku path only: the second round against Majin Buu
static bool roadToSuperBuu(Player& player) {
    fullHeal(player);
    showPages({
        "Buu finds the Lookout before anyone is ready. Goku steps to the edge and\n"
        "cracks his neck.\n"
        "Goku: I'll buy the kids some time. " + player.name + ", watch closely. You won't\n"
        "      see this twice.",

        "His hair pours down his back and the whole sky shakes."
    });

    FightRules rules;
    rules.surviveRounds = 4;
    if (!buuFight(player, "Majin Buu", rules)) return false;

    showPages({
        "Piccolo: Goten and Trunks have mastered fusion. Gotenks is ready, more or less.",

        "Before he can prove it, Buu changes into something taller and leaner. A new\n"
        "power lands beside you. It is Gohan, stronger than you have ever felt him.\n"
        "Gohan: Sorry I'm late. Ready, " + player.name + "?"
    });
    restStop(player);
    return true;
}

static bool chapterThree(Player& player) {
    if (player.storyPath == "Goku") {
        if (!roadToSuperBuu(player)) return false;
        showPages({"Super Buu: The long-haired one isn't fighting? Then you'll have to do.\n"
                   "Gohan: Dad bought us time, " + player.name + ". Let's not waste it."});
    } else {
        showPages({"Super Buu: You smell different. Did you go somewhere to get stronger?\n"
                   "Gohan: Far enough. You won't like what we brought back."});
    }

    // from here on, both paths are the same
    FightRules first;
    first.stopAtHalf = true;
    if (!buuFight(player, "Super Buu", first)) return false;

    showPages({
        "Buu staggers. Gotenks swoops in to gloat, far too close. A pink blob rises\n"
        "silently behind him and swallows him whole. When the steam clears, Buu is\n"
        "wearing Gotenks's vest.",

        "Buu: Did you lose something? Don't worry. I'm taking very good care of him.\n"
        "Gohan: Gotenks... " + player.name + ", don't let him get behind you!"
    });

    FightRules loss;
    loss.surviveRounds = 4;
    loss.scriptedLoss = true;
    loss.enemyHeals = true;
    if (!buuFight(player, "Buutenks", loss)) return false;

    showPages({
        "You hit the ground hard. Gohan stands over you, guarding, and never sees\n"
        "the shape rising at his back.\n"
        "Gohan: Run, " + player.name + "! Run!",

        "The blob closes. Buu's body shifts, and now he wears Gohan's face of calm.\n"
        "Buuhan: Much better. Now who's left?",

        "Goku: Me. And I brought jewelry.",

        "He holds up a single earring, then stops and turns his head.\n"
        "Goku: Wait. I know that energy. Vegeta? They let you come back?",

        "A familiar voice speaks behind you.\n"
        "Vegeta: For one day. Don't make it mean anything.\n"
        "Vegeta: Absolutely not.\n"
        "Goku: Your wife is down here, Vegeta. So is your son.",

        "For a long moment Vegeta does not move. Then he snatches the other earring.\n"
        "Vegeta: Never speak of this.",

        "The flash is blinding. One warrior stands where two stood before.\n"
        "Vegito: " + player.name + ", you've done plenty. Now stay close and pay attention."
    });
    cout << "\n============ END OF CHAPTER 3 ============\n";
    return true;
}

// the player controls Vegito for this fight; returns false if they quit
static bool vegitoFight() {
    Player* vegito = new Player("Vegito");    // a separate fighter on the heap
    vegito->maxHealth = vegito->health = 200;
    vegito->maxKi = vegito->ki = 150;
    vegito->powerLevel = 50000;
    vegito->inventory.clear();
    vegito->equippedMoves = {"Kamehameha", "Galick Gun", "Ki Blitz", "Barrier"};
    vegito->superMove = "Final Flash";

    FightRules rules;
    rules.stopAtHalf = true;
    cout << "\nYou are now controlling Vegito!\n";
    bool won = fightWithRules(*vegito, "Buuhan", rules);

    delete vegito;
    return won;
}

static bool chapterFour(Player& player) {
    showPages({
        "Buuhan: Two weaklings glued together. Is that supposed to scare me?\n"
        "Vegito: You should be asking how long I feel like playing."
    });
    if (!vegitoFight()) return false;

    showPages({
        "Buu's blob sweeps wide. Vegito sees it coming, smiles, and lets it close\n"
        "around him. Goku and Vegeta are now inside Buu.",

        "Buuhan turns slowly until his eyes find you.\n"
        "Buuhan: Your hero is gone. You're next.",

        "He takes one step toward you and stops. His hand goes to his stomach.\n"
        "Buuhan: What... what are they doing in there?",

        "Gohan's strength drains out of him first, and his face changes. Then\n"
        "Gotenks's vest fades away. His body swells and twists as each\n"
        "transformation slips from his grasp.",

        "A moment later, Goku and Vegeta burst free with everyone they rescued.\n"
        "They set them down at a safe distance and land beside you.",

        "The three of you stand and watch. What is left of Buu shrinks, folds in on\n"
        "itself and takes a new shape: small, silent and grinning.\n"
        "Vegeta: That's the original.",

        "Kid Buu raises one hand, and a ball of light falls toward the planet.\n"
        "Goku: Gohan! The others! Where are they?\n"
        "Vegeta: There's no time, Kakarot!",

        "Goku puts two fingers to his forehead. Kid Buu's ki floods everything, and\n"
        "he cannot lock on to anyone.\n"
        "Kibito Kai: Take my hand, all of you! Now!\n"
        "Goku: ...I couldn't find them.",

        "The world turns white. When you open your eyes, you are on the World of\n"
        "the Kais."
    });
    fullHeal(player);
    cout << "\n============ END OF CHAPTER 4 ============\n";
    return true;
}

// builds Goku or Vegeta for Chapter 5
static Player* makeAlly(const string& name, int health, const vector<string>& moves,
                        const string& superMove) {
    Player* ally = new Player(name);
    ally->maxHealth = ally->health = health;
    ally->maxKi = ally->ki = 150;
    ally->powerLevel = 40000;
    ally->inventory.clear();
    ally->equippedMoves = moves;
    ally->superMove = superMove;
    return ally;
}

// runs one phase; returns false if Stardust Breaker ended the story
static bool kidBuuPhase(Player& player, vector<Player*> team, FightRules& rules) {
    rules.anyFormMove = "Stardust Breaker";
    tagBattle(team, "Kid Buu", rules);

    if (rules.secretUsed) {
        player.defeatedBuuEarly = true;
        showPages({
            "The light swallows Kid Buu, and this time nothing grows back.",
            "Vegeta: You had that the whole time? ...Well done, " + player.name + "."
        });
        cout << "\n============ SECRET ENDING ============\n";
        return false;
    }
    return true;
}

static bool kidBuuFights(Player& player, Player& goku, Player& vegeta) {
    showPages({
        "The quiet of the World of the Kais does not last. Kid Buu appears out of\n"
        "thin air, tilts his head and laughs.",
        "Vegeta: One at a time, Kakarot. You go first. Don't take all the fun."
    });

    FightRules gokuFirst;
    gokuFirst.startForm = "Super Saiyan 2";
    gokuFirst.noCharge = true;
    gokuFirst.kiDrain = 5;
    gokuFirst.endWhenKiLow = true;
    if (!kidBuuPhase(player, {&goku}, gokuFirst)) return false;

    showPages({"Goku: I'm running on empty. You're up, Vegeta!",
               "Vegeta: Watch closely. This is how it's done."});

    FightRules vegetaAlone;
    vegetaAlone.endBelowHalf = true;
    if (!kidBuuPhase(player, {&vegeta}, vegetaAlone)) return false;

    showPages({player.name + ": You don't have to do this alone.\n"
               "Vegeta: Hmph. Keep up, then."});

    FightRules together;
    if (!kidBuuPhase(player, {&player, &vegeta}, together)) return false;

    showPages({"Goku: My turn. Get some rest, you two."});
    goku.health = goku.maxHealth;
    goku.ki = goku.maxKi;

    FightRules gokuAgain;
    gokuAgain.startForm = "Super Saiyan 2";
    gokuAgain.surviveRounds = 3;
    if (!kidBuuPhase(player, {&goku}, gokuAgain)) return false;

    showPages({
        "Goku's golden hair flickers. He drops to one knee, and his breath comes in\n"
        "ragged gasps.\n"
        "Goku: Guys... I need a minute.",

        "Vegeta: A minute? He'll destroy us in seconds, Kakarot!\n"
        "Goku: I know. But if I keep going now, I've got nothing left to finish him.",

        "Vegeta: ...Tch. One minute. Not a second more.\n"
        + player.name + ": We can barely stand.\n"
        "Vegeta: Then barely stand in his way.",

        "Goku: I'm counting on you two. I always have."
    });
    player.health = player.maxHealth / 2;
    player.ki = player.maxKi;
    vegeta.health = vegeta.maxHealth / 2;
    vegeta.ki = vegeta.maxKi;

    FightRules lastPush;
    if (!kidBuuPhase(player, {&player, &vegeta}, lastPush)) return false;

    showPages({
        "Kid Buu raises his foot over you. A small rock bounces off the back of his head.",
        "Mr. Satan: Hey! Pick on someone your own size! ...Or a little bigger than me!",
        "Kid Buu lunges at him, then jerks to a stop. His body bulges, and a round\n"
        "pink figure tumbles out of him.\n"
        "Good Buu: You no hurt Satan!",
        "Good Buu throws himself at Kid Buu, taking your place in the fight."
    });
    return true;
}

static void chapterFive(Player& player) {
    Player* goku = makeAlly("Goku", 250,
        {"Meteor Impact", "Instant Transmission Crush", "Instant Transmission", "Dragon Combo"},
        "True Kamehameha");
    goku->transformation = "Super Saiyan 3";
    Player* vegeta = makeAlly("Vegeta", 230,
        {"Infinity Break", "Hellzone Grenade", "Vegeta's Big Bang Attack", "Ki Blitz"},
        "Vegeta's Final Flash");
    vegeta->transformation = "Super Saiyan 2";

    fullHeal(player);
    if (kidBuuFights(player, *goku, *vegeta)) {
        cout << "\nThe Super Spirit Bomb is coming soon.\n";
    }

    delete goku;
    delete vegeta;
}

static void playFromChapterTwo(Player& player) {
    if (player.storyPath == "Gohan") {
        if (!gohanPath(player)) return;
    } else {
        if (!gokuPath(player)) return;
    }
    if (!chapterThree(player)) return;
    if (!chapterFour(player)) return;
    chapterFive(player);
}

void battleSection(Player& player) {
    fullHeal(player);
    arrivalScene(player);
    if (!tournamentFights(player)) return;
    if (!shipFights(player)) return;
    vegetaChoice(player);

    cout << "\nYou chose the " << player.storyPath << " path.\n";
    cout << "============ END OF CHAPTER 1 ============\n";

    playFromChapterTwo(player);
}

// ================= TEST MODE (delete before submitting) =================

static void giveAllTechniques(Player& player) {
    const vector<string> extra = {
        "Masenko", "Special Beam Cannon", "Instant Transmission", "Spirit Bomb",
        "Super Kamehameha", "Final Flash", "Barrier", "Big Bang Attack",
        "Dragon Fist", "Full Power Kamehameha", "Stardust Breaker"
    };
    for (size_t i = 0; i < extra.size(); i++) {
        bool owned = false;
        for (size_t j = 0; j < player.techniques.size(); j++) {
            if (player.techniques[j] == extra[i]) owned = true;
        }
        if (!owned) player.techniques.push_back(extra[i]);
    }
}

static void testBuffMenu(Player& player) {
    while (true) {
        cout << "\nPower " << player.powerLevel << " | HP " << player.maxHealth
             << " | Form " << player.transformation
             << " | Super Move " << (player.superMove.empty() ? "none" : player.superMove) << "\n";

        int choice = askChoice("TEST BUFFS", {
            "Power Level 20,000",
            "All techniques",
            "Choose Super Move",
            "Choose transformation",
            "5 Senzu Beans",
            "Saiyan Battle Armor (equipped)",
            "Huge health (can't lose)",
            "START"
        });

        if (choice == 1) {
            player.powerLevel = 20000;
        } else if (choice == 2) {
            giveAllTechniques(player);
        } else if (choice == 3) {
            const vector<string> supers = {"Stardust Breaker", "Full Power Kamehameha",
                                           "Dragon Fist", "Spirit Bomb"};
            player.superMove = supers[askChoice("Super Move:", supers) - 1];
            giveAllTechniques(player);
        } else if (choice == 4) {
            const vector<string> forms = {"Super Saiyan 1", "Super Saiyan 2",
                                          "Super Saiyan 3", "Ultimate"};
            player.transformation = forms[askChoice("Highest form:", forms) - 1];
        } else if (choice == 5) {
            for (int i = 0; i < 5; i++) player.inventory.push_back("Senzu Bean");
        } else if (choice == 6) {
            player.equipment.push_back("Saiyan Battle Armor");
            player.equippedItem = "Saiyan Battle Armor";
        } else if (choice == 7) {
            player.maxHealth = 9999;
        } else {
            return;
        }
    }
}

bool runTestMode(Player& player) {
    if (player.name != "debug") {
        return false;
    }

    int chapter = askChoice("TEST MODE: start at which chapter?", {"Chapter 1", "Chapter 2", "Chapter 3", "Chapter 4", "Chapter 5"});
    if (chapter > 1) {
        int path = askChoice("Which path?", {"Goku", "Gohan"});
        player.storyPath = (path == 1) ? "Goku" : "Gohan";
    }

    testBuffMenu(player);
    fullHeal(player);

    if (chapter == 1) {
        battleSection(player);
    } else if (chapter == 2) {
        playFromChapterTwo(player);
    } else if (chapter == 3) {
        if (chapterThree(player) && chapterFour(player)) chapterFive(player);
    } else if (chapter == 4) {
        if (chapterFour(player)) chapterFive(player);
    } else {
        chapterFive(player);
    }
    return true;
}