// ============================================================================
//  SHADOWBOUND - A Text-Based RPG using C++ Object-Oriented Programming
//  Single-file version (compatible with Dev-C++ / old compilers, no C++11 needed)
//
//  OOP concepts used:
//    Classes/Objects : Enemy, Item, Quest, Location, Character, Game
//    Encapsulation   : private/protected data + getters and controlled mutators
//    Inheritance     : Warrior/Mage/Rogue -> Character ; Potion/ManaPotion/Weapon -> Item
//    Polymorphism    : specialAbility(), use(), applyLevelGains() are virtual
//    Abstraction     : Character and Item are abstract base classes
//    Composition     : Character has an Inventory, Inventory has Items,
//                      Game has Locations, Quests and a Character
// ============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

const char* SAVE_FILE = "shadowbound_save.txt";

// ----------------------------------------------------------------------------
//  Utility functions
// ----------------------------------------------------------------------------
string toStr(int v)
{
    ostringstream o;
    o << v;
    return o.str();
}

int randRange(int lo, int hi)
{
    return lo + rand() % (hi - lo + 1);
}

int calcDamage(int atk, int def)
{
    int d = atk - def / 2 + randRange(-2, 3);
    return d < 1 ? 1 : d;
}

void printLine()
{
    cout << "------------------------------------------\n";
}

void waitEnter()
{
    cout << "\n[Press Enter to continue]";
    string s;
    getline(cin, s);
}

// Reads an integer between lo and hi (inclusive), re-asks on bad input.
int readInt(const string& prompt, int lo, int hi)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            exit(0); // input closed
        char* end;
        long v = strtol(line.c_str(), &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\r') ++end;
        if (end != line.c_str() && *end == '\0' && v >= lo && v <= hi)
            return (int)v;
        cout << "Invalid choice. Enter a number from " << lo << " to " << hi << ".\n";
    }
}

string stripCR(string s)
{
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == '\n'))
        s.erase(s.size() - 1);
    return s;
}

// ----------------------------------------------------------------------------
//  Enemy
// ----------------------------------------------------------------------------
class Enemy
{
private:
    string name;
    int hp, maxHp, attack, defense, expReward, goldReward;
    bool boss;

public:
    Enemy(const string& n, int h, int a, int d, int e, int g, bool isBoss = false)
        : name(n), hp(h), maxHp(h), attack(a), defense(d),
          expReward(e), goldReward(g), boss(isBoss) {}

    const string& getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    int getExpReward() const { return expReward; }
    int getGoldReward() const { return goldReward; }
    bool isBoss() const { return boss; }
    bool isAlive() const { return hp > 0; }

    void takeDamage(int d)
    {
        hp -= d;
        if (hp < 0) hp = 0;
    }
};

// ----------------------------------------------------------------------------
//  Items (abstract base + concrete types)
// ----------------------------------------------------------------------------
class Character; // forward declaration

class Item
{
protected:
    string name;
    string description;

public:
    Item(const string& n, const string& d) : name(n), description(d) {}
    virtual ~Item() {}

    const string& getName() const { return name; }
    const string& getDescription() const { return description; }

    // Returns true if the item was consumed.
    virtual bool use(Character& c) = 0;
    virtual int getTypeId() const = 0;  // used for save/load
    virtual int getValue() const = 0;   // used for save/load
};

class Potion : public Item
{
private:
    int healAmount;

public:
    Potion(const string& n, int heal)
        : Item(n, "Restores " + toStr(heal) + " HP"), healAmount(heal) {}
    bool use(Character& c);
    int getTypeId() const { return 1; }
    int getValue() const { return healAmount; }
};

class ManaPotion : public Item
{
private:
    int mpAmount;

public:
    ManaPotion(const string& n, int mpAmt)
        : Item(n, "Restores " + toStr(mpAmt) + " MP"), mpAmount(mpAmt) {}
    bool use(Character& c);
    int getTypeId() const { return 2; }
    int getValue() const { return mpAmount; }
};

class Weapon : public Item
{
private:
    int attackBonus;

public:
    Weapon(const string& n, int bonus)
        : Item(n, "+" + toStr(bonus) + " attack when equipped"), attackBonus(bonus) {}
    bool use(Character& c);
    int getTypeId() const { return 3; }
    int getValue() const { return attackBonus; }
};

// ----------------------------------------------------------------------------
//  Inventory (composition: owns its items)
// ----------------------------------------------------------------------------
class Inventory
{
private:
    vector<Item*> items;
    Inventory(const Inventory&);            // non-copyable (owns raw pointers)
    Inventory& operator=(const Inventory&);

public:
    Inventory() {}
    ~Inventory()
    {
        for (size_t i = 0; i < items.size(); ++i)
            delete items[i];
    }

    void add(Item* it) { items.push_back(it); }

    Item* removeAt(int i)
    {
        Item* it = items[i];
        items.erase(items.begin() + i);
        return it;
    }

    int size() const { return (int)items.size(); }
    Item* get(int i) const { return items[i]; }

    void display() const
    {
        for (size_t i = 0; i < items.size(); ++i)
            cout << (i + 1) << ". " << items[i]->getName()
                 << " - " << items[i]->getDescription() << "\n";
    }
};

// ----------------------------------------------------------------------------
//  Character (abstract base class)
// ----------------------------------------------------------------------------
class Character
{
protected:
    string name;
    int level, hp, maxHp, mp, maxMp, attack, defense, exp, gold, weaponBonus;
    Inventory inventory;

    // Each class grows differently (polymorphism).
    virtual void applyLevelGains() = 0;

public:
    Character(const string& n)
        : name(n), level(1), hp(1), maxHp(1), mp(0), maxMp(0),
          attack(1), defense(0), exp(0), gold(30), weaponBonus(0) {}
    virtual ~Character() {}

    // --- abstract interface ---
    virtual string getClassName() const = 0;
    virtual int getClassId() const = 0;
    virtual string specialName() const = 0;
    virtual int specialCost() const = 0;
    // Returns damage dealt, or -1 if the ability could not be used.
    virtual int specialAbility(Enemy& target) = 0;

    // --- getters ---
    const string& getName() const { return name; }
    int getLevel() const { return level; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getMp() const { return mp; }
    int getMaxMp() const { return maxMp; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    int getExp() const { return exp; }
    int getGold() const { return gold; }
    int getWeaponBonus() const { return weaponBonus; }
    int expToNext() const { return level * 50; }
    bool isAlive() const { return hp > 0; }
    Inventory& getInventory() { return inventory; }

    // --- controlled modifiers ---
    void takeDamage(int d)
    {
        hp -= d;
        if (hp < 0) hp = 0;
    }

    int heal(int amount)
    {
        int before = hp;
        hp += amount;
        if (hp > maxHp) hp = maxHp;
        return hp - before;
    }

    int restoreMp(int amount)
    {
        int before = mp;
        mp += amount;
        if (mp > maxMp) mp = maxMp;
        return mp - before;
    }

    bool spendMp(int amount)
    {
        if (mp < amount) return false;
        mp -= amount;
        return true;
    }

    void addGold(int g) { gold += g; }

    bool spendGold(int g)
    {
        if (gold < g) return false;
        gold -= g;
        return true;
    }

    void loseHalfGold() { gold /= 2; }

    void fullRestore()
    {
        hp = maxHp;
        mp = maxMp;
    }

    bool equipWeapon(int bonus, const string& weaponName)
    {
        if (bonus <= weaponBonus)
        {
            cout << weaponName << " (+" << bonus << ") is not better than your current weapon (+"
                 << weaponBonus << ").\n";
            return false;
        }
        attack = attack - weaponBonus + bonus;
        weaponBonus = bonus;
        cout << "You equip " << weaponName << ". Attack is now " << attack << ".\n";
        return true;
    }

    void gainExp(int amount)
    {
        exp += amount;
        cout << "You gain " << amount << " EXP.\n";
        while (exp >= expToNext())
        {
            exp -= expToNext();
            ++level;
            applyLevelGains();
            hp = maxHp;
            mp = maxMp;
            cout << "*** LEVEL UP! You are now level " << level << "! HP/MP restored. ***\n";
        }
    }

    // Used by Game::loadGame to rebuild saved stats.
    void restore(int lvl, int h, int mh, int m, int mm, int atk, int def, int e, int g, int wb)
    {
        level = lvl; hp = h; maxHp = mh; mp = m; maxMp = mm;
        attack = atk; defense = def; exp = e; gold = g; weaponBonus = wb;
    }

    void basicAttack(Enemy& target)
    {
        int d = calcDamage(attack, target.getDefense());
        target.takeDamage(d);
        cout << name << " attacks " << target.getName() << " for " << d << " damage.\n";
    }

    void displayStatus() const
    {
        printLine();
        cout << name << " the " << getClassName() << "  (Level " << level << ")\n";
        cout << "HP: " << hp << "/" << maxHp << "   MP: " << mp << "/" << maxMp << "\n";
        cout << "Attack: " << attack << "   Defense: " << defense << "\n";
        cout << "EXP: " << exp << "/" << expToNext() << "   Gold: " << gold << "\n";
        printLine();
    }
};

// ----------------------------------------------------------------------------
//  Concrete character classes
// ----------------------------------------------------------------------------
class Warrior : public Character
{
protected:
    void applyLevelGains() { maxHp += 15; maxMp += 3; attack += 3; defense += 2; }

public:
    Warrior(const string& n) : Character(n)
    {
        maxHp = hp = 120; maxMp = mp = 20; attack = 12; defense = 8;
    }
    string getClassName() const { return "Warrior"; }
    int getClassId() const { return 1; }
    string specialName() const { return "Power Strike"; }
    int specialCost() const { return 10; }
    int specialAbility(Enemy& target)
    {
        if (!spendMp(specialCost())) { cout << "Not enough MP!\n"; return -1; }
        int d = calcDamage(attack * 2, target.getDefense());
        target.takeDamage(d);
        cout << name << " unleashes a mighty Power Strike for " << d << " damage!\n";
        return d;
    }
};

class Mage : public Character
{
protected:
    void applyLevelGains() { maxHp += 8; maxMp += 8; attack += 2; defense += 1; }

public:
    Mage(const string& n) : Character(n)
    {
        maxHp = hp = 80; maxMp = mp = 60; attack = 7; defense = 3;
    }
    string getClassName() const { return "Mage"; }
    int getClassId() const { return 2; }
    string specialName() const { return "Fireball"; }
    int specialCost() const { return 15; }
    int specialAbility(Enemy& target)
    {
        if (!spendMp(specialCost())) { cout << "Not enough MP!\n"; return -1; }
        int d = attack * 2 + 8 + randRange(0, 4); // ignores defense
        target.takeDamage(d);
        cout << name << " hurls a Fireball for " << d << " damage (ignores armor)!\n";
        return d;
    }
};

class Rogue : public Character
{
protected:
    void applyLevelGains() { maxHp += 10; maxMp += 4; attack += 3; defense += 1; }

public:
    Rogue(const string& n) : Character(n)
    {
        maxHp = hp = 95; maxMp = mp = 30; attack = 10; defense = 5;
    }
    string getClassName() const { return "Rogue"; }
    int getClassId() const { return 3; }
    string specialName() const { return "Backstab"; }
    int specialCost() const { return 10; }
    int specialAbility(Enemy& target)
    {
        if (!spendMp(specialCost())) { cout << "Not enough MP!\n"; return -1; }
        int d = calcDamage(attack + 4, target.getDefense());
        if (rand() % 100 < 50)
        {
            d *= 2;
            cout << "CRITICAL HIT! ";
        }
        target.takeDamage(d);
        cout << name << " Backstabs for " << d << " damage!\n";
        return d;
    }
};

Character* makeCharacter(int classId, const string& name)
{
    switch (classId)
    {
        case 1: return new Warrior(name);
        case 2: return new Mage(name);
        case 3: return new Rogue(name);
    }
    return NULL;
}

// ----------------------------------------------------------------------------
//  Item::use implementations (need full Character definition)
// ----------------------------------------------------------------------------
bool Potion::use(Character& c)
{
    int healed = c.heal(healAmount);
    cout << "You drink the " << name << " and recover " << healed << " HP.\n";
    return true;
}

bool ManaPotion::use(Character& c)
{
    int got = c.restoreMp(mpAmount);
    cout << "You drink the " << name << " and recover " << got << " MP.\n";
    return true;
}

bool Weapon::use(Character& c)
{
    return c.equipWeapon(attackBonus, name);
}

Item* makeItem(int typeId, const string& name, int value)
{
    switch (typeId)
    {
        case 1: return new Potion(name, value);
        case 2: return new ManaPotion(name, value);
        case 3: return new Weapon(name, value);
    }
    return NULL;
}

// ----------------------------------------------------------------------------
//  Quest
// ----------------------------------------------------------------------------
class Quest
{
private:
    string title, description;
    int targetLocation;
    bool bossOnly;
    int required, progress;
    int rewardExp, rewardGold;
    int unlocksLocation; // -1 = none
    bool completed;

public:
    Quest(const string& t, const string& d, int loc, bool boss, int req,
          int rExp, int rGold, int unlock)
        : title(t), description(d), targetLocation(loc), bossOnly(boss),
          required(req), progress(0), rewardExp(rExp), rewardGold(rGold),
          unlocksLocation(unlock), completed(false) {}

    const string& getTitle() const { return title; }
    const string& getDescription() const { return description; }
    int getRequired() const { return required; }
    int getProgress() const { return progress; }
    int getRewardExp() const { return rewardExp; }
    int getRewardGold() const { return rewardGold; }
    int getUnlocks() const { return unlocksLocation; }
    bool isCompleted() const { return completed; }

    void setState(int p, bool c) { progress = p; completed = c; }

    // 0 = not relevant, 1 = progress made, 2 = quest completed
    int registerKill(int loc, bool boss)
    {
        if (completed || loc != targetLocation) return 0;
        if (bossOnly && !boss) return 0;
        ++progress;
        if (progress >= required)
        {
            completed = true;
            return 2;
        }
        return 1;
    }
};

// ----------------------------------------------------------------------------
//  Location
// ----------------------------------------------------------------------------
struct EnemyTemplate
{
    string name;
    int hp, attack, defense, expReward, goldReward;
};

class Location
{
private:
    string name, description;
    bool unlocked, safe, bossHere;
    int lootTier;
    vector<EnemyTemplate> enemies;

public:
    Location(const string& n, const string& d, bool startUnlocked,
             bool safeZone, bool hasBoss, int tier)
        : name(n), description(d), unlocked(startUnlocked),
          safe(safeZone), bossHere(hasBoss), lootTier(tier) {}

    void addEnemy(const string& n, int hp, int atk, int def, int e, int g)
    {
        EnemyTemplate t;
        t.name = n; t.hp = hp; t.attack = atk; t.defense = def;
        t.expReward = e; t.goldReward = g;
        enemies.push_back(t);
    }

    const string& getName() const { return name; }
    const string& getDescription() const { return description; }
    bool isUnlocked() const { return unlocked; }
    bool isSafe() const { return safe; }
    bool hasBoss() const { return bossHere; }
    int getLootTier() const { return lootTier; }
    void setUnlocked(bool u) { unlocked = u; }

    Enemy spawnEnemy() const
    {
        const EnemyTemplate& t = enemies[rand() % enemies.size()];
        return Enemy(t.name, t.hp, t.attack, t.defense, t.expReward, t.goldReward);
    }

    Enemy spawnBoss() const
    {
        return Enemy("Shadow Lord", 300, 24, 12, 300, 300, true);
    }
};

// ----------------------------------------------------------------------------
//  Game (ties everything together)
// ----------------------------------------------------------------------------
class Game
{
private:
    Character* player;
    vector<Location> locations;
    vector<Quest> quests;
    int currentLoc;
    int questIndex;
    bool gameWon;

    // ---------------- world setup ----------------
    void initWorld()
    {
        locations.clear();
        quests.clear();

        // 0: Village
        locations.push_back(Location("Eldoria Village",
            "A quiet village. You can rest and shop here.", true, true, false, 0));

        // 1: Forest
        Location forest("Whispering Forest",
            "Tall trees whisper secrets in the dark.", true, false, false, 1);
        forest.addEnemy("Wolf", 30, 8, 2, 15, 8);
        forest.addEnemy("Bandit", 35, 9, 3, 18, 12);
        locations.push_back(forest);

        // 2: Mine
        Location mine("Abandoned Mine",
            "Rusty tracks lead into the dark tunnels.", false, false, false, 2);
        mine.addEnemy("Cave Goblin", 50, 12, 4, 25, 15);
        mine.addEnemy("Rock Golem", 70, 14, 8, 35, 20);
        locations.push_back(mine);

        // 3: Swamp
        Location swamp("Cursed Swamp",
            "A thick fog hides things that should stay hidden.", false, false, false, 3);
        swamp.addEnemy("Bog Witch", 80, 17, 5, 45, 25);
        swamp.addEnemy("Swamp Troll", 110, 19, 9, 60, 35);
        locations.push_back(swamp);

        // 4: Shadow Keep
        Location keep("Shadow Keep",
            "The dark fortress of the Shadow Lord.", false, false, true, 4);
        keep.addEnemy("Shadow Knight", 130, 22, 12, 80, 45);
        keep.addEnemy("Wraith", 100, 25, 8, 75, 40);
        locations.push_back(keep);

        // Quests (completed in order)
        quests.push_back(Quest("Wolves of the Forest",
            "Defeat 3 enemies in the Whispering Forest.", 1, false, 3, 40, 30, 2));
        quests.push_back(Quest("Clear the Mine",
            "Defeat 4 enemies in the Abandoned Mine.", 2, false, 4, 80, 60, 3));
        quests.push_back(Quest("Cleanse the Swamp",
            "Defeat 4 enemies in the Cursed Swamp.", 3, false, 4, 150, 100, 4));
        quests.push_back(Quest("Slay the Shadow Lord",
            "Defeat the Shadow Lord in Shadow Keep.", 4, true, 1, 500, 500, -1));

        currentLoc = 0;
        questIndex = 0;
        gameWon = false;
    }

    // ---------------- items & loot ----------------
    Item* generateLoot(int tier)
    {
        static const char* weaponNames[] = {
            "Hunter's Dagger", "Miner's Pickaxe", "Swamp Spear", "Shadow Edge"
        };
        if (tier < 1) tier = 1;
        if (tier > 4) tier = 4;
        int r = randRange(1, 100);
        if (r <= 55) return new Potion("Health Potion", 30 + 10 * tier);
        if (r <= 80) return new ManaPotion("Mana Potion", 20 + 8 * tier);
        return new Weapon(weaponNames[tier - 1], tier * 2);
    }

    bool useItemMenu()
    {
        Inventory& inv = player->getInventory();
        if (inv.size() == 0)
        {
            cout << "Your inventory is empty.\n";
            return false;
        }
        inv.display();
        cout << "0. Cancel\n";
        int c = readInt("Use which item? ", 0, inv.size());
        if (c == 0) return false;
        Item* it = inv.get(c - 1);
        bool consumed = it->use(*player);
        if (consumed)
            delete inv.removeAt(c - 1);
        return consumed;
    }

    // ---------------- combat ----------------
    // returns 0 = player died, 1 = enemy defeated, 2 = fled
    int combat(Enemy& enemy)
    {
        cout << "\n!!! A " << enemy.getName() << " appears! !!!\n";
        while (player->isAlive() && enemy.isAlive())
        {
            printLine();
            cout << player->getName() << "  HP " << player->getHp() << "/" << player->getMaxHp()
                 << "  MP " << player->getMp() << "/" << player->getMaxMp() << "\n";
            cout << enemy.getName() << "  HP " << enemy.getHp() << "/" << enemy.getMaxHp() << "\n";
            cout << "1. Attack\n";
            cout << "2. " << player->specialName() << " (" << player->specialCost() << " MP)\n";
            cout << "3. Use item\n";
            cout << "4. Flee\n";
            int c = readInt("> ", 1, 4);

            bool acted = false;
            if (c == 1)
            {
                player->basicAttack(enemy);
                acted = true;
            }
            else if (c == 2)
            {
                if (player->specialAbility(enemy) >= 0) acted = true;
            }
            else if (c == 3)
            {
                acted = useItemMenu();
            }
            else
            {
                if (enemy.isBoss())
                {
                    cout << "There is no escape from the Shadow Lord!\n";
                    acted = true;
                }
                else if (rand() % 100 < 50)
                {
                    cout << "You escaped!\n";
                    return 2;
                }
                else
                {
                    cout << "You failed to flee!\n";
                    acted = true;
                }
            }

            if (!acted) continue;
            if (!enemy.isAlive()) break;

            int d = calcDamage(enemy.getAttack(), player->getDefense());
            player->takeDamage(d);
            cout << enemy.getName() << " hits " << player->getName() << " for " << d << " damage.\n";
        }

        if (!player->isAlive()) return 0;

        cout << "\nYou defeated the " << enemy.getName() << "!\n";
        player->addGold(enemy.getGoldReward());
        cout << "You loot " << enemy.getGoldReward() << " gold.\n";
        player->gainExp(enemy.getExpReward());
        if (rand() % 100 < 20)
        {
            Item* drop = generateLoot(locations[currentLoc].getLootTier());
            cout << "The enemy dropped: " << drop->getName() << "!\n";
            player->getInventory().add(drop);
        }
        return 1;
    }

    void handleDeath()
    {
        cout << "\nYou have fallen in battle...\n";
        cout << "You wake up in Eldoria Village, wounded and robbed of half your gold.\n";
        player->loseHalfGold();
        player->heal(player->getMaxHp() / 2);
        currentLoc = 0;
    }

    void handleKill(bool wasBoss)
    {
        if (questIndex >= (int)quests.size()) return;
        Quest& q = quests[questIndex];
        int res = q.registerKill(currentLoc, wasBoss);
        if (res == 1)
        {
            cout << "[Quest] " << q.getTitle() << ": "
                 << q.getProgress() << "/" << q.getRequired() << "\n";
        }
        else if (res == 2)
        {
            printLine();
            cout << "*** QUEST COMPLETE: " << q.getTitle() << " ***\n";
            cout << "Reward: " << q.getRewardExp() << " EXP, " << q.getRewardGold() << " gold.\n";
            player->addGold(q.getRewardGold());
            player->gainExp(q.getRewardExp());
            if (q.getUnlocks() >= 0)
            {
                locations[q.getUnlocks()].setUnlocked(true);
                cout << "New area unlocked: " << locations[q.getUnlocks()].getName() << "!\n";
            }
            else
            {
                gameWon = true;
            }
            ++questIndex;
            printLine();
        }
    }

    void fight(Enemy& e)
    {
        int result = combat(e);
        if (result == 0) handleDeath();
        else if (result == 1) handleKill(e.isBoss());
    }

    // ---------------- menu actions ----------------
    void explore()
    {
        Location& loc = locations[currentLoc];
        if (loc.isSafe())
        {
            cout << "It is safe here. Travel somewhere to find adventure.\n";
            return;
        }
        int roll = randRange(1, 100);
        if (roll <= 60)
        {
            Enemy e = loc.spawnEnemy();
            fight(e);
        }
        else if (roll <= 82)
        {
            Item* it = generateLoot(loc.getLootTier());
            cout << "You search the area and find: " << it->getName() << "!\n";
            player->getInventory().add(it);
        }
        else if (roll <= 92)
        {
            int g = randRange(5, 15) * loc.getLootTier();
            player->addGold(g);
            cout << "You find a pouch with " << g << " gold.\n";
        }
        else
        {
            cout << "You wander around but find nothing of interest.\n";
        }
    }

    void travel()
    {
        cout << "\nWhere do you want to go?\n";
        for (size_t i = 0; i < locations.size(); ++i)
        {
            cout << (i + 1) << ". " << locations[i].getName();
            if (!locations[i].isUnlocked()) cout << " [LOCKED]";
            if ((int)i == currentLoc) cout << " (you are here)";
            cout << "\n";
        }
        cout << "0. Cancel\n";
        int c = readInt("> ", 0, (int)locations.size());
        if (c == 0) return;
        int idx = c - 1;
        if (idx == currentLoc) { cout << "You are already here.\n"; return; }
        if (!locations[idx].isUnlocked())
        {
            cout << "That area is locked. Complete quests to unlock it.\n";
            return;
        }
        currentLoc = idx;
        cout << "\nYou travel to " << locations[idx].getName() << ".\n";
        cout << locations[idx].getDescription() << "\n";
    }

    void showInventory()
    {
        cout << "\nGold: " << player->getGold() << "\n";
        cout << "--- Inventory ---\n";
        while (player->getInventory().size() > 0 && useItemMenu())
        {
            cout << "\n--- Inventory ---\n";
        }
        if (player->getInventory().size() == 0)
            cout << "(empty)\n";
    }

    void showQuests()
    {
        cout << "\n--- Quests ---\n";
        for (int i = 0; i < (int)quests.size(); ++i)
        {
            const Quest& q = quests[i];
            if (q.isCompleted())
                cout << "[DONE]   " << q.getTitle() << "\n";
            else if (i == questIndex)
                cout << "[ACTIVE] " << q.getTitle() << " - " << q.getDescription()
                     << " (" << q.getProgress() << "/" << q.getRequired() << ")\n";
            else
                cout << "[LOCKED] ???\n";
        }
    }

    void rest()
    {
        if (currentLoc != 0) { cout << "You can only rest in the village.\n"; return; }
        const int cost = 10;
        if (!player->spendGold(cost))
        {
            cout << "The inn costs " << cost << " gold. You cannot afford it.\n";
            return;
        }
        player->fullRestore();
        cout << "You rest at the inn. HP and MP fully restored. (-" << cost << " gold)\n";
    }

    void shop()
    {
        if (currentLoc != 0) { cout << "The shop is only in the village.\n"; return; }
        while (true)
        {
            cout << "\n--- Village Shop --- (Gold: " << player->getGold() << ")\n";
            cout << "1. Health Potion (+40 HP)   20g\n";
            cout << "2. Mana Potion (+30 MP)     25g\n";
            cout << "3. Iron Sword (+3 attack)   60g\n";
            cout << "4. Steel Sword (+6 attack) 150g\n";
            cout << "0. Leave\n";
            int c = readInt("> ", 0, 4);
            if (c == 0) return;
            int cost = 0;
            Item* it = NULL;
            if (c == 1) { cost = 20;  it = new Potion("Health Potion", 40); }
            else if (c == 2) { cost = 25;  it = new ManaPotion("Mana Potion", 30); }
            else if (c == 3) { cost = 60;  it = new Weapon("Iron Sword", 3); }
            else { cost = 150; it = new Weapon("Steel Sword", 6); }

            if (player->spendGold(cost))
            {
                player->getInventory().add(it);
                cout << "You bought " << it->getName() << ".\n";
            }
            else
            {
                cout << "Not enough gold.\n";
                delete it;
            }
        }
    }

    void challengeBoss()
    {
        Location& loc = locations[currentLoc];
        if (!loc.hasBoss())
        {
            cout << "There is no boss here.\n";
            return;
        }
        cout << "\nYou stride into the throne room...\n";
        Enemy boss = loc.spawnBoss();
        fight(boss);
    }

    // ---------------- save / load ----------------
    bool saveGame()
    {
        ofstream f(SAVE_FILE);
        if (!f) return false;
        f << "SHADOWBOUND_SAVE_V1\n";
        f << player->getClassId() << "\n";
        f << player->getName() << "\n";
        f << player->getLevel() << " " << player->getHp() << " " << player->getMaxHp() << " "
          << player->getMp() << " " << player->getMaxMp() << " " << player->getAttack() << " "
          << player->getDefense() << " " << player->getExp() << " " << player->getGold() << " "
          << player->getWeaponBonus() << "\n";
        f << currentLoc << " " << questIndex << "\n";
        f << locations.size();
        for (size_t i = 0; i < locations.size(); ++i)
            f << " " << (locations[i].isUnlocked() ? 1 : 0);
        f << "\n";
        f << quests.size();
        for (size_t i = 0; i < quests.size(); ++i)
            f << " " << quests[i].getProgress() << " " << (quests[i].isCompleted() ? 1 : 0);
        f << "\n";
        Inventory& inv = player->getInventory();
        f << inv.size() << "\n";
        for (int i = 0; i < inv.size(); ++i)
        {
            f << inv.get(i)->getTypeId() << " " << inv.get(i)->getValue() << "\n";
            f << inv.get(i)->getName() << "\n";
        }
        return f.good();
    }

    bool loadGame()
    {
        ifstream f(SAVE_FILE);
        if (!f)
        {
            cout << "No save file found.\n";
            return false;
        }
        string header;
        getline(f, header);
        if (stripCR(header) != "SHADOWBOUND_SAVE_V1")
        {
            cout << "Save file is not valid.\n";
            return false;
        }

        int classId;
        f >> classId;
        f.ignore(10000, '\n');
        string name;
        getline(f, name);
        name = stripCR(name);

        int lvl, hp, maxHp, mp, maxMp, atk, def, ex, gold, wb;
        f >> lvl >> hp >> maxHp >> mp >> maxMp >> atk >> def >> ex >> gold >> wb;

        int loc, qi;
        f >> loc >> qi;

        int nl;
        f >> nl;
        if (!f || nl != (int)locations.size() || loc < 0 || loc >= nl)
        {
            cout << "Save file is corrupted.\n";
            return false;
        }
        vector<int> unl(nl);
        for (int i = 0; i < nl; ++i) f >> unl[i];

        int nq;
        f >> nq;
        if (!f || nq != (int)quests.size() || qi < 0 || qi > nq)
        {
            cout << "Save file is corrupted.\n";
            return false;
        }
        vector<int> prog(nq), comp(nq);
        for (int i = 0; i < nq; ++i) f >> prog[i] >> comp[i];

        int ic;
        f >> ic;
        f.ignore(10000, '\n');
        if (!f || ic < 0 || classId < 1 || classId > 3)
        {
            cout << "Save file is corrupted.\n";
            return false;
        }

        Character* p = makeCharacter(classId, name);
        for (int i = 0; i < ic; ++i)
        {
            int t, v;
            f >> t >> v;
            f.ignore(10000, '\n');
            string iname;
            getline(f, iname);
            iname = stripCR(iname);
            Item* it = f ? makeItem(t, iname, v) : NULL;
            if (!it)
            {
                delete p;
                cout << "Save file is corrupted.\n";
                return false;
            }
            p->getInventory().add(it);
        }

        // everything read OK -> commit
        p->restore(lvl, hp, maxHp, mp, maxMp, atk, def, ex, gold, wb);
        delete player;
        player = p;
        currentLoc = loc;
        questIndex = qi;
        for (int i = 0; i < nl; ++i) locations[i].setUnlocked(unl[i] != 0);
        for (int i = 0; i < nq; ++i) quests[i].setState(prog[i], comp[i] != 0);
        gameWon = false;
        cout << "Game loaded. Welcome back, " << player->getName() << "!\n";
        return true;
    }

    // ---------------- game flow ----------------
    void createCharacter()
    {
        cout << "\nEnter your hero's name: ";
        string name;
        getline(cin, name);
        name = stripCR(name);
        if (name.empty()) name = "Hero";

        cout << "\nChoose your class:\n";
        cout << "1. Warrior - HP 120, MP 20, ATK 12, DEF 8   (Power Strike)\n";
        cout << "2. Mage    - HP 80,  MP 60, ATK 7,  DEF 3   (Fireball, ignores armor)\n";
        cout << "3. Rogue   - HP 95,  MP 30, ATK 10, DEF 5   (Backstab, may crit)\n";
        int c = readInt("> ", 1, 3);

        delete player;
        player = makeCharacter(c, name);
        player->getInventory().add(new Potion("Health Potion", 40));
        player->getInventory().add(new Potion("Health Potion", 40));
        player->getInventory().add(new ManaPotion("Mana Potion", 30));

        initWorld();

        cout << "\nThe Shadow Lord has cast darkness over the land of Eldoria.\n";
        cout << "Only a hero can push back the shadows... " << player->getName()
             << " the " << player->getClassName() << ", your journey begins!\n";
    }

    void showMenu()
    {
        printLine();
        cout << "Location: " << locations[currentLoc].getName()
             << "   HP " << player->getHp() << "/" << player->getMaxHp()
             << "   MP " << player->getMp() << "/" << player->getMaxMp()
             << "   Gold " << player->getGold() << "\n";
        printLine();
        cout << "1. Explore\n";
        cout << "2. Travel\n";
        cout << "3. Inventory\n";
        cout << "4. Character status\n";
        cout << "5. Quests\n";
        cout << "6. Rest at inn (village, 10g)\n";
        cout << "7. Shop (village)\n";
        if (locations[currentLoc].hasBoss())
            cout << "8. Challenge the Shadow Lord\n";
        else
            cout << "8. (no boss here)\n";
        cout << "9. Save game\n";
        cout << "0. Quit\n";
    }

    void mainLoop()
    {
        while (!gameWon)
        {
            showMenu();
            int c = readInt("> ", 0, 9);
            switch (c)
            {
                case 1: explore(); break;
                case 2: travel(); break;
                case 3: showInventory(); break;
                case 4: player->displayStatus(); break;
                case 5: showQuests(); break;
                case 6: rest(); break;
                case 7: shop(); break;
                case 8: challengeBoss(); break;
                case 9:
                    if (saveGame()) cout << "Game saved to " << SAVE_FILE << ".\n";
                    else cout << "Could not write save file!\n";
                    break;
                case 0:
                    cout << "Save before quitting? 1. Yes  2. No\n";
                    if (readInt("> ", 1, 2) == 1)
                    {
                        if (saveGame()) cout << "Game saved.\n";
                        else cout << "Could not write save file!\n";
                    }
                    cout << "Farewell, adventurer.\n";
                    return;
            }
            if (!player->isAlive()) break; // safety
        }

        if (gameWon)
        {
            cout << "\n==========================================\n";
            cout << " The Shadow Lord falls. Light returns to Eldoria!\n";
            cout << " " << player->getName() << " the " << player->getClassName()
                 << " (Level " << player->getLevel() << ") is a legend.\n";
            cout << " *** YOU WIN - THANKS FOR PLAYING! ***\n";
            cout << "==========================================\n";
        }
    }

public:
    Game() : player(NULL), currentLoc(0), questIndex(0), gameWon(false)
    {
        initWorld();
    }

    ~Game() { delete player; }

    void run()
    {
        cout << "==========================================\n";
        cout << "        S H A D O W B O U N D\n";
        cout << "     A Text-Based Fantasy RPG\n";
        cout << "==========================================\n";
        while (true)
        {
            cout << "\n1. New game\n2. Load game\n0. Exit\n";
            int c = readInt("> ", 0, 2);
            if (c == 0) return;
            if (c == 1)
            {
                createCharacter();
                mainLoop();
                return;
            }
            if (c == 2)
            {
                if (loadGame())
                {
                    mainLoop();
                    return;
                }
            }
        }
    }
};

// ----------------------------------------------------------------------------
int main()
{
    srand((unsigned int)time(NULL));
    Game game;
    game.run();
    return 0;
}
