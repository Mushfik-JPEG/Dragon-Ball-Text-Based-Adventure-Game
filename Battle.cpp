#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <limits>
#include "Battle.h"
#include "Move.h"
#include "Enemy.h"
using namespace std;

const int SUPER_UNLOCK_TURN = 3;
const int CHARGE_AMOUNT = 30;
const int ATTACK_DAMAGE = 10;
const int COUNTER_DAMAGE = 20;
const int WIN_POWER_REWARD = 500;

// things that only last during one fight
struct BattleState {
    int turn;
    string form;
    bool guaranteedDodge;
    bool doubleGuess;
    bool barrier;
    bool enemyStunned;
};

static int readChoice(int low, int high) {
    int choice;
    while (true) {
        cout << "> ";
        cin >> choice;
        if (cin.eof()) {
            exit(0);    // input closed, nothing left to read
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

static bool hasItem(const vector<string>& items, const string& item) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i] == item) return true;
    }
    return false;
}

static bool removeItem(vector<string>& items, const string& item) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i] == item) {
            items.erase(items.begin() + i);
            return true;
        }
    }
    return false;
}

static double formMultiplier(const string& form) {
    if (form == "Super Saiyan") return 1.25;
    if (form == "Super Saiyan 2") return 1.5;
    if (form == "Ultimate") return 1.7;
    if (form == "Super Saiyan 3") return 1.9;
    return 1.0;
}

static int formCost(const string& form) {
    if (form == "Super Saiyan") return 10;
    if (form == "Super Saiyan 2") return 20;
    if (form == "Ultimate") return 25;
    if (form == "Super Saiyan 3") return 30;
    return 0;
}

// player.transformation is the highest form unlocked in the story
static vector<string> unlockedForms(const Player& player) {
    vector<string> forms;
    forms.push_back("Super Saiyan");
    if (player.transformation != "Super Saiyan 1") {
        forms.push_back("Super Saiyan 2");
    }
    if (player.transformation == "Super Saiyan 3" || player.transformation == "Ultimate") {
        forms.push_back(player.transformation);
    }
    return forms;
}

static int scaleDamage(const Player& player, const BattleState& state, int base) {
    return static_cast<int>(base * (player.powerLevel / 10000.0) * formMultiplier(state.form));
}

static void hitEnemy(Enemy& enemy, int damage) {
    enemy.takeDamage(damage);
    cout << enemy.getName() << " takes " << damage << " damage!\n";
}

static void showBattleStatus(const Player& player, const Enemy& enemy, const BattleState& state) {
    cout << "\n=============== TURN " << state.turn << " ===============\n";
    cout << player.name << " [" << state.form << "]  HP " << player.health << "/" << player.maxHealth
         << "  Ki " << player.ki << "/" << player.maxKi << "\n";
    cout << enemy.getName() << "  HP " << enemy.getHealth() << "/" << enemy.getMaxHealth() << "\n";
}

// returns false if the player backs out (no turn used)
static bool transformTurn(Player& player, BattleState& state) {
    vector<string> forms = unlockedForms(player);
    cout << "\nTransform into:\n";
    for (size_t i = 0; i < forms.size(); i++) {
        cout << i + 1 << ". " << forms[i] << " (" << formCost(forms[i]) << " Ki)\n";
    }
    cout << "0. Back\n";

    int pick = readChoice(0, forms.size());
    if (pick == 0) return false;

    string form = forms[pick - 1];
    if (form == state.form) {
        cout << "You are already in that form.\n";
        return false;
    }
    if (player.ki < formCost(form)) {
        cout << "Not enough Ki!\n";
        return false;
    }

    player.ki -= formCost(form);
    state.form = form;
    cout << "\n" << player.name << " transforms into " << form << "!\n";
    return true;
}

static void applyMove(const Move& move, Player& player, Enemy& enemy, BattleState& state) {
    player.ki -= move.getKiCost();
    cout << "\n" << player.name << " uses " << move.getName() << "!\n";

    if (move.getEffect() == DOUBLE_PREDICTION) {
        state.doubleGuess = true;
        cout << "If you dodge next, you get two guesses.\n";
    } else if (move.getEffect() == GUARANTEED_DODGE) {
        state.guaranteedDodge = true;
    } else if (move.getEffect() == BARRIER) {
        state.barrier = true;
        cout << "A barrier surrounds you. Block to make the most of it.\n";
    } else if (move.getEffect() == STUN) {
        state.enemyStunned = true;
    } else if (move.getEffect() == EVIL_BANE && enemy.isEvil()) {
        cout << "The evil in " << enemy.getName() << " is torn apart!\n";
        enemy.takeDamage(enemy.getHealth());
    } else {
        hitEnemy(enemy, scaleDamage(player, state, move.getDamage()));
    }
}

// returns false if the player backs out (no turn used)
static bool specialMoveTurn(Player& player, Enemy& enemy, BattleState& state) {
    vector<string> moves = player.equippedMoves;
    if (!player.superMove.empty()) {
        moves.push_back(player.superMove);
    }

    cout << "\nSpecial Moves:\n";
    for (size_t i = 0; i < moves.size(); i++) {
        Move move = getMove(moves[i]);
        cout << i + 1 << ". " << move.getName() << " (" << move.getKiCost() << " Ki)";
        if (isSuperMove(move) && state.turn < SUPER_UNLOCK_TURN) {
            cout << " - unlocks turn " << SUPER_UNLOCK_TURN;
        }
        cout << "\n";
    }
    cout << "0. Back\n";

    int pick = readChoice(0, moves.size());
    if (pick == 0) return false;

    Move move = getMove(moves[pick - 1]);
    if (isSuperMove(move) && state.turn < SUPER_UNLOCK_TURN) {
        cout << "That Super Move is not ready yet.\n";
        return false;
    }
    if (player.ki < move.getKiCost()) {
        cout << "Not enough Ki!\n";
        return false;
    }

    applyMove(move, player, enemy, state);
    return true;
}

static bool useSenzuBean(Player& player) {
    if (!removeItem(player.inventory, "Senzu Bean")) {
        cout << "You have no Senzu Beans.\n";
        return false;
    }
    player.health = player.maxHealth;
    player.ki = player.maxKi;
    cout << "\nYou eat a Senzu Bean. Health and Ki fully restored!\n";
    return true;
}

static void playerTurn(Player& player, Enemy& enemy, BattleState& state) {
    bool turnUsed = false;
    while (!turnUsed) {
        cout << "\n1. Attack\n2. Special Moves\n3. Transform\n4. Charge Ki\n5. Senzu Bean\n";
        int choice = readChoice(1, 5);

        if (choice == 1) {
            cout << "\n" << player.name << " attacks!\n";
            hitEnemy(enemy, scaleDamage(player, state, ATTACK_DAMAGE));
            turnUsed = true;
        } else if (choice == 2) {
            turnUsed = specialMoveTurn(player, enemy, state);
        } else if (choice == 3) {
            turnUsed = transformTurn(player, state);
        } else if (choice == 4) {
            player.ki += CHARGE_AMOUNT;
            if (player.ki > player.maxKi) player.ki = player.maxKi;
            cout << "\nYou charge your Ki.\n";
            turnUsed = true;
        } else {
            turnUsed = useSenzuBean(player);
        }
    }
}

// the prediction minigame: guess which attack is coming
static bool predictAttack(int actualAttack, bool twoGuesses) {
    int guesses = twoGuesses ? 2 : 1;
    bool correct = false;
    for (int i = 0; i < guesses && !correct; i++) {
        cout << "Predict the attack: 1. Physical  2. Ki Blast  3. Heavy\n";
        correct = (readChoice(1, 3) == actualAttack);
        if (!correct && i + 1 < guesses) {
            cout << "Your afterimage fades... guess again!\n";
        }
    }
    return correct;
}

static void damagePlayer(Player& player, int damage) {
    if (hasItem(player.equipment, "Saiyan Battle Armor")) {
        damage = damage * 80 / 100;
    }
    player.health -= damage;
    if (player.health < 0) player.health = 0;
    cout << "You take " << damage << " damage.\n";
}

static void enemyTurn(Player& player, Enemy& enemy, BattleState& state) {
    if (state.enemyStunned) {
        cout << "\n" << enemy.getName() << " is blinded and misses his turn!\n";
        return;
    }

    int attack = enemy.chooseAttack();
    cout << "\n" << enemy.getTelegraph(attack) << "\n";

    if (state.guaranteedDodge) {
        cout << "You teleport out of the way of " << enemy.getAttackName(attack) << "!\n";
        return;
    }

    cout << "1. Dodge  2. Block  3. Counter\n";
    int defense = readChoice(1, 3);
    bool correct = predictAttack(attack, defense == 1 && state.doubleGuess);
    int damage = enemy.getDamageFor(attack);

    cout << "\n" << enemy.getName() << " uses " << enemy.getAttackName(attack) << "!\n";

    if (defense == 1) {
        if (correct) cout << "You dodge it completely!\n";
        else damagePlayer(player, damage);
    } else if (defense == 2) {
        int percent = correct ? 25 : 50;
        if (state.barrier) percent = correct ? 10 : 20;
        damagePlayer(player, damage * percent / 100);
    } else {
        if (correct) {
            cout << "Counterattack!\n";
            hitEnemy(enemy, scaleDamage(player, state, COUNTER_DAMAGE));
        } else {
            cout << "You were wide open!\n";
            damagePlayer(player, damage * 3 / 2);
        }
    }
}

bool battle(Player& player, const string& enemyName) {
    Enemy* enemy = createEnemy(enemyName);
    if (enemy == nullptr) {
        cout << "No enemy named " << enemyName << ".\n";
        return false;
    }

    player.health = player.maxHealth;
    player.ki = player.maxKi;
    BattleState state = {1, "Base", false, false, false, false};
    bool won = false;

    cout << "\n*** " << enemy->getName() << " wants to fight! ***\n";

    while (true) {
        showBattleStatus(player, *enemy, state);
        playerTurn(player, *enemy, state);
        if (enemy->isDefeated()) {
            won = true;
            break;
        }

        enemyTurn(player, *enemy, state);
        if (enemy->isDefeated()) {
            won = true;
            break;
        }
        if (player.health <= 0) {
            break;
        }
        if (enemy->getRoundsToSurvive() > 0 && state.turn >= enemy->getRoundsToSurvive()) {
            won = true;
            break;
        }

        // effects only cover one enemy attack
        state.guaranteedDodge = false;
        state.doubleGuess = false;
        state.barrier = false;
        state.enemyStunned = false;

        if (state.form == "Super Saiyan 3") {
            player.ki -= 10;
            if (player.ki <= 0) {
                player.ki = 0;
                state.form = "Super Saiyan 2";
                cout << "Your Ki runs out. You drop to Super Saiyan 2.\n";
            }
        }
        state.turn++;
    }

    if (won) {
        cout << "\nYou defeated " << enemy->getName() << "!\n";
        player.powerLevel += WIN_POWER_REWARD;
        cout << "Power Level increased by " << WIN_POWER_REWARD << "!\n";
    } else {
        cout << "\n" << enemy->getName() << " knocked you out...\n";
    }

    delete enemy;
    return won;
}

// test fight for now; the story chapters will go here
void battleSection(Player& player) {
    while (!battle(player, "Spopovich")) {
        cout << "\nTry again?\n1. Yes\n2. No\n";
        if (readChoice(1, 2) == 2) {
            return;
        }
    }
}