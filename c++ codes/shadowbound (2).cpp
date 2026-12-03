// ============================================================================
//  SHADOWBOUND - simple action RPG (C++ with raylib)
//
//  Controls:  A/D or LEFT/RIGHT = move     SPACE or J = sword attack
//             K = special (10 MP)          H = drink potion      ESC = quit
//
//  OOP concepts:  Encapsulation  (protected data + getters)
//                 Inheritance    (Hero, Enemy -> Entity)
//                 Polymorphism   (virtual update() / draw())
//                 Abstraction    (Entity is an abstract class)
//                 Composition    (Game has a Hero and a list of Enemies)
// ============================================================================
#include "raylib.h"
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SCREEN_W = 960;
const int SCREEN_H = 540;
const float GROUND = 400.0f;  // y position of the floor the characters stand on

// ---------------------------------------------------------------- helpers ---
int rnd(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
void dec(float& v, float dt) { v -= dt; if (v < 0) v = 0; }

Color Shade(Color c, float k)  // k < 1 makes the colour darker
{
    c.r = (unsigned char)(c.r * k); c.g = (unsigned char)(c.g * k); c.b = (unsigned char)(c.b * k);
    return c;
}
Color Tint(Color c, float f)   // blend toward red (hit flash)
{
    c.r = (unsigned char)(c.r + (255 - c.r) * f);
    c.g = (unsigned char)(c.g + (60 - c.g) * f);
    c.b = (unsigned char)(c.b + (60 - c.b) * f);
    return c;
}
void Box(float x, float y, float w, float h, Color c) { DrawRectangle((int)x, (int)y, (int)w, (int)h, c); }
void Dot(float x, float y, float r, Color c) { DrawCircle((int)x, (int)y, r, c); }
void Tri(float x1, float y1, float x2, float y2, float x3, float y3, Color c)
{
    float cr = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);  // raylib needs counter-clockwise order
    if (cr > 0) DrawTriangle(Vector2{x1, y1}, Vector2{x3, y3}, Vector2{x2, y2}, c);
    else        DrawTriangle(Vector2{x1, y1}, Vector2{x2, y2}, Vector2{x3, y3}, c);
}
void TxtC(const string& s, float cx, float y, int size, Color c)
{
    DrawText(s.c_str(), (int)(cx - MeasureText(s.c_str(), size) / 2), (int)y, size, c);
}
void Bar(float x, float y, float w, int v, int mx, Color c, const string& label)
{
    float f = mx > 0 ? (float)v / mx : 0;
    DrawRectangle((int)x, (int)y, (int)w, 16, Color{20, 20, 30, 230});
    DrawRectangle((int)x + 1, (int)y + 1, (int)((w - 2) * f), 14, c);
    DrawRectangleLines((int)x, (int)y, (int)w, 16, Color{200, 200, 215, 255});
    TxtC(label, x + w / 2, y + 2, 12, WHITE);
}

// floating damage numbers
struct FloatText { string text; float x, y, life; Color color; };
vector<FloatText> texts;
void addText(const string& s, float x, float y, Color c)
{
    FloatText t = {s, x, y, 1.2f, c};
    texts.push_back(t);
}

// ------------------------------------------------------------ Entity (base) --
class Entity
{
protected:
    float x, speed, flash;
    int hp, maxHp, attack;
    bool right;  // facing direction

public:
    Entity(float px, int h, int a, float s) : x(px), speed(s), flash(0), hp(h), maxHp(h), attack(a), right(true) {}
    virtual ~Entity() {}

    virtual void update(float dt, float targetX) = 0;
    virtual void draw() const = 0;

    float getX() const { return x; }
    void setX(float v) { x = v; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getAttack() const { return attack; }
    bool facingRight() const { return right; }
    bool alive() const { return hp > 0; }
    void push(float dx) { x += dx; }

    void takeDamage(int d, Color textColor)
    {
        hp -= d;
        if (hp < 0) hp = 0;
        flash = 0.2f;
        addText(to_string(d), x, GROUND - 150, textColor);
    }
};

// ------------------------------------------------------------------- Hero ----
class Hero : public Entity
{
private:
    int mp, maxMp, level, exp, defense, potions;
    float swing, ring, cooldown, invuln, mpTimer;

public:
    Hero() : Entity(120, 120, 12, 230), mp(30), maxMp(30), level(1), exp(0), defense(6), potions(2),
             swing(0), ring(0), cooldown(0), invuln(0), mpTimer(0) {}

    int getMp() const { return mp; }
    int getMaxMp() const { return maxMp; }
    int getLevel() const { return level; }
    int getExp() const { return exp; }
    int expNeeded() const { return level * 40; }
    int getDefense() const { return defense; }
    int getPotions() const { return potions; }
    int damage() const { return attack + rnd(-2, 3); }
    void addPotion() { potions++; }
    void healPercent(int p) { hp += maxHp * p / 100; if (hp > maxHp) hp = maxHp; }

    void update(float dt, float)
    {
        float dir = 0;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) dir -= 1;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dir += 1;
        x += dir * speed * dt;
        if (x < 25) x = 25;
        if (x > SCREEN_W - 10) x = SCREEN_W - 10;
        if (dir != 0) right = dir > 0;

        dec(swing, dt * 4); dec(ring, dt * 2.5f); dec(cooldown, dt);
        dec(invuln, dt); dec(flash, dt);
        mpTimer += dt;
        if (mpTimer >= 1) { mpTimer = 0; if (mp < maxMp) mp++; }
    }

    bool tryAttack()
    {
        if (cooldown > 0) return false;
        swing = 1; cooldown = 0.4f;
        return true;
    }
    bool trySpecial()
    {
        if (cooldown > 0 || mp < 10) return false;
        mp -= 10; ring = 1; cooldown = 0.5f;
        return true;
    }
    void drinkPotion()
    {
        if (potions <= 0 || hp >= maxHp) return;
        potions--;
        int before = hp;
        hp += 50;
        if (hp > maxHp) hp = maxHp;
        addText("+" + to_string(hp - before), x, GROUND - 150, Color{120, 255, 150, 255});
    }
    void hurt(int dmg)
    {
        if (invuln > 0) return;
        takeDamage(dmg, Color{255, 90, 90, 255});
        invuln = 0.5f;
    }
    bool gainExp(int e)  // returns true on level up
    {
        exp += e;
        bool up = false;
        while (exp >= expNeeded())
        {
            exp -= expNeeded();
            level++; maxHp += 15; maxMp += 5; attack += 3; defense += 1;
            hp = maxHp; mp = maxMp;
            up = true;
        }
        return up;
    }

    void draw() const
    {
        float f = right ? 1.0f : -1.0f;
        float b = sinf((float)GetTime() * 3.0f) * 2.0f;
        DrawEllipse((int)x, (int)GROUND + 2, 30, 7, Color{0, 0, 0, 70});
        if (ring > 0)  // special attack shockwave
        {
            DrawCircleLines((int)x, (int)(GROUND - 50), (1 - ring) * 170, Color{255, 220, 120, (unsigned char)(ring * 255)});
            DrawCircleLines((int)x, (int)(GROUND - 50), (1 - ring) * 170 - 3, Color{255, 160, 60, (unsigned char)(ring * 255)});
        }
        if (invuln > 0 && ((int)(invuln * 20)) % 2 == 0) return;  // blink after being hit

        Color skin = Tint(Color{240, 200, 160, 255}, flash), steel = Tint(Color{150, 160, 185, 255}, flash);
        Color legs = Tint(Color{80, 80, 100, 255}, flash), red = Tint(Color{190, 45, 45, 255}, flash);

        Tri(x - 14 * f, GROUND - 84 + b, x - 14 * f, GROUND - 30 + b, x - 40 * f, GROUND - 26 + b, red);  // cape
        Box(x - 14, GROUND - 36, 11, 36, legs);
        Box(x + 3, GROUND - 36, 11, 36, legs);
        Box(x - 18, GROUND - 86 + b, 36, 54, steel);
        Dot(x, GROUND - 102 + b, 16, skin);
        Box(x - 17, GROUND - 122 + b, 34, 16, Tint(Color{175, 180, 200, 255}, flash));            // helmet
        Tri(x - 6, GROUND - 122 + b, x + 6, GROUND - 122 + b, x - 14 * f, GROUND - 146 + b, red);  // plume
        Box(f > 0 ? x + 2 : x - 17, GROUND - 106 + b, 15, 4, Color{30, 30, 40, 255});             // visor
        Dot(x - 10 * f, GROUND - 60 + b, 16, Color{120, 80, 50, 255});                            // shield
        Dot(x - 10 * f, GROUND - 60 + b, 6, Color{235, 200, 90, 255});

        float deg = swing > 0 ? 110.0f - 140.0f * (1 - swing) : 70.0f;  // sword swing animation
        float a = deg * 0.0174533f, hx = x + 16 * f, hy = GROUND - 62 + b;
        DrawLineEx(Vector2{hx, hy}, Vector2{hx + f * 62 * cosf(a), hy - 62 * sinf(a)}, 6, Color{215, 220, 230, 255});
        Dot(hx, hy, 5, Color{235, 200, 90, 255});
    }
};

// ------------------------------------------------------------------ Enemy ----
struct EType { const char* name; int hp, atk, exp; float speed, scale; Color col; };
const EType TYPES[7] = {
    {"Wolf",        30,  8,  15, 120, 1.2f, {125, 125, 138, 255}},
    {"Bandit",      35,  9,  18,  90, 1.0f, {120,  75,  55, 255}},
    {"Cave Goblin", 45, 11,  25, 100, 0.85f, {90, 150,  70, 255}},
    {"Rock Golem",  70, 14,  35,  55, 1.3f, {125, 125, 132, 255}},
    {"Bog Witch",   65, 15,  45,  75, 1.0f, { 95,  60, 130, 255}},
    {"Swamp Troll", 95, 17,  60,  60, 1.4f, { 95, 120,  75, 255}},
    {"Shadow Lord", 250, 20, 300, 80, 1.6f, { 75,  45, 110, 255}}};

class Enemy : public Entity
{
private:
    int type;
    float atkTimer;

public:
    Enemy(int t, float px) : Entity(px, TYPES[t].hp, TYPES[t].atk, TYPES[t].speed), type(t), atkTimer(1.0f) {}

    bool isBoss() const { return type == 6; }
    int getExp() const { return TYPES[type].exp; }
    const char* getName() const { return TYPES[type].name; }

    void update(float dt, float targetX)
    {
        dec(flash, dt); dec(atkTimer, dt);
        right = targetX > x;
        if (fabsf(targetX - x) > 40 * TYPES[type].scale) x += (right ? 1 : -1) * speed * dt;
    }
    bool readyToHit(float targetX)  // true when it is close enough and its attack is ready
    {
        if (atkTimer > 0 || fabsf(targetX - x) > 55 * TYPES[type].scale) return false;
        atkTimer = isBoss() ? 0.9f : 1.2f;
        return true;
    }

    void draw() const
    {
        const EType& t = TYPES[type];
        float s = t.scale, f = right ? 1.0f : -1.0f, b = sinf((float)GetTime() * 5 + x) * 2;
        Color c = Tint(t.col, flash), d = Shade(c, 0.7f);
        Color eye = isBoss() ? Color{255, 70, 210, 255} : Color{255, 60, 50, 255};
        DrawEllipse((int)x, (int)GROUND + 2, 32 * s, 7 * s, Color{0, 0, 0, 70});

        if (isBoss())
            Dot(x, GROUND - 100 * s, (70 + 8 * sinf((float)GetTime() * 3)) * s, Color{150, 50, 210, 45});

        if (type == 0)  // wolf
        {
            Box(x - 28 * s, GROUND - 30 * s, 8 * s, 30 * s, d); Box(x - 12 * s, GROUND - 30 * s, 8 * s, 30 * s, d);
            Box(x + 8 * s, GROUND - 30 * s, 8 * s, 30 * s, d);  Box(x + 24 * s, GROUND - 30 * s, 8 * s, 30 * s, d);
            DrawLineEx(Vector2{x - 36 * f * s, GROUND - 46 * s}, Vector2{x - 62 * f * s, GROUND - 70 * s + b * 2}, 8 * s, c);
            DrawEllipse((int)x, (int)(GROUND - 40 * s), 38 * s, 19 * s, c);
            Dot(x + 38 * f * s, GROUND - 56 * s + b, 15 * s, c);
            Tri(x + 48 * f * s, GROUND - 62 * s + b, x + 48 * f * s, GROUND - 50 * s + b, x + 72 * f * s, GROUND - 50 * s + b, Shade(c, 0.9f));
            Tri(x + 30 * f * s, GROUND - 68 * s + b, x + 42 * f * s, GROUND - 68 * s + b, x + 36 * f * s, GROUND - 88 * s + b, d);
            Dot(x + 44 * f * s, GROUND - 59 * s + b, 3 * s, Color{255, 210, 60, 255});
            return;
        }
        // everything else uses a simple humanoid body
        Box(x - 14 * s, GROUND - 36 * s, 11 * s, 36 * s, d);
        Box(x + 3 * s, GROUND - 36 * s, 11 * s, 36 * s, d);
        Box(x - 18 * s, GROUND - 86 * s + b, 36 * s, 54 * s, c);
        Dot(x, GROUND - 102 * s + b, 16 * s, Shade(c, 0.9f));
        Dot(x + 6 * f * s, GROUND - 104 * s + b, 3 * s, eye);
        DrawLineEx(Vector2{x + 16 * f * s, GROUND - 60 * s + b}, Vector2{x + 46 * f * s, GROUND - 96 * s + b}, 5 * s, Color{150, 110, 70, 255});
        if (type == 2) { Tri(x - 14 * s, GROUND - 106 * s + b, x - 14 * s, GROUND - 94 * s + b, x - 40 * s, GROUND - 108 * s + b, c);
                         Tri(x + 14 * s, GROUND - 106 * s + b, x + 14 * s, GROUND - 94 * s + b, x + 40 * s, GROUND - 108 * s + b, c); }
        if (type == 3) { Box(x - 40 * s, GROUND - 82 * s + b, 18 * s, 44 * s, d); Box(x + 22 * s, GROUND - 82 * s + b, 18 * s, 44 * s, d); }
        if (type == 4) { Box(x - 24 * s, GROUND - 118 * s + b, 48 * s, 6 * s, d);
                         Tri(x - 16 * s, GROUND - 118 * s + b, x + 16 * s, GROUND - 118 * s + b, x + 8 * s, GROUND - 160 * s + b, d); }
        if (type == 5) { Tri(x + 4 * f * s, GROUND - 92 * s + b, x + 12 * f * s, GROUND - 92 * s + b, x + 8 * f * s, GROUND - 80 * s + b, WHITE); }
        if (type == 6) { Tri(x - 14 * s, GROUND - 114 * s + b, x - 6 * s, GROUND - 114 * s + b, x - 10 * s, GROUND - 136 * s + b, Color{235, 200, 90, 255});
                         Tri(x - 4 * s, GROUND - 117 * s + b, x + 4 * s, GROUND - 117 * s + b, x, GROUND - 144 * s + b, Color{235, 200, 90, 255});
                         Tri(x + 6 * s, GROUND - 114 * s + b, x + 14 * s, GROUND - 114 * s + b, x + 10 * s, GROUND - 136 * s + b, Color{235, 200, 90, 255}); }
    }
};

// ------------------------------------------------------------------- Game ----
const char* STAGE_NAME[4] = {"Whispering Forest", "Abandoned Mine", "Cursed Swamp", "Shadow Keep"};
const int STAGE_NEED[4] = {5, 6, 6, 1};                       // kills needed to clear the stage
const int STAGE_TYPES[4][2] = {{0, 1}, {2, 3}, {4, 5}, {6, 6}};  // enemy types that appear

class Game
{
private:
    enum State { MENU, PLAY, WIN, LOSE };
    State state;
    Hero hero;
    vector<Enemy> enemies;
    vector<float> potions;  // potion pickups lying on the ground (x positions)
    string name;
    int stage, kills;
    float spawnTimer;

    bool stageCleared() const { return kills >= STAGE_NEED[stage] && enemies.empty(); }

    void startRun()
    {
        hero = Hero();
        enemies.clear(); potions.clear(); texts.clear();
        stage = 0; kills = 0; spawnTimer = 0.5f;
        state = PLAY;
    }

    void nextStage()
    {
        stage++; kills = 0; spawnTimer = 1.0f;
        hero.setX(40);
        hero.healPercent(30);
        potions.clear();
        addText(STAGE_NAME[stage], SCREEN_W / 2, 150, Color{235, 200, 90, 255});
    }

    // damage every enemy in range (frontOnly = sword swing, otherwise a shockwave all around)
    void strike(float range, int mult, bool frontOnly)
    {
        for (size_t i = 0; i < enemies.size(); i++)
        {
            float dx = enemies[i].getX() - hero.getX();
            bool inFront = !frontOnly || (hero.facingRight() ? dx > -15 : dx < 15);
            if (fabsf(dx) <= range && inFront)
            {
                enemies[i].takeDamage(hero.damage() * mult, Color{255, 220, 80, 255});
                enemies[i].push(dx > 0 ? 25 : -25);  // knockback
            }
        }
    }

    // ---- drawing ----
    void drawBackground(int s) const
    {
        static const Color top[4] = {{35, 65, 60, 255}, {26, 22, 30, 255}, {55, 78, 52, 255}, {26, 10, 34, 255}};
        static const Color bot[4] = {{95, 145, 100, 255}, {66, 54, 48, 255}, {125, 145, 92, 255}, {125, 36, 46, 255}};
        static const Color gnd[4] = {{48, 105, 58, 255}, {72, 62, 56, 255}, {52, 72, 46, 255}, {38, 28, 40, 255}};
        float t = (float)GetTime();
        DrawRectangleGradientV(0, 0, SCREEN_W, (int)GROUND, top[s], bot[s]);
        if (s == 3) { Dot(780, 120, 46, Color{235, 90, 70, 255}); Box(300, 150, 360, 260, Color{20, 14, 26, 255});
                      Box(270, 100, 60, 310, Color{20, 14, 26, 255}); Box(630, 100, 60, 310, Color{20, 14, 26, 255});
                      Box(420, 60, 120, 350, Color{20, 14, 26, 255}); Tri(410, 60, 480, -10, 550, 60, Color{20, 14, 26, 255}); }
        for (int i = 0; i < 6; i++)
        {
            float bx = 70 + i * 170.0f;
            if (s == 0) { Box(bx - 10, GROUND - 120, 20, 125, Color{85, 58, 36, 255}); Dot(bx, GROUND - 140, 55, Color{30, 88, 44, 255});
                          Dot(bx + 4 + sinf(t + i) * 30, 180 + (i % 3) * 40 + sinf(t * 1.3f + i) * 20, 3, Color{255, 255, 170, 255}); }
            if (s == 1) { Tri(bx - 25, 0, bx + 25, 0, bx, 60 + (i * 37) % 50, Color{52, 46, 50, 255});
                          Tri(bx - 10, GROUND, bx + 10, GROUND, bx, GROUND - 40, i % 2 ? Color{90, 220, 255, 255} : Color{200, 110, 255, 255}); }
            if (s == 2) { DrawLineEx(Vector2{bx, GROUND}, Vector2{bx, GROUND - 160}, 10, Color{50, 38, 32, 255});
                          DrawLineEx(Vector2{bx, GROUND - 110}, Vector2{bx - 45, GROUND - 160}, 6, Color{50, 38, 32, 255});
                          DrawEllipse((int)fmodf(t * 15 + i * 200, 1200) - 120, (int)GROUND - 20 + (i % 3) * 25, 200, 24, Color{255, 255, 255, 28}); }
        }
        DrawRectangle(0, (int)GROUND, SCREEN_W, SCREEN_H - (int)GROUND, gnd[s]);
        DrawRectangle(0, (int)GROUND + 28, SCREEN_W, 4, Shade(gnd[s], 0.7f));
    }

    void drawHUD() const
    {
        DrawRectangle(0, 0, SCREEN_W, 58, Color{10, 10, 20, 220});
        DrawRectangle(0, 58, SCREEN_W, 2, Color{235, 200, 90, 255});
        DrawText((name + " the Warrior   Lv " + to_string(hero.getLevel())).c_str(), 14, 6, 20, WHITE);
        Bar(14, 34, 170, hero.getHp(), hero.getMaxHp(), Color{200, 50, 50, 255}, "HP " + to_string(hero.getHp()) + "/" + to_string(hero.getMaxHp()));
        Bar(194, 34, 170, hero.getMp(), hero.getMaxMp(), Color{60, 110, 220, 255}, "MP " + to_string(hero.getMp()) + "/" + to_string(hero.getMaxMp()));
        Bar(374, 34, 170, hero.getExp(), hero.expNeeded(), Color{210, 180, 60, 255}, "EXP " + to_string(hero.getExp()) + "/" + to_string(hero.expNeeded()));
        DrawText(STAGE_NAME[stage], 600, 6, 22, Color{235, 200, 90, 255});
        string goal = stage == 3 ? "Defeat the Shadow Lord!" : "Kills " + to_string(kills) + "/" + to_string(STAGE_NEED[stage]);
        DrawText((goal + "     Potions: " + to_string(hero.getPotions()) + " (H)").c_str(), 600, 34, 18, WHITE);
        TxtC("A/D move   SPACE attack   K special (10 MP)   H potion   ESC quit", SCREEN_W / 2, SCREEN_H - 26, 18, Color{235, 235, 220, 255});
        for (size_t i = 0; i < enemies.size(); i++)
            if (enemies[i].isBoss())
            {
                TxtC(enemies[i].getName(), SCREEN_W / 2, 66, 20, Color{255, 90, 210, 255});
                Bar(300, 90, 360, enemies[i].getHp(), enemies[i].getMaxHp(), Color{170, 40, 90, 255}, "");
            }
    }

public:
    Game() : state(MENU), name(""), stage(0), kills(0), spawnTimer(0) {}

    void update(float dt)
    {
        if (state == MENU)
        {
            int ch;
            while ((ch = GetCharPressed()) > 0)
                if (ch >= 32 && ch <= 125 && name.size() < 12) name += (char)ch;
            if (IsKeyPressed(KEY_BACKSPACE) && !name.empty()) name.erase(name.size() - 1);
            if (IsKeyPressed(KEY_ENTER)) { if (name.empty()) name = "Hero"; startRun(); }
            return;
        }
        if (state != PLAY)
        {
            if (IsKeyPressed(KEY_ENTER)) startRun();
            return;
        }

        hero.update(dt, 0);
        if ((IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_J)) && hero.tryAttack()) strike(85, 1, true);
        if (IsKeyPressed(KEY_K) && hero.trySpecial()) strike(170, 2, false);
        if (IsKeyPressed(KEY_H)) hero.drinkPotion();

        // spawn enemies from the edge of the screen until the stage quota is reached
        dec(spawnTimer, dt);
        if (spawnTimer <= 0 && kills + (int)enemies.size() < STAGE_NEED[stage] && enemies.size() < 3)
        {
            float sx = hero.getX() < SCREEN_W / 2 ? SCREEN_W + 30.0f : -30.0f;
            enemies.push_back(Enemy(STAGE_TYPES[stage][rnd(0, 1)], sx));
            spawnTimer = 1.6f;
        }

        for (size_t i = 0; i < enemies.size();)
        {
            Enemy& e = enemies[i];
            if (!e.alive())  // enemy was killed: reward the hero
            {
                kills++;
                if (hero.gainExp(e.getExp())) addText("LEVEL UP!", hero.getX(), GROUND - 185, Color{235, 200, 90, 255});
                if (rnd(1, 100) <= 30) potions.push_back(e.getX());
                enemies.erase(enemies.begin() + i);
                continue;
            }
            e.update(dt, hero.getX());
            if (e.readyToHit(hero.getX()))
            {
                int d = e.getAttack() - hero.getDefense() / 2 + rnd(-2, 3);
                hero.hurt(d < 1 ? 1 : d);
            }
            ++i;
        }

        for (size_t i = 0; i < potions.size();)  // pick up potions by walking over them
        {
            if (fabsf(potions[i] - hero.getX()) < 30)
            {
                hero.addPotion();
                addText("+Potion", hero.getX(), GROUND - 150, Color{120, 255, 150, 255});
                potions.erase(potions.begin() + i);
            }
            else ++i;
        }

        // stage progress: walk off the right edge once the stage is cleared
        if (stageCleared() && stage == 3) state = WIN;
        else if (stageCleared() && hero.getX() > SCREEN_W - 35) nextStage();
        else if (!stageCleared() && hero.getX() > SCREEN_W - 35) hero.setX(SCREEN_W - 35);

        if (!hero.alive()) state = LOSE;

        for (size_t i = 0; i < texts.size();)
        {
            texts[i].life -= dt; texts[i].y -= 45 * dt;
            if (texts[i].life <= 0) texts.erase(texts.begin() + i); else ++i;
        }
    }

    void draw() const
    {
        if (state == MENU)
        {
            drawBackground(3);
            hero.draw();
            TxtC("SHADOWBOUND", SCREEN_W / 2 + 3, 63, 80, Color{0, 0, 0, 200});
            TxtC("SHADOWBOUND", SCREEN_W / 2, 60, 80, Color{235, 200, 90, 255});
            TxtC("Type your name, then press ENTER", SCREEN_W / 2, 170, 24, WHITE);
            DrawRectangle(SCREEN_W / 2 - 150, 205, 300, 40, Color{15, 15, 25, 255});
            DrawRectangleLines(SCREEN_W / 2 - 150, 205, 300, 40, Color{235, 200, 90, 255});
            TxtC(name + (((int)(GetTime() * 2)) % 2 == 0 ? "_" : ""), SCREEN_W / 2, 213, 24, WHITE);
            TxtC("A/D move   SPACE attack   K special   H potion", SCREEN_W / 2, 270, 20, Color{200, 200, 215, 255});
            return;
        }

        drawBackground(stage);
        for (size_t i = 0; i < potions.size(); i++)
        {
            float bob = sinf((float)GetTime() * 4 + potions[i]) * 3;
            Dot(potions[i], GROUND - 12 + bob, 9, Color{210, 50, 60, 255});
            Box(potions[i] - 3, GROUND - 28 + bob, 6, 8, Color{200, 200, 210, 255});
        }
        for (size_t i = 0; i < enemies.size(); i++) enemies[i].draw();
        hero.draw();
        for (size_t i = 0; i < texts.size(); i++)
        {
            Color c = texts[i].color;
            c.a = (unsigned char)(fminf(1.0f, texts[i].life * 2) * 255);
            TxtC(texts[i].text, texts[i].x + 2, texts[i].y + 2, 30, Color{0, 0, 0, c.a});
            TxtC(texts[i].text, texts[i].x, texts[i].y, 30, c);
        }
        drawHUD();

        if (state == PLAY && stageCleared() && stage < 3 && ((int)(GetTime() * 2)) % 2 == 0)
            TxtC("Stage cleared!  Go right >>>", SCREEN_W - 190, 200, 28, Color{235, 200, 90, 255});

        if (state == WIN || state == LOSE)
        {
            DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Color{0, 0, 0, 150});
            TxtC(state == WIN ? "VICTORY! The Shadow Lord has fallen." : "YOU HAVE FALLEN...", SCREEN_W / 2, 200, 46,
                 state == WIN ? Color{235, 200, 90, 255} : Color{230, 70, 70, 255});
            TxtC(name + " reached level " + to_string(hero.getLevel()), SCREEN_W / 2, 270, 26, WHITE);
            TxtC("Press ENTER to play again", SCREEN_W / 2, 320, 24, Color{200, 200, 215, 255});
        }
    }
};

int main()
{
    srand((unsigned int)time(NULL));
    InitWindow(SCREEN_W, SCREEN_H, "Shadowbound");
    SetTargetFPS(60);
    Game game;
    while (!WindowShouldClose())
    {
        game.update(GetFrameTime());
        BeginDrawing();
        ClearBackground(BLACK);
        game.draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
