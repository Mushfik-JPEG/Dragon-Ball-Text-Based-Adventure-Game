#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cstdlib>
#include <limits>
#include "Battle.h"
#include "Move.h"
#include "Enemy.h"
using namespace std;

const int SUPER_UNLOCK_TURN = 3;
const int SUPER_COOLDOWN = 3;    // turns a Super Move is locked after use
const int MOVE_COOLDOWN = 1;     // turns a regular move is locked after use
const int CHARGE_AMOUNT = 50;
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
    string lastMove;               // special move used this turn
    string boostedMove;            // copied from the fight's rules
    string boostedForm;
    int boostMultiplier;
    map<string, int> readyTurn;    // the turn each used move is available again
    int lastDefense;               // 1 Dodge, 2 Block, 3 Counter, 0 none
    bool trueFirstHint;
    bool noCharge;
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

// add new armor here, with the percent of damage it blocks
static int armorReduction(const string& armor) {
    if (armor == "Saiyan Battle Armor") return 20;
    return 0;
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
    if (form == "Super Saiyan") return 1.1;
    if (form == "Super Saiyan 2") return 1.2;
    if (form == "Ultimate") return 1.35;
    if (form == "Super Saiyan 3") return 1.5;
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
    double powerBonus = 1.0 + (player.powerLevel - 10000) / 50000.0;
    return static_cast<int>(base * powerBonus * formMultiplier(state.form));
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
        int damage = scaleDamage(player, state, move.getDamage());
        if (move.getName() == state.boostedMove && state.form == state.boostedForm) {
            damage *= state.boostMultiplier;
            cout << "Your " << move.getName() << " surges with power!\n";
        }
        hitEnemy(enemy, damage);
    }
}

// the first turn this move can be used
static int firstReadyTurn(const Move& move, BattleState& state) {
    int ready = state.readyTurn[move.getName()];    // 0 if never used
    if (isSuperMove(move) && ready < SUPER_UNLOCK_TURN) {
        ready = SUPER_UNLOCK_TURN;
    }
    return ready;
}

// returns false if the player backs out (no turn used)
static bool attackTurn(Player& player, Enemy& enemy, BattleState& state) {
    vector<string> moves = player.equippedMoves;
    if (!player.superMove.empty()) {
        moves.push_back(player.superMove);
    }

    cout << "\nAttack:\n";
    for (size_t i = 0; i < moves.size(); i++) {
        Move move = getMove(moves[i]);
        cout << i + 1 << ". " << move.getName() << " (" << move.getKiCost() << " Ki)";
        if (state.turn < firstReadyTurn(move, state)) {
            cout << " - ready on turn " << firstReadyTurn(move, state);
        }
        cout << "\n";
    }
    cout << "0. Back\n";

    int pick = readChoice(0, moves.size());
    if (pick == 0) return false;

    Move move = getMove(moves[pick - 1]);
    if (state.turn < firstReadyTurn(move, state)) {
        cout << "That move is not ready yet.\n";
        return false;
    }
    if (player.ki < move.getKiCost()) {
        cout << "Not enough Ki!\n";
        return false;
    }

    if (move.getEffect() == DOUBLE_PREDICTION && state.lastDefense == 1) {
        cout << "You can't dodge this turn, so that move would be wasted.\n";
        return false;
    }
    if (move.getEffect() == BARRIER && state.lastDefense == 2) {
        cout << "You can't block this turn, so that move would be wasted.\n";
        return false;
    }

    applyMove(move, player, enemy, state);
    state.lastMove = move.getName();

    int cooldown = isSuperMove(move) ? SUPER_COOLDOWN : MOVE_COOLDOWN;
    state.readyTurn[move.getName()] = state.turn + cooldown + 1;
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

static int countItem(const vector<string>& items, const string& item) {
    int count = 0;
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i] == item) count++;
    }
    return count;
}

// returns false if the player backs out (no turn used)
static bool itemTurn(Player& player) {
    cout << "\nItems:\n";
    cout << "1. Senzu Bean (x" << countItem(player.inventory, "Senzu Bean") << ")\n";
    cout << "0. Back\n";

    if (readChoice(0, 1) == 0) return false;
    return useSenzuBean(player);
}

static void playerTurn(Player& player, Enemy& enemy, BattleState& state) {
    bool turnUsed = false;
    while (!turnUsed) {
        cout << "\n1. Attack\n2. Transform\n"
             << (state.noCharge ? "3. Catch your breath\n" : "3. Charge Ki\n") << "4. Item\n";
        int choice = readChoice(1, 4);

        if (choice == 1) {
            turnUsed = attackTurn(player, enemy, state);
        } else if (choice == 2) {
            turnUsed = transformTurn(player, state);
        } else if (choice == 3 && state.noCharge) {
            cout << "\n" << player.name << " catches a breath.\n";
            turnUsed = true;
        } else if (choice == 3) {
            player.ki += CHARGE_AMOUNT;
            if (player.ki > player.maxKi) player.ki = player.maxKi;
            cout << "\nYou charge your Ki.\n";
            turnUsed = true;
        } else {
            turnUsed = itemTurn(player);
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
    damage = damage * (100 - armorReduction(player.equippedItem)) / 100;
    player.health -= damage;
    if (player.health < 0) player.health = 0;
    cout << "You take " << damage << " damage.\n";
}

// the same defense can't be used two turns in a row
static int chooseDefense(const BattleState& state) {
    const string names[] = {"Dodge", "Block", "Counter"};
    while (true) {
        for (int i = 0; i < 3; i++) {
            cout << i + 1 << ". " << names[i];
            if (state.lastDefense == i + 1) cout << " (locked)";
            cout << "  ";
        }
        cout << "\n";

        int choice = readChoice(1, 3);
        if (choice != state.lastDefense) return choice;
        cout << names[choice - 1] << " was used last turn. Pick another.\n";
    }
}

static void enemyTurn(Player& player, Enemy& enemy, BattleState& state) {
    if (state.enemyStunned) {
        cout << "\n" << enemy.getName() << " is blinded and misses his turn!\n";
        state.lastDefense = 0;    // a turn passed, so the lock wears off
        return;
    }

    int attack = enemy.chooseAttack();
    cout << "\n" << enemy.getTelegraph(attack, state.trueFirstHint && state.turn == 1) << "\n";

    if (state.guaranteedDodge) {
        cout << "You teleport out of the way of " << enemy.getAttackName(attack) << "!\n";
        state.lastDefense = 0;
        return;
    }

    int defense = chooseDefense(state);
    state.lastDefense = defense;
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

// did the move just used trigger this fight's secret?
static bool secretTriggered(const FightRules& rules, const BattleState& state) {
    if (!state.lastMove.empty() && state.lastMove == rules.anyFormMove) {
        return true;
    }
    if (!rules.secretForm.empty() && state.form != rules.secretForm) {
        return false;
    }
    for (size_t i = 0; i < rules.secretMoves.size(); i++) {
        if (state.lastMove == rules.secretMoves[i]) return true;
    }
    return false;
}

bool battle(Player& player, const string& enemyName, int enemyHealthChange) {
    FightRules rules;
    rules.enemyHealthChange = enemyHealthChange;
    return battle(player, enemyName, rules);
}

bool battle(Player& player, const string& enemyName, FightRules& rules) {
    Enemy* enemy = createEnemy(enemyName);
    if (enemy == nullptr) {
        cout << "No enemy named " << enemyName << ".\n";
        return false;
    }

    // health and Ki carry over from the last fight; Story.cpp handles healing
    if (rules.enemyHealthChange < 0) {
        enemy->takeDamage(-rules.enemyHealthChange);
    } else {
        enemy->boost(rules.enemyHealthChange);
    }
    rules.secretUsed = false;

    BattleState state = {1, "Base", false, false, false, false, "",
                         rules.boostedMove, rules.boostedForm, rules.boostMultiplier, {}, 0, rules.trueFirstHint, false};
    bool won = false;
    // the enemy cannot fall up to and including this turn
    int enemyStandsUntil = rules.scriptedLoss ? rules.surviveRounds : rules.surviveRounds - 1;

    cout << "\n*** " << enemy->getName() << " wants to fight! ***\n";

    while (true) {
        showBattleStatus(player, *enemy, state);
        state.lastMove = "";
        playerTurn(player, *enemy, state);
        if (secretTriggered(rules, state)) {
            rules.secretUsed = true;
            won = true;
            break;
        }
        if (rules.stopAtHalf && enemy->getHealth() <= enemy->getMaxHealth() / 2) {
            won = true;
            break;
        }
        if (enemy->isDefeated() && state.turn <= enemyStandsUntil) {
            enemy->boost(1);    // timed story fights always last long enough
            cout << enemy->getName() << " refuses to fall!\n";
        }
        if (enemy->isDefeated()) {
            won = true;
            break;
        }

        enemyTurn(player, *enemy, state);
        if (enemy->isDefeated() && state.turn <= enemyStandsUntil) {
            enemy->boost(1);
        }
        if (enemy->isDefeated()) {
            won = true;
            break;
        }
        if (rules.scriptedLoss && player.health <= 0) {
            player.health = 1;
            cout << "You barely stay on your feet!\n";
        }
        if (player.health <= 0) {
            break;
        }
        if (rules.surviveRounds > 0 && state.turn >= rules.surviveRounds) {
            won = true;
            break;
        }
        if (enemy->getRoundsToSurvive() > 0 && state.turn >= enemy->getRoundsToSurvive()) {
            won = true;
            break;
        }

        if (rules.stopAtHalf && enemy->getHealth() <= enemy->getMaxHealth() / 2) {
            won = true;     // a counterattack reached the halfway point
            break;
        }
        if (rules.enemyHeals) {
            enemy->healFull();
            cout << enemy->getName() << "'s wounds close up completely!\n";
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

    if (won && rules.scriptedLoss && !rules.secretUsed) {
        cout << "\n" << enemy->getName() << " is too strong...\n";
    } else if (won) {
        if (enemy->isDefeated()) {
            cout << "\nYou defeated " << enemy->getName() << "!\n";
        } else if (!rules.secretUsed) {
            cout << "\nYou held off " << enemy->getName() << "!\n";
        }
        player.powerLevel += WIN_POWER_REWARD;
        cout << "Power Level increased by " << WIN_POWER_REWARD << "!\n";
    } else {
        cout << "\n" << enemy->getName() << " knocked you out...\n";
    }

    delete enemy;
    return won;
}

void tagBattle(vector<Player*>& team, const string& enemyName, FightRules& rules) {
    Enemy* enemy = createEnemy(enemyName);
    if (enemy == nullptr) {
        cout << "No enemy named " << enemyName << ".\n";
        return;
    }
    rules.secretUsed = false;

    // every fighter keeps their own turn count, form and cooldowns
    vector<BattleState> states;
    for (size_t i = 0; i < team.size(); i++) {
        string form = rules.startForm.empty() ? "Base" : rules.startForm;
        BattleState state = {1, form, false, false, false, false, "",
                             "", "", 1, {}, 0, false, rules.noCharge};
        states.push_back(state);
    }

    size_t current = 0;
    int turnsTaken = 0;

    while (true) {
        // skip anyone who is already down
        size_t checked = 0;
        while (checked < team.size() && team[current]->health <= 0) {
            current = (current + 1) % team.size();
            checked++;
        }
        if (checked == team.size()) break;

        Player& fighter = *team[current];
        BattleState& state = states[current];

        cout << "\n>>> " << fighter.name << "'s turn <<<";
        showBattleStatus(fighter, *enemy, state);
        state.lastMove = "";
        playerTurn(fighter, *enemy, state);

        if (secretTriggered(rules, state)) {
            rules.secretUsed = true;
            break;
        }
        if (!enemy->isDefeated()) {
            enemyTurn(fighter, *enemy, state);
        }
        if (enemy->isDefeated()) {
            enemy->healFull();
            cout << enemy->getName() << " regenerates from nothing!\n";
        }

        // effects only cover one enemy attack
        state.guaranteedDodge = false;
        state.doubleGuess = false;
        state.barrier = false;
        state.enemyStunned = false;

        fighter.ki -= rules.kiDrain;
        if (state.form == "Super Saiyan 3") fighter.ki -= 10;
        if (fighter.ki < 0) fighter.ki = 0;
        if (state.form == "Super Saiyan 3" && fighter.ki == 0) {
            state.form = "Super Saiyan 2";
        }

        state.turn++;
        turnsTaken++;

        if (fighter.health <= 0) {
            cout << "\n" << fighter.name << " is knocked down!\n";
        }
        if (rules.surviveRounds > 0 && turnsTaken >= rules.surviveRounds) break;
        if (rules.endWhenKiLow && fighter.ki < 10) break;
        if (rules.endBelowHalf && fighter.health < fighter.maxHealth / 2) break;

        current = (current + 1) % team.size();
    }

    delete enemy;
}