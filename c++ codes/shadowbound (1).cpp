// ============================================================================
//  SHADOWBOUND - Graphical Edition (C++ with raylib)
//
//  Everything is drawn with code (no image/sound files needed).
//  Mouse controlled: click the buttons. ESC closes pop-up panels.
//
//  OOP concepts used (same design as the text version):
//    Encapsulation : private/protected data + getters and controlled mutators
//    Inheritance   : Warrior/Mage/Rogue -> Character ; Potion/ManaPotion/Weapon -> Item
//    Polymorphism  : specialAbility(), use(), applyLevelGains() are virtual
//    Abstraction   : Character and Item are abstract base classes
//    Composition   : Character has an Inventory, Game has Locations/Quests/Character
//
//  Removed to keep it short: save/load and the separate status screen.
//
//  Build (see instructions in the chat):
//    g++ shadowbound.cpp -o shadowbound -lraylib -lopengl32 -lgdi32 -lwinmm   (Windows)
// ============================================================================

#include "raylib.h"
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

// ----------------------------------------------------------------------------
//  Constants and small helpers
// ----------------------------------------------------------------------------
const float SCREEN_W = 1000.0f;
const float SCREEN_H = 640.0f;
const float GROUND_Y = 352.0f;  // where the scenery ground starts
const float FEET_Y = 378.0f;    // characters stand on this line
const float HERO_X = 230.0f;
const float FOE_X = 760.0f;
const float PI_F = 3.14159265f;

static const Color C_GOLD = {235, 200, 90, 255};
static const Color C_PANEL = {22, 20, 34, 245};

static float gFlash = 0.0f;      // 0..1 red hit-flash applied by the draw helpers
static bool gClickUsed = false;  // one click triggers at most one button per frame

int randRange(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

int calcDamage(int atk, int def)
{
    int d = atk - def / 2 + randRange(-2, 3);
    return d < 1 ? 1 : d;
}

// ---- message log (replaces cout) ----
static vector<string> gLog;
static void logMsg(const string& s)
{
    gLog.push_back(s);
    if (gLog.size() > 50) gLog.erase(gLog.begin());
}

// ---- floating combat text ----
struct FloatText
{
    string text;
    float x, y, life;
    Color color;
};
static vector<FloatText> gFloats;
static void addFloat(const string& t, float x, float y, Color c)
{
    FloatText f;
    f.text = t; f.x = x; f.y = y; f.life = 1.3f; f.color = c;
    gFloats.push_back(f);
}

// ---- drawing helpers ----
static Rectangle R(float x, float y, float w, float h)
{
    Rectangle r;
    r.x = x; r.y = y; r.width = w; r.height = h;
    return r;
}

static Color Alpha(Color c, float a)
{
    if (a < 0) a = 0;
    if (a > 1) a = 1;
    c.a = (unsigned char)(a * 255);
    return c;
}

static Color Fx(Color c)  // tint toward red while gFlash > 0
{
    if (gFlash <= 0.0f) return c;
    Color o = c;
    o.r = (unsigned char)(c.r + (255 - c.r) * gFlash);
    o.g = (unsigned char)(c.g + (70 - c.g) * gFlash);
    o.b = (unsigned char)(c.b + (70 - c.b) * gFlash);
    return o;
}

static void Rect(float x, float y, float w, float h, Color c) { DrawRectangleRec(R(x, y, w, h), Fx(c)); }
static void Circ(float x, float y, float r, Color c) { DrawCircleV(Vector2{x, y}, r, Fx(c)); }
static void Ell(float x, float y, float rx, float ry, Color c) { DrawEllipse((int)x, (int)y, rx, ry, Fx(c)); }
static void Line(float x1, float y1, float x2, float y2, float th, Color c)
{
    DrawLineEx(Vector2{x1, y1}, Vector2{x2, y2}, th, Fx(c));
}
static void Tri(float x1, float y1, float x2, float y2, float x3, float y3, Color c)
{
    // raylib wants counter-clockwise vertices; fix the order automatically
    float cr = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
    if (cr > 0) DrawTriangle(Vector2{x1, y1}, Vector2{x3, y3}, Vector2{x2, y2}, Fx(c));
    else DrawTriangle(Vector2{x1, y1}, Vector2{x2, y2}, Vector2{x3, y3}, Fx(c));
}

static void Txt(const string& s, float x, float y, int size, Color c)
{
    DrawText(s.c_str(), (int)x, (int)y, size, c);
}
static void TxtC(const string& s, float cx, float y, int size, Color c)
{
    int w = MeasureText(s.c_str(), size);
    DrawText(s.c_str(), (int)(cx - w / 2), (int)y, size, c);
}

static bool Button(Rectangle r, const string& label, bool enabled = true)
{
    Vector2 m = GetMousePosition();
    bool hover = enabled && CheckCollisionPointRec(m, r);
    bool down = hover && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    Color fill = !enabled ? Color{45, 45, 55, 255}
                          : down ? Color{120, 85, 30, 255}
                                 : hover ? Color{105, 78, 150, 255} : Color{70, 55, 110, 255};
    DrawRectangleRounded(r, 0.3f, 8, fill);
    DrawRectangleLinesEx(r, 2, enabled ? C_GOLD : Color{80, 80, 90, 255});
    int size = 22;
    while (size > 12 && MeasureText(label.c_str(), size) > r.width - 12) size -= 2;
    int w = MeasureText(label.c_str(), size);
    DrawText(label.c_str(), (int)(r.x + (r.width - w) / 2), (int)(r.y + (r.height - size) / 2), size,
             enabled ? WHITE : Color{120, 120, 130, 255});
    if (hover && !gClickUsed && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        gClickUsed = true;
        return true;
    }
    return false;
}

static void Bar(float x, float y, float w, float h, int v, int mx, Color c, const string& label)
{
    DrawRectangleRec(R(x, y, w, h), Color{20, 20, 30, 230});
    float f = mx > 0 ? (float)v / (float)mx : 0.0f;
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    DrawRectangleRec(R(x + 1, y + 1, (w - 2) * f, h - 2), c);
    DrawRectangleLinesEx(R(x, y, w, h), 1, Color{200, 200, 215, 255});
    if (!label.empty()) TxtC(label, x + w / 2, y + (h - 12) / 2, 12, WHITE);
}

static void DrawFrame(Rectangle r, const string& title)
{
    DrawRectangleRec(R(0, 0, SCREEN_W, 430), Alpha(BLACK, 0.4f));
    DrawRectangleRec(r, C_PANEL);
    DrawRectangleLinesEx(r, 3, C_GOLD);
    TxtC(title, r.x + r.width / 2, r.y + 10, 26, C_GOLD);
}

static void DrawItemIcon(int kind, float x, float y)
{
    if (kind == 1 || kind == 2)
    {
        Color c = kind == 1 ? Color{210, 50, 60, 255} : Color{60, 110, 230, 255};
        DrawRectangleRec(R(x - 4, y - 14, 8, 8), Color{200, 200, 210, 255});
        DrawCircleV(Vector2{x, y + 2}, 11, c);
        DrawCircleV(Vector2{x - 4, y - 2}, 3, Color{255, 255, 255, 140});
    }
    else
    {
        DrawLineEx(Vector2{x - 10, y + 12}, Vector2{x + 10, y - 12}, 5, Color{210, 215, 225, 255});
        DrawLineEx(Vector2{x - 8, y + 4}, Vector2{x - 1, y + 11}, 4, C_GOLD);
    }
}

// ----------------------------------------------------------------------------
//  Character / enemy artwork (all drawn from simple shapes)
// ----------------------------------------------------------------------------
// Feet are at (x,y), s = scale, b = idle bob offset.
static void Humanoid(float x, float y, float s, float b, Color body, Color legs, Color skin)
{
    Rect(x - 14 * s, y - 36 * s, 11 * s, 36 * s, legs);
    Rect(x + 3 * s, y - 36 * s, 11 * s, 36 * s, legs);
    Rect(x - 18 * s, y - 86 * s + b, 36 * s, 54 * s, body);
    Circ(x, y - 102 * s + b, 16 * s, skin);
}

static void DrawHero(int cls, float x, float y, float s, float t)
{
    DrawEllipse((int)x, (int)(y + 2), 34 * s, 8 * s, Color{0, 0, 0, 70});
    float b = sinf(t * 3.0f) * 2.0f * s;
    Color skin = {240, 200, 160, 255};
    Color steel = {210, 215, 225, 255};

    if (cls == 1) // Warrior
    {
        Tri(x - 18 * s, y - 84 * s + b, x - 18 * s, y - 30 * s + b, x - 44 * s, y - 28 * s + b, Color{170, 40, 40, 255});
        Humanoid(x, y, s, b, Color{150, 160, 185, 255}, Color{80, 80, 100, 255}, skin);
        Rect(x - 17 * s, y - 122 * s + b, 34 * s, 16 * s, Color{170, 175, 195, 255});
        Tri(x - 6 * s, y - 122 * s + b, x + 6 * s, y - 122 * s + b, x - 14 * s, y - 146 * s + b, Color{200, 40, 40, 255});
        Rect(x + 2 * s, y - 106 * s + b, 15 * s, 4 * s, Color{30, 30, 40, 255});
        Circ(x - 22 * s, y - 62 * s + b, 17 * s, Color{120, 80, 50, 255});
        Circ(x - 22 * s, y - 62 * s + b, 6 * s, C_GOLD);
        Line(x + 22 * s, y - 62 * s + b, x + 52 * s, y - 126 * s + b, 6 * s, steel);
        Rect(x + 12 * s, y - 68 * s + b, 20 * s, 6 * s, C_GOLD);
    }
    else if (cls == 2) // Mage
    {
        Humanoid(x, y, s, b, Color{70, 90, 210, 255}, Color{50, 60, 150, 255}, skin);
        Tri(x - 30 * s, y, x + 30 * s, y, x, y - 76 * s + b, Color{60, 80, 200, 255});
        Rect(x - 18 * s, y - 56 * s + b, 36 * s, 5 * s, C_GOLD);
        Rect(x - 24 * s, y - 118 * s + b, 48 * s, 6 * s, Color{90, 50, 160, 255});
        Tri(x - 17 * s, y - 118 * s + b, x + 17 * s, y - 118 * s + b, x + 6 * s, y - 166 * s + b, Color{100, 60, 180, 255});
        Line(x + 32 * s, y - 4 * s, x + 32 * s, y - 130 * s + b, 5 * s, Color{120, 80, 40, 255});
        float p = 10 * s + sinf(t * 4.0f) * 2 * s;
        Circ(x + 32 * s, y - 138 * s + b, p * 1.8f, Color{80, 220, 255, 60});
        Circ(x + 32 * s, y - 138 * s + b, p, Color{110, 230, 255, 255});
    }
    else // Rogue
    {
        Tri(x - 18 * s, y - 84 * s + b, x - 18 * s, y - 32 * s + b, x - 40 * s, y - 28 * s + b, Color{25, 60, 40, 255});
        Humanoid(x, y, s, b, Color{45, 100, 65, 255}, Color{35, 55, 45, 255}, skin);
        Circ(x, y - 104 * s + b, 20 * s, Color{30, 75, 50, 255});
        Circ(x + 5 * s, y - 100 * s + b, 12 * s, skin);
        Circ(x + 9 * s, y - 102 * s + b, 2.5f * s, Color{20, 20, 20, 255});
        Rect(x - 14 * s, y - 88 * s + b, 28 * s, 7 * s, Color{170, 50, 50, 255});
        Line(x + 22 * s, y - 52 * s + b, x + 48 * s, y - 84 * s + b, 5 * s, steel);
        Line(x - 22 * s, y - 52 * s + b, x - 40 * s, y - 80 * s + b, 5 * s, Color{190, 195, 205, 255});
    }
}

// Enemies face left.
static void DrawFoe(const string& n, float x, float y, float s, float t)
{
    DrawEllipse((int)x, (int)(y + 2), 36 * s, 8 * s, Color{0, 0, 0, 70});
    float b = sinf(t * 3.0f + x) * 2.0f * s;
    Color steel = {200, 205, 220, 255};

    if (n == "Wolf")
    {
        Color fur = {125, 125, 138, 255}, dark = {70, 70, 82, 255};
        Rect(x - 28 * s, y - 32 * s, 8 * s, 32 * s, dark);
        Rect(x - 12 * s, y - 32 * s, 8 * s, 32 * s, dark);
        Rect(x + 8 * s, y - 32 * s, 8 * s, 32 * s, dark);
        Rect(x + 24 * s, y - 32 * s, 8 * s, 32 * s, dark);
        Line(x + 34 * s, y - 46 * s, x + 62 * s, y - 72 * s + b * 2, 9 * s, fur);
        Ell(x, y - 42 * s, 40 * s, 20 * s, fur);
        Circ(x - 40 * s, y - 58 * s + b, 16 * s, fur);
        Tri(x - 50 * s, y - 64 * s + b, x - 50 * s, y - 50 * s + b, x - 76 * s, y - 52 * s + b, Color{165, 165, 175, 255});
        Tri(x - 46 * s, y - 70 * s + b, x - 34 * s, y - 70 * s + b, x - 40 * s, y - 90 * s + b, dark);
        Circ(x - 46 * s, y - 61 * s + b, 3 * s, Color{255, 210, 60, 255});
        Tri(x - 66 * s, y - 51 * s + b, x - 60 * s, y - 51 * s + b, x - 63 * s, y - 42 * s + b, WHITE);
    }
    else if (n == "Bandit")
    {
        Humanoid(x, y, s, b, Color{110, 70, 50, 255}, Color{60, 50, 45, 255}, Color{225, 180, 140, 255});
        Rect(x - 18 * s, y - 56 * s + b, 36 * s, 5 * s, Color{50, 35, 20, 255});
        Rect(x - 18 * s, y - 122 * s + b, 36 * s, 10 * s, Color{50, 40, 35, 255});
        Tri(x - 16 * s, y - 120 * s + b, x + 16 * s, y - 120 * s + b, x, y - 140 * s + b, Color{50, 40, 35, 255});
        Rect(x - 16 * s, y - 105 * s + b, 32 * s, 7 * s, Color{25, 25, 25, 255});
        Circ(x - 7 * s, y - 102 * s + b, 2 * s, WHITE);
        Line(x - 22 * s, y - 60 * s + b, x - 52 * s, y - 88 * s + b, 5 * s, steel);
    }
    else if (n == "Cave Goblin")
    {
        float g = s * 0.85f;
        Color green = {100, 165, 75, 255};
        Humanoid(x, y, g, b, Color{80, 125, 60, 255}, Color{60, 90, 45, 255}, green);
        Tri(x - 14 * g, y - 106 * g + b, x - 14 * g, y - 92 * g + b, x - 46 * g, y - 108 * g + b, green);
        Tri(x + 14 * g, y - 106 * g + b, x + 14 * g, y - 92 * g + b, x + 46 * g, y - 108 * g + b, green);
        Circ(x - 6 * g, y - 104 * g + b, 3 * g, Color{255, 230, 60, 255});
        Circ(x + 6 * g, y - 104 * g + b, 3 * g, Color{255, 230, 60, 255});
        Line(x - 20 * g, y - 60 * g + b, x - 48 * g, y - 100 * g + b, 8 * g, Color{110, 75, 40, 255});
        Circ(x - 48 * g, y - 103 * g + b, 10 * g, Color{110, 75, 40, 255});
    }
    else if (n == "Rock Golem")
    {
        Color rock = {125, 125, 132, 255}, dk = {95, 95, 102, 255};
        Rect(x - 28 * s, y - 40 * s, 24 * s, 40 * s, dk);
        Rect(x + 4 * s, y - 40 * s, 24 * s, 40 * s, dk);
        Rect(x - 36 * s, y - 112 * s + b, 72 * s, 76 * s, rock);
        Rect(x - 56 * s, y - 106 * s + b, 20 * s, 62 * s, dk);
        Rect(x + 36 * s, y - 106 * s + b, 20 * s, 62 * s, dk);
        Circ(x - 46 * s, y - 42 * s + b, 14 * s, rock);
        Circ(x + 46 * s, y - 42 * s + b, 14 * s, rock);
        Rect(x - 20 * s, y - 140 * s + b, 40 * s, 30 * s, Color{140, 140, 148, 255});
        Rect(x - 13 * s, y - 130 * s + b, 9 * s, 7 * s, Color{255, 150, 40, 255});
        Rect(x + 4 * s, y - 130 * s + b, 9 * s, 7 * s, Color{255, 150, 40, 255});
        Rect(x - 20 * s, y - 100 * s + b, 18 * s, 8 * s, Color{80, 130, 70, 255});
        Line(x + 10 * s, y - 90 * s + b, x + 24 * s, y - 60 * s + b, 3 * s, Color{60, 60, 66, 255});
    }
    else if (n == "Bog Witch")
    {
        Color robe = {85, 50, 115, 255}, hat = {50, 30, 70, 255}, skin = {130, 180, 110, 255};
        Tri(x - 30 * s, y, x + 30 * s, y, x, y - 92 * s + b, robe);
        Circ(x, y - 100 * s + b, 14 * s, skin);
        Tri(x - 13 * s, y - 100 * s + b, x - 13 * s, y - 92 * s + b, x - 26 * s, y - 89 * s + b, skin);
        Rect(x - 24 * s, y - 110 * s + b, 48 * s, 6 * s, hat);
        Tri(x - 16 * s, y - 110 * s + b, x + 16 * s, y - 110 * s + b, x + 10 * s, y - 158 * s + b, hat);
        Circ(x - 6 * s, y - 103 * s + b, 2.5f * s, Color{255, 240, 70, 255});
        Line(x - 36 * s, y, x - 36 * s, y - 120 * s + b, 5 * s, Color{100, 70, 40, 255});
        float p = 9 * s + sinf(t * 5.0f) * 2 * s;
        Circ(x - 36 * s, y - 128 * s + b, p * 1.8f, Color{120, 255, 120, 60});
        Circ(x - 36 * s, y - 128 * s + b, p, Color{130, 255, 130, 255});
    }
    else if (n == "Swamp Troll")
    {
        Color hide = {95, 120, 75, 255};
        Rect(x - 24 * s, y - 36 * s, 17 * s, 36 * s, Color{70, 90, 55, 255});
        Rect(x + 7 * s, y - 36 * s, 17 * s, 36 * s, Color{70, 90, 55, 255});
        Ell(x, y - 74 * s + b, 40 * s, 44 * s, hide);
        Ell(x, y - 64 * s + b, 25 * s, 28 * s, Color{135, 155, 100, 255});
        Rect(x - 62 * s, y - 100 * s + b, 18 * s, 56 * s, hide);
        Circ(x - 6 * s, y - 124 * s + b, 20 * s, Color{100, 125, 80, 255});
        Circ(x - 14 * s, y - 128 * s + b, 3.5f * s, Color{255, 60, 50, 255});
        Circ(x + 2 * s, y - 128 * s + b, 3.5f * s, Color{255, 60, 50, 255});
        Tri(x - 16 * s, y - 112 * s + b, x - 10 * s, y - 112 * s + b, x - 13 * s, y - 100 * s + b, WHITE);
        Tri(x - 2 * s, y - 112 * s + b, x + 4 * s, y - 112 * s + b, x + 1 * s, y - 100 * s + b, WHITE);
        Line(x - 54 * s, y - 56 * s + b, x - 78 * s, y - 128 * s + b, 12 * s, Color{110, 75, 40, 255});
        Circ(x - 79 * s, y - 132 * s + b, 15 * s, Color{110, 75, 40, 255});
    }
    else if (n == "Shadow Knight")
    {
        Color armor = {45, 45, 62, 255};
        Tri(x + 18 * s, y - 84 * s + b, x + 18 * s, y - 30 * s + b, x + 46 * s, y - 28 * s + b, Color{110, 25, 40, 255});
        Humanoid(x, y, s, b, armor, Color{35, 35, 48, 255}, Color{55, 55, 72, 255});
        Circ(x, y - 102 * s + b, 18 * s, Color{58, 58, 76, 255});
        Tri(x - 16 * s, y - 108 * s + b, x - 8 * s, y - 114 * s + b, x - 28 * s, y - 138 * s + b, Color{220, 215, 190, 255});
        Tri(x + 16 * s, y - 108 * s + b, x + 8 * s, y - 114 * s + b, x + 28 * s, y - 138 * s + b, Color{220, 215, 190, 255});
        Rect(x - 13 * s, y - 104 * s + b, 26 * s, 5 * s, Color{255, 50, 50, 255});
        Line(x - 22 * s, y - 60 * s + b, x - 56 * s, y - 132 * s + b, 7 * s, Color{170, 170, 205, 255});
        Rect(x - 34 * s, y - 66 * s + b, 22 * s, 6 * s, Color{120, 120, 140, 255});
        Circ(x + 24 * s, y - 62 * s + b, 16 * s, Color{62, 62, 82, 255});
        Circ(x + 24 * s, y - 62 * s + b, 6 * s, Color{200, 40, 50, 255});
    }
    else if (n == "Wraith")
    {
        float yy = y - 24 * s + sinf(t * 2.0f) * 10.0f;
        Color cl = {80, 90, 160, 200};
        Tri(x - 32 * s, yy, x + 32 * s, yy, x, yy - 104 * s, cl);
        Tri(x - 32 * s, yy, x - 20 * s, yy + 26 * s, x - 8 * s, yy, cl);
        Tri(x - 8 * s, yy, x + 4 * s, yy + 32 * s, x + 16 * s, yy, cl);
        Tri(x + 12 * s, yy, x + 24 * s, yy + 22 * s, x + 32 * s, yy, cl);
        Circ(x, yy - 104 * s, 21 * s, Color{100, 110, 180, 220});
        Circ(x - 7 * s, yy - 106 * s, 4 * s, Color{140, 255, 255, 255});
        Circ(x + 7 * s, yy - 106 * s, 4 * s, Color{140, 255, 255, 255});
        Ell(x, yy - 94 * s, 5 * s, 8 * s, Color{15, 15, 30, 255});
        Line(x - 18 * s, yy - 76 * s, x - 58 * s, yy - 50 * s, 6 * s, Color{100, 110, 180, 200});
        Line(x + 18 * s, yy - 76 * s, x + 54 * s, yy - 56 * s, 6 * s, Color{100, 110, 180, 200});
    }
    else if (n == "Shadow Lord")
    {
        float pulse = sinf(t * 3.0f) * 6.0f;
        Circ(x, y - 100 * s, (80 + pulse) * s, Color{140, 50, 200, 40});
        Circ(x, y - 100 * s, (55 + pulse) * s, Color{160, 60, 220, 50});
        Color cloak = {28, 16, 44, 255};
        Tri(x - 48 * s, y, x + 48 * s, y, x, y - 134 * s + b, cloak);
        Tri(x - 24 * s, y, x + 24 * s, y, x, y - 100 * s + b, Color{14, 8, 24, 255});
        Line(x - 18 * s, y - 104 * s + b, x - 54 * s, y - 92 * s + b, 11 * s, cloak);
        Circ(x, y - 138 * s + b, 17 * s, Color{12, 8, 20, 255});
        Circ(x - 6 * s, y - 140 * s + b, 3.5f * s, Color{255, 70, 210, 255});
        Circ(x + 6 * s, y - 140 * s + b, 3.5f * s, Color{255, 70, 210, 255});
        Tri(x - 15 * s, y - 150 * s + b, x - 7 * s, y - 150 * s + b, x - 11 * s, y - 172 * s + b, C_GOLD);
        Tri(x - 4 * s, y - 154 * s + b, x + 4 * s, y - 154 * s + b, x, y - 180 * s + b, C_GOLD);
        Tri(x + 7 * s, y - 150 * s + b, x + 15 * s, y - 150 * s + b, x + 11 * s, y - 172 * s + b, C_GOLD);
        Line(x - 56 * s, y, x - 56 * s, y - 170 * s + b, 6 * s, Color{70, 45, 85, 255});
        Circ(x - 56 * s, y - 178 * s + b, (13 + pulse * 0.3f) * s, Color{230, 60, 220, 255});
    }
    else
    {
        Circ(x, y - 40 * s, 30 * s, Color{150, 50, 50, 255});
    }
}

// ----------------------------------------------------------------------------
//  Scenery for each location
// ----------------------------------------------------------------------------
static void House(float x, float w, float h, Color wall, Color roof)
{
    float top = GROUND_Y + 8 - h;
    Rect(x, top, w, h, wall);
    Tri(x - 12, top, x + w / 2, top - 50, x + w + 12, top, roof);
    Rect(x + w / 2 - 11, GROUND_Y + 8 - 40, 22, 40, Color{90, 60, 35, 255});
    Rect(x + 10, top + 14, 20, 20, Color{255, 230, 140, 255});
    Rect(x + w - 30, top + 14, 20, 20, Color{255, 230, 140, 255});
}

static void Torch(float x, float y, float t)
{
    Rect(x - 3, y - 50, 6, 50, Color{90, 60, 35, 255});
    float r = 9 + sinf(t * 13.0f + x) * 2;
    Circ(x, y - 58, r * 3.2f, Color{255, 150, 40, 40});
    Circ(x, y - 58, r, Color{255, 170, 50, 255});
    Circ(x, y - 60, r * 0.55f, Color{255, 235, 150, 255});
}

static void DrawScene(int loc, float t)
{
    int gy = (int)GROUND_Y;
    float gh = SCREEN_H - GROUND_Y;

    if (loc == 0) // Village
    {
        DrawRectangleGradientV(0, 0, 1000, gy, Color{110, 180, 235, 255}, Color{205, 232, 250, 255});
        Circ(860, 90, 38, Color{255, 236, 140, 255});
        for (int i = 0; i < 3; i++)
        {
            float cx = fmodf(t * 12.0f + i * 380.0f, 1300.0f) - 150.0f, cy = 80.0f + i * 45.0f;
            Circ(cx, cy, 26, Color{255, 255, 255, 210});
            Circ(cx + 30, cy + 6, 20, Color{255, 255, 255, 210});
            Circ(cx - 28, cy + 8, 18, Color{255, 255, 255, 210});
        }
        Ell(180, GROUND_Y, 330, 100, Color{108, 172, 92, 255});
        Ell(780, GROUND_Y, 380, 75, Color{96, 160, 84, 255});
        Rect(0, GROUND_Y, SCREEN_W, gh, Color{92, 148, 68, 255});
        House(30, 130, 105, Color{200, 170, 130, 255}, Color{160, 60, 50, 255});
        House(300, 110, 90, Color{215, 200, 160, 255}, Color{70, 90, 150, 255});
        House(640, 150, 115, Color{190, 150, 115, 255}, Color{140, 70, 40, 255});
        Rect(0, GROUND_Y + 20, SCREEN_W, 80, Color{158, 126, 84, 255});
    }
    else if (loc == 1) // Forest
    {
        DrawRectangleGradientV(0, 0, 1000, gy, Color{35, 65, 60, 255}, Color{95, 145, 100, 255});
        for (int i = 0; i < 10; i++)
        {
            float x = i * 110.0f + 20.0f;
            Tri(x - 45, GROUND_Y, x, GROUND_Y - 150, x + 45, GROUND_Y, Color{28, 66, 50, 255});
        }
        Rect(0, GROUND_Y, SCREEN_W, gh, Color{48, 105, 58, 255});
        float tx[3] = {60.0f, 480.0f, 940.0f};
        for (int i = 0; i < 3; i++)
        {
            float x = tx[i];
            Rect(x - 12, GROUND_Y - 120, 24, 140, Color{85, 58, 36, 255});
            Circ(x, GROUND_Y - 150, 58, Color{30, 88, 44, 255});
            Circ(x - 36, GROUND_Y - 118, 44, Color{34, 98, 48, 255});
            Circ(x + 36, GROUND_Y - 118, 44, Color{34, 98, 48, 255});
        }
        for (int i = 0; i < 14; i++)
        {
            float fx = fmodf(i * 83.0f + sinf(t + i) * 24.0f + 1000.0f, 1000.0f);
            float fy = 190.0f + sinf(t * 1.3f + i * 2.0f) * 50.0f + (i % 3) * 30.0f;
            Circ(fx, fy, 6, Color{255, 255, 150, 40});
            Circ(fx, fy, 2.5f, Color{255, 255, 170, 255});
        }
    }
    else if (loc == 2) // Mine
    {
        DrawRectangleGradientV(0, 0, 1000, gy, Color{26, 22, 30, 255}, Color{66, 54, 48, 255});
        for (int i = 0; i < 14; i++)
        {
            float x = i * 75.0f + 10.0f;
            Tri(x - 18, 0, x + 18, 0, x, 40.0f + (float)((i * 37) % 50), Color{52, 46, 50, 255});
        }
        Rect(0, GROUND_Y, SCREEN_W, gh, Color{72, 62, 56, 255});
        float bx[3] = {330.0f, 560.0f, 880.0f};
        for (int i = 0; i < 3; i++)
        {
            Rect(bx[i], 30, 16, GROUND_Y - 30, Color{98, 68, 40, 255});
            Rect(bx[i] - 30, 30, 76, 14, Color{98, 68, 40, 255});
        }
        for (int i = 0; i < 4; i++)
        {
            float cx = 120.0f + i * 230.0f, a = 0.5f + 0.5f * sinf(t * 2.0f + i);
            Color cc = i % 2 == 0 ? Color{90, 220, 255, 255} : Color{200, 110, 255, 255};
            Tri(cx - 12, GROUND_Y + 6, cx + 12, GROUND_Y + 6, cx, GROUND_Y - 44, Alpha(cc, 0.6f + 0.4f * a));
            Tri(cx + 8, GROUND_Y + 6, cx + 24, GROUND_Y + 6, cx + 18, GROUND_Y - 22, Alpha(cc, 0.5f + 0.4f * a));
        }
        for (float x = 0; x < 1000; x += 40)
            Rect(x + 6, GROUND_Y + 26, 12, 34, Color{98, 68, 40, 255});
        Rect(0, GROUND_Y + 32, SCREEN_W, 4, Color{150, 150, 160, 255});
        Rect(0, GROUND_Y + 52, SCREEN_W, 4, Color{150, 150, 160, 255});
        Torch(80, GROUND_Y + 10, t);
    }
    else if (loc == 3) // Swamp
    {
        DrawRectangleGradientV(0, 0, 1000, gy, Color{55, 78, 52, 255}, Color{125, 145, 92, 255});
        Rect(0, GROUND_Y, SCREEN_W, gh, Color{52, 72, 46, 255});
        float dx[3] = {110.0f, 500.0f, 890.0f};
        for (int i = 0; i < 3; i++)
        {
            float x = dx[i];
            Line(x, GROUND_Y + 10, x, GROUND_Y - 170, 12, Color{50, 38, 32, 255});
            Line(x, GROUND_Y - 120, x - 55, GROUND_Y - 175, 6, Color{50, 38, 32, 255});
            Line(x, GROUND_Y - 90, x + 58, GROUND_Y - 150, 6, Color{50, 38, 32, 255});
            Line(x, GROUND_Y - 150, x + 30, GROUND_Y - 190, 5, Color{50, 38, 32, 255});
        }
        Ell(310, GROUND_Y + 50, 120, 20, Color{62, 104, 84, 255});
        Ell(700, GROUND_Y + 56, 140, 22, Color{62, 104, 84, 255});
        for (int i = 0; i < 6; i++)
            Circ(280.0f + i * 18.0f + (i % 2) * 400.0f, GROUND_Y + 50 - fmodf(t * 18.0f + i * 11.0f, 26.0f), 3, Color{150, 200, 170, 200});
        for (int i = 0; i < 4; i++)
        {
            float fx = fmodf(t * 15.0f + i * 330.0f, 1400.0f) - 200.0f;
            Ell(fx, GROUND_Y - 10 + i * 30, 220, 26, Color{255, 255, 255, 30});
        }
    }
    else // Shadow Keep
    {
        DrawRectangleGradientV(0, 0, 1000, gy, Color{26, 10, 34, 255}, Color{125, 36, 46, 255});
        Circ(830, 100, 74, Color{235, 90, 70, 40});
        Circ(830, 100, 46, Color{235, 90, 70, 255});
        Color dk = {20, 14, 26, 255};
        Rect(280, 170, 440, GROUND_Y - 160, dk);
        Rect(250, 110, 70, 250, dk);
        Rect(680, 110, 70, 250, dk);
        Rect(440, 60, 120, 300, dk);
        Tri(240, 110, 285, 50, 330, 110, dk);
        Tri(670, 110, 715, 50, 760, 110, dk);
        Tri(430, 60, 500, -20, 570, 60, dk);
        for (int i = 0; i < 10; i++)
            if (i != 4 && i != 5) Rect(320.0f + i * 36.0f, 150, 22, 24, dk);
        for (int i = 0; i < 4; i++)
        {
            float a = 0.6f + 0.4f * sinf(t * 3.0f + i * 1.7f);
            Rect(480.0f + (i % 2) * 28.0f, 110.0f + (i / 2) * 60.0f, 14, 26, Alpha(Color{255, 70, 60, 255}, a));
        }
        Rect(0, GROUND_Y, SCREEN_W, gh, Color{38, 28, 40, 255});
        Rect(455, GROUND_Y - 90, 90, 100, Color{8, 4, 12, 255});
        Circ(500, GROUND_Y - 90, 45, Color{8, 4, 12, 255});
        Rect(0, GROUND_Y + 20, SCREEN_W, 80, Color{58, 46, 58, 255});
        Torch(110, GROUND_Y + 20, t);
        Torch(890, GROUND_Y + 20, t);
        if (fmodf(t, 8.0f) < 0.07f) DrawRectangle(0, 0, 1000, 640, Color{255, 255, 255, 50});
    }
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
class Character;

static string DescFor(int kind, int v)
{
    if (kind == 1) return "Restores " + to_string(v) + " HP";
    if (kind == 2) return "Restores " + to_string(v) + " MP";
    return "+" + to_string(v) + " attack when equipped";
}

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

    virtual bool use(Character& c) = 0;     // true if the item was consumed
    virtual int getTypeId() const = 0;      // 1 potion, 2 mana potion, 3 weapon (icon)
};

class Potion : public Item
{
    int healAmount;

public:
    Potion(const string& n, int heal) : Item(n, DescFor(1, heal)), healAmount(heal) {}
    bool use(Character& c);
    int getTypeId() const { return 1; }
};

class ManaPotion : public Item
{
    int mpAmount;

public:
    ManaPotion(const string& n, int mp) : Item(n, DescFor(2, mp)), mpAmount(mp) {}
    bool use(Character& c);
    int getTypeId() const { return 2; }
};

class Weapon : public Item
{
    int attackBonus;

public:
    Weapon(const string& n, int bonus) : Item(n, DescFor(3, bonus)), attackBonus(bonus) {}
    bool use(Character& c);
    int getTypeId() const { return 3; }
};

Item* makeItem(int kind, const string& name, int value)
{
    if (kind == 1) return new Potion(name, value);
    if (kind == 2) return new ManaPotion(name, value);
    return new Weapon(name, value);
}

// ----------------------------------------------------------------------------
//  Inventory (composition: owns its items)
// ----------------------------------------------------------------------------
class Inventory
{
private:
    vector<Item*> items;
    Inventory(const Inventory&);
    Inventory& operator=(const Inventory&);

public:
    Inventory() {}
    ~Inventory()
    {
        for (size_t i = 0; i < items.size(); ++i) delete items[i];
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
};

// ----------------------------------------------------------------------------
//  Character (abstract base class)
// ----------------------------------------------------------------------------
class Character
{
protected:
    string name;
    int level, hp, maxHp, mp, maxMp, attack, defense, xp, gold, weaponBonus;
    Inventory inventory;

    virtual void applyLevelGains() = 0;  // each class grows differently

public:
    Character(const string& n)
        : name(n), level(1), hp(1), maxHp(1), mp(0), maxMp(0),
          attack(1), defense(0), xp(0), gold(30), weaponBonus(0) {}
    virtual ~Character() {}

    virtual string getClassName() const = 0;
    virtual int getClassId() const = 0;
    virtual string specialName() const = 0;
    virtual int specialCost() const = 0;
    virtual int specialAbility(Enemy& target) = 0;  // damage dealt, or -1 if it failed

    const string& getName() const { return name; }
    int getLevel() const { return level; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getMp() const { return mp; }
    int getMaxMp() const { return maxMp; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    int getXp() const { return xp; }
    int getGold() const { return gold; }
    int xpToNext() const { return level * 50; }
    bool isAlive() const { return hp > 0; }
    Inventory& getInventory() { return inventory; }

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
    void fullRestore() { hp = maxHp; mp = maxMp; }

    bool equipWeapon(int bonus, const string& weaponName)
    {
        if (bonus <= weaponBonus)
        {
            logMsg(weaponName + " is not better than your current weapon.");
            return false;
        }
        attack = attack - weaponBonus + bonus;
        weaponBonus = bonus;
        logMsg("You equip " + weaponName + ". Attack is now " + to_string(attack) + ".");
        return true;
    }

    void gainExp(int amount)
    {
        xp += amount;
        logMsg("You gain " + to_string(amount) + " EXP.");
        while (xp >= xpToNext())
        {
            xp -= xpToNext();
            ++level;
            applyLevelGains();
            hp = maxHp;
            mp = maxMp;
            logMsg("*** LEVEL UP! You are now level " + to_string(level) + "! ***");
        }
    }

    void basicAttack(Enemy& target)
    {
        int d = calcDamage(attack, target.getDefense());
        target.takeDamage(d);
        logMsg(name + " attacks " + target.getName() + " for " + to_string(d) + " damage.");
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
        if (!spendMp(specialCost())) { logMsg("Not enough MP!"); return -1; }
        int d = calcDamage(attack * 2, target.getDefense());
        target.takeDamage(d);
        logMsg(name + " lands a mighty Power Strike for " + to_string(d) + "!");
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
        if (!spendMp(specialCost())) { logMsg("Not enough MP!"); return -1; }
        int d = attack * 2 + 8 + randRange(0, 4);  // ignores defense
        target.takeDamage(d);
        logMsg(name + " hurls a Fireball for " + to_string(d) + " (ignores armor)!");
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
        if (!spendMp(specialCost())) { logMsg("Not enough MP!"); return -1; }
        int d = calcDamage(attack + 4, target.getDefense());
        string crit = "";
        if (rand() % 100 < 50) { d *= 2; crit = "CRITICAL! "; }
        target.takeDamage(d);
        logMsg(crit + name + " Backstabs for " + to_string(d) + "!");
        return d;
    }
};

Character* makeCharacter(int classId, const string& name)
{
    if (classId == 1) return new Warrior(name);
    if (classId == 2) return new Mage(name);
    return new Rogue(name);
}

bool Potion::use(Character& c)
{
    int healed = c.heal(healAmount);
    logMsg("You drink the " + name + " and recover " + to_string(healed) + " HP.");
    return true;
}
bool ManaPotion::use(Character& c)
{
    int got = c.restoreMp(mpAmount);
    logMsg("You drink the " + name + " and recover " + to_string(got) + " MP.");
    return true;
}
bool Weapon::use(Character& c) { return c.equipWeapon(attackBonus, name); }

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
    int unlocksLocation;  // -1 = none (winning quest)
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

    // 0 = not relevant, 1 = progress made, 2 = quest completed
    int registerKill(int loc, bool boss)
    {
        if (completed || loc != targetLocation) return 0;
        if (bossOnly && !boss) return 0;
        ++progress;
        if (progress >= required) { completed = true; return 2; }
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
    Enemy spawnBoss() const { return Enemy("Shadow Lord", 300, 24, 12, 300, 300, true); }
};

// ----------------------------------------------------------------------------
//  Game: world, combat, UI
// ----------------------------------------------------------------------------
struct ShopEntry { const char* name; int kind; int value; int cost; };
static const ShopEntry SHOP[4] = {
    {"Health Potion", 1, 40, 20}, {"Mana Potion", 2, 30, 25},
    {"Iron Sword", 3, 3, 60}, {"Steel Sword", 3, 6, 150}};

class Game
{
private:
    enum State { S_TITLE, S_CREATE, S_WORLD, S_COMBAT, S_END };
    enum PanelId { P_NONE, P_TRAVEL, P_INV, P_SHOP, P_QUESTS };
    enum Phase { PH_PLAYER, PH_PLAYER_ANIM, PH_ENEMY_ANIM, PH_END };

    Character* player;
    vector<Location> locations;
    vector<Quest> quests;
    int currentLoc, questIndex;
    bool gameWon, quit;

    State state;
    PanelId panel;
    string nameInput;
    int classChoice;
    int invScroll;
    float clock, sceneFade;

    Enemy* foe;
    int phase, result;  // result: 0 died, 1 won, 2 fled
    float phaseT, lungeHero, lungeFoe, flashHero, flashFoe;

    // ---------------- world setup ----------------
    void initWorld()
    {
        locations.clear();
        quests.clear();

        locations.push_back(Location("Eldoria Village",
            "A quiet village. You can rest and shop here.", true, true, false, 0));

        Location forest("Whispering Forest", "Tall trees whisper secrets in the dark.", true, false, false, 1);
        forest.addEnemy("Wolf", 30, 8, 2, 15, 8);
        forest.addEnemy("Bandit", 35, 9, 3, 18, 12);
        locations.push_back(forest);

        Location mine("Abandoned Mine", "Rusty tracks lead into the dark tunnels.", false, false, false, 2);
        mine.addEnemy("Cave Goblin", 50, 12, 4, 25, 15);
        mine.addEnemy("Rock Golem", 70, 14, 8, 35, 20);
        locations.push_back(mine);

        Location swamp("Cursed Swamp", "A thick fog hides things that should stay hidden.", false, false, false, 3);
        swamp.addEnemy("Bog Witch", 80, 17, 5, 45, 25);
        swamp.addEnemy("Swamp Troll", 110, 19, 9, 60, 35);
        locations.push_back(swamp);

        Location keep("Shadow Keep", "The dark fortress of the Shadow Lord.", false, false, true, 4);
        keep.addEnemy("Shadow Knight", 130, 22, 12, 80, 45);
        keep.addEnemy("Wraith", 100, 25, 8, 75, 40);
        locations.push_back(keep);

        quests.push_back(Quest("Wolves of the Forest", "Defeat 3 enemies in the Whispering Forest.", 1, false, 3, 40, 30, 2));
        quests.push_back(Quest("Clear the Mine", "Defeat 4 enemies in the Abandoned Mine.", 2, false, 4, 80, 60, 3));
        quests.push_back(Quest("Cleanse the Swamp", "Defeat 4 enemies in the Cursed Swamp.", 3, false, 4, 150, 100, 4));
        quests.push_back(Quest("Slay the Shadow Lord", "Defeat the Shadow Lord in Shadow Keep.", 4, true, 1, 500, 500, -1));

        currentLoc = 0;
        questIndex = 0;
        gameWon = false;
    }

    Item* generateLoot(int tier)
    {
        static const char* weaponNames[] = {"Hunter's Dagger", "Miner's Pickaxe", "Swamp Spear", "Shadow Edge"};
        if (tier < 1) tier = 1;
        if (tier > 4) tier = 4;
        int r = randRange(1, 100);
        if (r <= 55) return new Potion("Health Potion", 30 + 10 * tier);
        if (r <= 80) return new ManaPotion("Mana Potion", 20 + 8 * tier);
        return new Weapon(weaponNames[tier - 1], tier * 2);
    }

    void startGame()
    {
        string nm = nameInput;
        if (nm.empty()) nm = "Hero";
        delete player;
        player = makeCharacter(classChoice, nm);
        player->getInventory().add(new Potion("Health Potion", 40));
        player->getInventory().add(new Potion("Health Potion", 40));
        player->getInventory().add(new ManaPotion("Mana Potion", 30));
        initWorld();
        gLog.clear();
        gFloats.clear();
        logMsg("The Shadow Lord has cast darkness over Eldoria.");
        logMsg(nm + " the " + player->getClassName() + ", your journey begins!");
        logMsg("Explore to find enemies. Quests unlock new areas.");
        state = S_WORLD;
        panel = P_NONE;
        sceneFade = 1.0f;
    }

    void giveExp(int amount)
    {
        int lv = player->getLevel();
        player->gainExp(amount);
        if (player->getLevel() > lv) addFloat("LEVEL UP!", HERO_X, FEET_Y - 190, C_GOLD);
    }

    // ---------------- combat ----------------
    void startCombat(Enemy* e)
    {
        foe = e;
        phase = PH_PLAYER;
        result = -1;
        lungeHero = lungeFoe = flashHero = flashFoe = 0;
        state = S_COMBAT;
        panel = P_NONE;
        logMsg(e->isBoss() ? "The Shadow Lord rises from his throne!" : "A " + e->getName() + " appears!");
    }

    void beginPlayerAnim() { phase = PH_PLAYER_ANIM; phaseT = 0.6f; }

    void hitFoe(int dmg)
    {
        addFloat(to_string(dmg), FOE_X, FEET_Y - 190, Color{255, 220, 80, 255});
        flashFoe = 1;
        lungeHero = 1;
        beginPlayerAnim();
    }

    void enemyTurn()
    {
        int d = calcDamage(foe->getAttack(), player->getDefense());
        player->takeDamage(d);
        logMsg(foe->getName() + " hits " + player->getName() + " for " + to_string(d) + " damage.");
        addFloat(to_string(d), HERO_X, FEET_Y - 170, Color{255, 90, 90, 255});
        flashHero = 1;
        lungeFoe = 1;
        phase = PH_ENEMY_ANIM;
        phaseT = 0.6f;
    }

    void victory()
    {
        logMsg("You defeated the " + foe->getName() + "!");
        player->addGold(foe->getGoldReward());
        logMsg("You loot " + to_string(foe->getGoldReward()) + " gold.");
        giveExp(foe->getExpReward());
        if (rand() % 100 < 20)
        {
            Item* drop = generateLoot(locations[currentLoc].getLootTier());
            logMsg("The enemy dropped: " + drop->getName() + "!");
            player->getInventory().add(drop);
        }
        phase = PH_END;
        result = 1;
    }

    void defeat()
    {
        logMsg("You have fallen in battle...");
        phase = PH_END;
        result = 0;
    }

    void updateCombat(float dt)
    {
        lungeHero = lungeHero > dt / 0.55f ? lungeHero - dt / 0.55f : 0;
        lungeFoe = lungeFoe > dt / 0.55f ? lungeFoe - dt / 0.55f : 0;
        flashHero = flashHero > dt * 2.5f ? flashHero - dt * 2.5f : 0;
        flashFoe = flashFoe > dt * 2.5f ? flashFoe - dt * 2.5f : 0;

        if (phase == PH_PLAYER_ANIM)
        {
            phaseT -= dt;
            if (phaseT <= 0)
            {
                if (!foe->isAlive()) victory();
                else enemyTurn();
            }
        }
        else if (phase == PH_ENEMY_ANIM)
        {
            phaseT -= dt;
            if (phaseT <= 0)
            {
                if (!player->isAlive()) defeat();
                else phase = PH_PLAYER;
            }
        }
    }

    void handleKill(bool wasBoss)
    {
        if (questIndex >= (int)quests.size()) return;
        Quest& q = quests[questIndex];
        int res = q.registerKill(currentLoc, wasBoss);
        if (res == 1)
        {
            logMsg("[Quest] " + q.getTitle() + ": " + to_string(q.getProgress()) + "/" + to_string(q.getRequired()));
        }
        else if (res == 2)
        {
            logMsg("*** QUEST COMPLETE: " + q.getTitle() + " ***");
            logMsg("Reward: " + to_string(q.getRewardExp()) + " EXP, " + to_string(q.getRewardGold()) + " gold.");
            player->addGold(q.getRewardGold());
            giveExp(q.getRewardExp());
            if (q.getUnlocks() >= 0)
            {
                locations[q.getUnlocks()].setUnlocked(true);
                logMsg("New area unlocked: " + locations[q.getUnlocks()].getName() + "!");
            }
            else
            {
                gameWon = true;
            }
            ++questIndex;
        }
    }

    void endCombat()
    {
        bool wasBoss = foe->isBoss();
        int res = result;
        delete foe;
        foe = NULL;
        panel = P_NONE;
        if (res == 0)
        {
            logMsg("You wake up in Eldoria Village, robbed of half your gold.");
            player->loseHalfGold();
            player->heal(player->getMaxHp() / 2);
            currentLoc = 0;
            sceneFade = 1.0f;
        }
        else if (res == 1)
        {
            handleKill(wasBoss);
        }
        state = gameWon ? S_END : S_WORLD;
    }

    // ---------------- world actions ----------------
    void explore()
    {
        Location& loc = locations[currentLoc];
        int roll = randRange(1, 100);
        if (roll <= 60)
        {
            startCombat(new Enemy(loc.spawnEnemy()));
        }
        else if (roll <= 82)
        {
            Item* it = generateLoot(loc.getLootTier());
            logMsg("You search the area and find: " + it->getName() + "!");
            addFloat("Found " + it->getName(), HERO_X, FEET_Y - 170, Color{120, 255, 150, 255});
            player->getInventory().add(it);
        }
        else if (roll <= 92)
        {
            int g = randRange(5, 15) * loc.getLootTier();
            player->addGold(g);
            logMsg("You find a pouch with " + to_string(g) + " gold.");
            addFloat("+" + to_string(g) + " gold", HERO_X, FEET_Y - 170, C_GOLD);
        }
        else
        {
            logMsg("You wander around but find nothing of interest.");
        }
    }

    void travelTo(int i)
    {
        currentLoc = i;
        panel = P_NONE;
        sceneFade = 1.0f;
        logMsg("You travel to " + locations[i].getName() + ".");
        logMsg(locations[i].getDescription());
    }

    void rest()
    {
        if (!player->spendGold(10)) { logMsg("The inn costs 10 gold. You cannot afford it."); return; }
        player->fullRestore();
        logMsg("You rest at the inn. HP and MP restored. (-10 gold)");
        addFloat("Rested", HERO_X, FEET_Y - 170, Color{120, 255, 150, 255});
    }

    void useItem(int idx)
    {
        Inventory& inv = player->getInventory();
        Item* it = inv.get(idx);
        int hp0 = player->getHp(), mp0 = player->getMp();
        if (it->use(*player))
        {
            delete inv.removeAt(idx);
            if (player->getHp() > hp0)
                addFloat("+" + to_string(player->getHp() - hp0), HERO_X, FEET_Y - 170, Color{120, 255, 150, 255});
            if (player->getMp() > mp0)
                addFloat("+" + to_string(player->getMp() - mp0), HERO_X + 30, FEET_Y - 150, Color{110, 170, 255, 255});
            if (state == S_COMBAT)
            {
                panel = P_NONE;
                beginPlayerAnim();  // using an item costs your turn
            }
        }
    }

    // ---------------- drawing: HUD and log ----------------
    void drawHUD()
    {
        DrawRectangle(0, 0, 1000, 58, Color{10, 10, 20, 220});
        DrawRectangle(0, 58, 1000, 2, C_GOLD);
        Txt(player->getName() + " the " + player->getClassName() + "   Lv " + to_string(player->getLevel()), 14, 6, 20, WHITE);
        Bar(14, 34, 170, 16, player->getHp(), player->getMaxHp(), Color{200, 50, 50, 255},
            "HP " + to_string(player->getHp()) + "/" + to_string(player->getMaxHp()));
        Bar(194, 34, 170, 16, player->getMp(), player->getMaxMp(), Color{60, 110, 220, 255},
            "MP " + to_string(player->getMp()) + "/" + to_string(player->getMaxMp()));
        Bar(374, 34, 170, 16, player->getXp(), player->xpToNext(), Color{210, 180, 60, 255},
            "XP " + to_string(player->getXp()) + "/" + to_string(player->xpToNext()));
        if (state == S_COMBAT && foe)
        {
            Txt(foe->getName(), 590, 6, 22, foe->isBoss() ? Color{255, 90, 210, 255} : Color{255, 130, 110, 255});
            Bar(590, 34, 300, 16, foe->getHp(), foe->getMaxHp(), Color{170, 40, 70, 255},
                "HP " + to_string(foe->getHp()) + "/" + to_string(foe->getMaxHp()));
        }
        else
        {
            Txt(locations[currentLoc].getName(), 590, 6, 22, C_GOLD);
            Txt("ATK " + to_string(player->getAttack()) + "   DEF " + to_string(player->getDefense()) +
                    "   Gold " + to_string(player->getGold()), 590, 34, 18, WHITE);
        }
    }

    void drawBottom()
    {
        DrawRectangle(0, 428, 1000, 212, Color{12, 10, 20, 255});
        DrawRectangle(0, 428, 1000, 3, C_GOLD);
        DrawRectangleRec(R(10, 440, 565, 190), Color{22, 20, 34, 255});
        DrawRectangleLinesEx(R(10, 440, 565, 190), 2, Color{110, 100, 130, 255});
        BeginScissorMode(14, 444, 557, 182);
        int n = (int)gLog.size();
        for (int i = 0; i < 7 && i < n; i++)
            Txt(gLog[n - 1 - i], 20, 598.0f - i * 24.0f, 17, Alpha(Color{235, 235, 220, 255}, 1.0f - i * 0.12f));
        EndScissorMode();
    }

    Rectangle slot(int i) { return R(595.0f + (i % 2) * 200.0f, 442.0f + (i / 2) * 47.0f, 190, 41); }

    // ---------------- drawing: screens ----------------
    void drawTitle()
    {
        DrawScene(4, clock);
        DrawFoe("Shadow Lord", 790, 520, 1.5f, clock);
        Txt("SHADOWBOUND", 68, 88, 84, Color{0, 0, 0, 200});
        Txt("SHADOWBOUND", 64, 84, 84, C_GOLD);
        Txt("A fantasy RPG of light against shadow", 70, 184, 24, Color{235, 230, 220, 255});
        if (Button(R(70, 290, 260, 56), "New Game")) { state = S_CREATE; nameInput = ""; classChoice = 1; }
        if (Button(R(70, 362, 260, 56), "Quit")) quit = true;
    }

    void drawCreate()
    {
        DrawScene(0, clock);
        DrawRectangle(0, 0, 1000, 640, Alpha(BLACK, 0.5f));
        TxtC("Create your hero", 500, 18, 38, C_GOLD);

        int ch;
        while ((ch = GetCharPressed()) > 0)
            if (ch >= 32 && ch <= 125 && nameInput.size() < 12) nameInput += (char)ch;
        if (IsKeyPressed(KEY_BACKSPACE) && !nameInput.empty()) nameInput.erase(nameInput.size() - 1);

        Txt("Name:", 330, 84, 24, WHITE);
        Rectangle box = R(410, 76, 260, 40);
        DrawRectangleRec(box, Color{15, 15, 25, 255});
        DrawRectangleLinesEx(box, 2, C_GOLD);
        string shown = nameInput;
        if (((int)(clock * 2)) % 2 == 0) shown += "_";
        Txt(shown, box.x + 10, box.y + 8, 24, WHITE);

        static const char* cname[3] = {"Warrior", "Mage", "Rogue"};
        static const char* l1[3] = {"HP 120    MP 20", "HP 80    MP 60", "HP 95    MP 30"};
        static const char* l2[3] = {"ATK 12    DEF 8", "ATK 7    DEF 3", "ATK 10    DEF 5"};
        static const char* l3[3] = {"Power Strike (10 MP)", "Fireball (15 MP)", "Backstab (10 MP)"};
        static const char* l4[3] = {"A heavy, reliable hit", "Magic that ignores armor", "50% chance to crit"};
        for (int i = 0; i < 3; i++)
        {
            Rectangle card = R(80.0f + i * 290.0f, 140, 260, 360);
            bool sel = classChoice == i + 1;
            DrawRectangleRec(card, sel ? Color{52, 46, 84, 245} : Color{22, 20, 34, 235});
            DrawRectangleLinesEx(card, sel ? 4 : 2, sel ? C_GOLD : Color{110, 100, 130, 255});
            DrawHero(i + 1, card.x + 130, card.y + 200, 1.0f, clock);
            TxtC(cname[i], card.x + 130, card.y + 218, 28, C_GOLD);
            TxtC(l1[i], card.x + 130, card.y + 256, 20, WHITE);
            TxtC(l2[i], card.x + 130, card.y + 282, 20, WHITE);
            TxtC(l3[i], card.x + 130, card.y + 310, 18, Color{150, 220, 255, 255});
            TxtC(l4[i], card.x + 130, card.y + 334, 16, Color{190, 190, 210, 255});
            if (!gClickUsed && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                CheckCollisionPointRec(GetMousePosition(), card))
            {
                classChoice = i + 1;
                gClickUsed = true;
            }
        }
        if (Button(R(380, 540, 240, 56), "Begin Adventure") || IsKeyPressed(KEY_ENTER)) startGame();
    }

    void drawWorld()
    {
        DrawScene(currentLoc, clock);
        DrawHero(player->getClassId(), HERO_X, FEET_Y, 1.1f, clock);
        drawHUD();
        drawBottom();

        bool free = (panel == P_NONE);
        bool village = (currentLoc == 0);
        if (Button(slot(0), "Explore", free && !locations[currentLoc].isSafe())) explore();
        if (Button(slot(1), "Travel", free)) panel = P_TRAVEL;
        if (Button(slot(2), "Inventory", free)) { panel = P_INV; invScroll = 0; }
        if (Button(slot(3), "Quests", free)) panel = P_QUESTS;
        if (Button(slot(4), "Rest at inn (10g)", free && village)) rest();
        if (Button(slot(5), "Village shop", free && village)) panel = P_SHOP;
        if (Button(slot(6), "Challenge boss", free && locations[currentLoc].hasBoss()))
            startCombat(new Enemy(locations[currentLoc].spawnBoss()));
        if (Button(slot(7), "Quit", free)) quit = true;

        drawPanels();
    }

    void drawCombat(float dt)
    {
        updateCombat(dt);
        DrawScene(currentLoc, clock);

        float hx = HERO_X + sinf((1.0f - lungeHero) * PI_F) * 90.0f;
        float fx = FOE_X - sinf((1.0f - lungeFoe) * PI_F) * 90.0f;
        if (player->isAlive())
        {
            gFlash = flashHero;
            DrawHero(player->getClassId(), hx, FEET_Y, 1.1f, clock);
            gFlash = 0;
        }
        else
        {
            Rect(HERO_X - 20, FEET_Y - 52, 40, 52, Color{140, 140, 150, 255});
            Circ(HERO_X, FEET_Y - 52, 20, Color{140, 140, 150, 255});
        }
        if (!(phase == PH_END && result == 1))
        {
            gFlash = flashFoe;
            DrawFoe(foe->getName(), fx, FEET_Y, foe->isBoss() ? 1.4f : 1.3f, clock);
            gFlash = 0;
        }
        drawHUD();
        drawBottom();

        if (phase == PH_END)
        {
            const char* label = result == 1 ? "Victory! Continue" : result == 2 ? "Continue" : "Wake up in village";
            if (Button(R(595, 442, 390, 70), label)) endCombat();
            return;
        }

        bool myTurn = (phase == PH_PLAYER) && panel == P_NONE;
        if (Button(slot(0), "Attack", myTurn))
        {
            int before = foe->getHp();
            player->basicAttack(*foe);
            hitFoe(before - foe->getHp());
        }
        if (Button(slot(1), player->specialName() + " (" + to_string(player->specialCost()) + " MP)",
                   myTurn && player->getMp() >= player->specialCost()))
        {
            int before = foe->getHp();
            if (player->specialAbility(*foe) >= 0) hitFoe(before - foe->getHp());
        }
        if (Button(slot(2), "Use item", myTurn && player->getInventory().size() > 0))
        {
            panel = P_INV;
            invScroll = 0;
        }
        if (Button(slot(3), "Flee", myTurn))
        {
            if (foe->isBoss())
            {
                logMsg("There is no escape from the Shadow Lord!");
                beginPlayerAnim();
            }
            else if (rand() % 100 < 50)
            {
                logMsg("You escaped!");
                phase = PH_END;
                result = 2;
            }
            else
            {
                logMsg("You failed to flee!");
                beginPlayerAnim();
            }
        }
        if (panel == P_INV) drawPanels();
    }

    void drawEnd()
    {
        DrawScene(0, clock);
        DrawRectangle(0, 0, 1000, 640, Alpha(BLACK, 0.4f));
        for (int i = 0; i < 60; i++)
        {
            float px = fmodf(i * 97.0f + sinf(clock + i) * 30.0f + 1000.0f, 1000.0f);
            float py = fmodf(clock * 70.0f + i * 53.0f, 640.0f);
            Color c = (i % 3 == 0) ? C_GOLD : (i % 3 == 1) ? Color{255, 120, 120, 255} : Color{120, 200, 255, 255};
            Circ(px, py, 4, c);
        }
        TxtC("THE SHADOW LORD FALLS", 500, 50, 56, C_GOLD);
        TxtC("Light returns to Eldoria!", 500, 120, 30, WHITE);
        DrawHero(player->getClassId(), 500, 470, 1.4f, clock);
        TxtC(player->getName() + " the " + player->getClassName() + " (Level " + to_string(player->getLevel()) +
                 ") is a legend.", 500, 494, 26, WHITE);
        if (Button(R(300, 560, 190, 52), "Play again"))
        {
            delete player;
            player = NULL;
            state = S_TITLE;
        }
        if (Button(R(510, 560, 190, 52), "Quit")) quit = true;
    }

    // ---------------- pop-up panels ----------------
    void drawPanels()
    {
        if (panel == P_NONE) return;
        if (IsKeyPressed(KEY_ESCAPE)) { panel = P_NONE; return; }
        Rectangle r = R(150, 60, 700, 350);

        if (panel == P_TRAVEL)
        {
            DrawFrame(r, "Travel");
            for (int i = 0; i < (int)locations.size(); i++)
            {
                Location& L = locations[i];
                float y = r.y + 50 + i * 48;
                DrawRectangleRec(R(r.x + 16, y, r.width - 32, 42), Color{40, 36, 60, 255});
                Txt(L.getName(), r.x + 28, y + 3, 22, L.isUnlocked() ? WHITE : Color{120, 120, 130, 255});
                Txt(L.isUnlocked() ? L.getDescription() : "???", r.x + 28, y + 26, 14, Color{190, 190, 210, 255});
                if (i == currentLoc)
                    Txt("(you are here)", r.x + r.width - 160, y + 12, 18, C_GOLD);
                else if (!L.isUnlocked())
                    Txt("[LOCKED]", r.x + r.width - 120, y + 12, 18, Color{220, 90, 90, 255});
                else if (Button(R(r.x + r.width - 110, y + 5, 84, 32), "Go"))
                {
                    travelTo(i);
                    return;
                }
            }
        }
        else if (panel == P_INV)
        {
            DrawFrame(r, "Inventory   (Gold: " + to_string(player->getGold()) + ")");
            Inventory& inv = player->getInventory();
            const int rows = 7;
            int maxScroll = inv.size() > rows ? inv.size() - rows : 0;
            invScroll -= (int)GetMouseWheelMove();
            if (invScroll < 0) invScroll = 0;
            if (invScroll > maxScroll) invScroll = maxScroll;
            if (inv.size() == 0) TxtC("Your pack is empty.", r.x + r.width / 2, r.y + 150, 24, LIGHTGRAY);
            for (int i = 0; i < rows && invScroll + i < inv.size(); i++)
            {
                int idx = invScroll + i;
                Item* it = inv.get(idx);
                float y = r.y + 48 + i * 36;
                DrawRectangleRec(R(r.x + 16, y, r.width - 32, 32), Color{40, 36, 60, 255});
                DrawItemIcon(it->getTypeId(), r.x + 38, y + 16);
                Txt(it->getName(), r.x + 62, y + 6, 20, WHITE);
                Txt(it->getDescription(), r.x + 280, y + 9, 16, Color{190, 190, 210, 255});
                if (Button(R(r.x + r.width - 110, y + 2, 84, 28), "Use"))
                {
                    useItem(idx);
                    break;
                }
            }
            if (maxScroll > 0) Txt("Mouse wheel scrolls the list", r.x + 20, r.y + 318, 16, LIGHTGRAY);
        }
        else if (panel == P_SHOP)
        {
            DrawFrame(r, "Village Shop   (Gold: " + to_string(player->getGold()) + ")");
            for (int i = 0; i < 4; i++)
            {
                float y = r.y + 50 + i * 58;
                DrawRectangleRec(R(r.x + 16, y, r.width - 32, 52), Color{40, 36, 60, 255});
                DrawItemIcon(SHOP[i].kind, r.x + 44, y + 26);
                Txt(SHOP[i].name, r.x + 76, y + 6, 22, WHITE);
                Txt(DescFor(SHOP[i].kind, SHOP[i].value), r.x + 76, y + 30, 16, Color{190, 190, 210, 255});
                if (Button(R(r.x + r.width - 130, y + 10, 100, 32), "Buy " + to_string(SHOP[i].cost) + "g",
                           player->getGold() >= SHOP[i].cost))
                {
                    player->spendGold(SHOP[i].cost);
                    player->getInventory().add(makeItem(SHOP[i].kind, SHOP[i].name, SHOP[i].value));
                    logMsg(string("You bought ") + SHOP[i].name + ".");
                }
            }
        }
        else if (panel == P_QUESTS)
        {
            DrawFrame(r, "Quests");
            for (int i = 0; i < (int)quests.size(); i++)
            {
                const Quest& q = quests[i];
                float y = r.y + 50 + i * 62;
                DrawRectangleRec(R(r.x + 16, y, r.width - 32, 56), Color{40, 36, 60, 255});
                if (q.isCompleted())
                {
                    Txt("DONE", r.x + 28, y + 8, 18, Color{90, 210, 120, 255});
                    Txt(q.getTitle(), r.x + 100, y + 6, 22, WHITE);
                    Txt(q.getDescription(), r.x + 100, y + 33, 16, Color{150, 150, 165, 255});
                }
                else if (i == questIndex)
                {
                    Txt("ACTIVE", r.x + 28, y + 8, 18, C_GOLD);
                    Txt(q.getTitle(), r.x + 100, y + 6, 22, WHITE);
                    Txt(q.getDescription(), r.x + 100, y + 33, 16, Color{190, 190, 210, 255});
                    Txt(to_string(q.getProgress()) + "/" + to_string(q.getRequired()), r.x + r.width - 80, y + 16, 24, C_GOLD);
                }
                else
                {
                    Txt("LOCKED", r.x + 28, y + 8, 18, Color{120, 120, 130, 255});
                    Txt("???", r.x + 100, y + 6, 22, Color{120, 120, 130, 255});
                }
            }
        }
        if (Button(R(r.x + r.width / 2 - 60, r.y + r.height - 44, 120, 34), "Close")) panel = P_NONE;
    }

    void drawFloats(float dt)
    {
        for (size_t i = 0; i < gFloats.size();)
        {
            FloatText& f = gFloats[i];
            f.life -= dt;
            f.y -= 45.0f * dt;
            if (f.life <= 0) { gFloats.erase(gFloats.begin() + i); continue; }
            float a = f.life * 2.0f;
            TxtC(f.text, f.x + 2, f.y + 2, 30, Alpha(BLACK, a));
            TxtC(f.text, f.x, f.y, 30, Alpha(f.color, a));
            ++i;
        }
    }

public:
    Game()
        : player(NULL), currentLoc(0), questIndex(0), gameWon(false), quit(false),
          state(S_TITLE), panel(P_NONE), classChoice(1), invScroll(0), clock(0), sceneFade(0),
          foe(NULL), phase(PH_PLAYER), result(-1), phaseT(0),
          lungeHero(0), lungeFoe(0), flashHero(0), flashFoe(0) {}

    ~Game()
    {
        delete player;
        delete foe;
    }

    bool wantsQuit() const { return quit; }

    void frame()
    {
        float dt = GetFrameTime();
        clock += dt;
        gClickUsed = false;
        if (sceneFade > 0) sceneFade -= dt * 2.5f;
        if (sceneFade < 0) sceneFade = 0;

        BeginDrawing();
        ClearBackground(BLACK);
        switch (state)
        {
            case S_TITLE:  drawTitle(); break;
            case S_CREATE: drawCreate(); break;
            case S_WORLD:  drawWorld(); break;
            case S_COMBAT: drawCombat(dt); break;
            case S_END:    drawEnd(); break;
        }
        drawFloats(dt);
        if (sceneFade > 0) DrawRectangle(0, 0, 1000, 640, Alpha(BLACK, sceneFade));
        EndDrawing();
    }
};

// ----------------------------------------------------------------------------
int main()
{
    srand((unsigned int)time(NULL));
    InitWindow((int)SCREEN_W, (int)SCREEN_H, "Shadowbound");
    SetExitKey(KEY_NULL);  // ESC closes panels instead of the window
    SetTargetFPS(60);
    {
        Game game;
        while (!WindowShouldClose() && !game.wantsQuit()) game.frame();
    }
    CloseWindow();
    return 0;
}
