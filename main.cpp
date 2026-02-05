#include <iostream>
#include <string>
#include <stdexcept>
#include <random>

using namespace std;

class Character
{
protected:
    string name;
    int hp, attack, strongAttack, defense, potions;

public:
    Character(string n, int h, int a, int sa, int d, int p)
        : name(n), hp(h), attack(a), strongAttack(sa), defense(d), potions(p) {}

    virtual ~Character() {}

    // Methods to check and consume resources
    int useMove(int choice)
    {
        if (choice == 1)
        {
            if (attack <= 0)
                throw runtime_error("No basic attacks!");
            attack--;
            return 10;
        }
        if (choice == 2)
        {
            if (strongAttack <= 0)
                throw runtime_error("No strong attacks!");
            strongAttack--;
            return 20;
        }
        if (choice == 3)
        {
            if (defense <= 0)
                throw runtime_error("No defense moves!");
            defense--;
            return 0;
        }
        if (choice == 4)
        {
            if (potions <= 0)
                throw runtime_error("No potions!");
            potions--;
            hp += 20;
            return -1;
        }
        return 0;
    }

    void takeDamage(int dmg)
    {
        hp -= dmg;
        if (hp < 0)
            hp = 0;
    }

    // Accessors
    int getHP() const { return hp; }
    string getName() const { return name; }
    bool hasActionsLeft() const { return (attack > 0 || strongAttack > 0 || defense > 0 || potions > 0); }

    // Task 2: Operator Overloading
    bool operator>(const Character &other) const { return this->hp > other.hp; }

    // Task 2: Friend Function
    friend void showStats(const Character &c);
};

void showStats(const Character &c)
{
    cout << "[" << c.name << "] HP: " << c.hp << " | Atk: " << c.attack
         << " | S.Atk: " << c.strongAttack << " | Def: " << c.defense << " | Pot: " << c.potions << endl;
}

// Task 2: Template Function
template <typename T1, typename T2>
void displaySummary(const T1 &hero, const T2 &monster)
{
    cout << "\n------------------------------------------------------------" << endl;
    showStats(hero);
    showStats(monster);
    cout << "------------------------------------------------------------" << endl;
}

class Hero : public Character
{
public:
    Hero(string n) : Character(n, 100, 4, 5, 3, 3) {}
};
class Monster : public Character
{
public:
    Monster(string n) : Character(n, 100, 4, 5, 3, 3) {}
};

int main()
{
    Hero hero("Hero");
    Monster monster("Monster");
    static mt19937 rng(random_device{}());

    cout << "=== SIMULTANEOUS BATTLE START ===\n";

    while (hero.hasActionsLeft() || monster.hasActionsLeft())
    {
        displaySummary(hero, monster);

        int hChoice = 0, mChoice = 0;
        int hDmg = 0, mDmg = 0;

        // 1. Get Hero Choice
        while (hero.hasActionsLeft())
        {
            cout << "Your Move (1:Atk 2:Str 3:Def 4:Pot): ";
            try
            {
                cin >> hChoice;
                hDmg = hero.useMove(hChoice); // This consumes the charge
                break;
            }
            catch (exception &e)
            {
                cout << "Error: " << e.what() << " Try again.\n";
                cin.clear();
                cin.ignore(100, '\n');
            }
        }

        // 2. Get Monster Choice (Secretly)
        if (monster.hasActionsLeft())
        {
            bool mOk = false;
            while (!mOk)
            {
                mChoice = uniform_int_distribution<int>(1, 4)(rng);
                try
                {
                    mDmg = monster.useMove(mChoice);
                    mOk = true;
                }
                catch (...)
                {
                }
            }
        }

        // 3. RESOLUTION PHASE (The logic you asked for)
        cout << "\n--- RESOLUTION ---" << endl;

        // Check if Hero Defended Monster
        if (hChoice == 3 && (mChoice == 1 || mChoice == 2))
        {
            mDmg /= 2;
            cout << ">> You defended! Monster's damage halved to " << mDmg << endl;
        }

        // Check if Monster Defended Hero
        if (mChoice == 3 && (hChoice == 1 || hChoice == 2))
        {
            hDmg /= 2;
            cout << ">> Monster defended! Your damage halved to " << hDmg << endl;
        }

        // Apply Damage
        if (hDmg > 0)
        {
            cout << ">> Hero deals " << hDmg << " to Monster." << endl;
            monster.takeDamage(hDmg);
        }
        else if (hChoice == 4)
            cout << ">> Hero used a Potion." << endl;
        else if (hChoice == 3)
            cout << ">> Hero braced for impact." << endl;

        if (mDmg > 0)
        {
            cout << ">> Monster deals " << mDmg << " to Hero." << endl;
            hero.takeDamage(mDmg);
        }
        else if (mChoice == 4)
            cout << ">> Monster used a Potion." << endl;
        else if (mChoice == 3)
            cout << ">> Monster braced for impact." << endl;
    }

    cout << "\n=== FINAL RESULT ===" << endl;
    if (hero > monster)
        cout << "Hero is the Winner!" << endl;
    else if (monster > hero)
        cout << "Monster is the Winner!" << endl;
    else
        cout << "It's a Draw!" << endl;

    return 0;
}