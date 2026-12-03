# C++ Learning Guide - Game Development Concepts

This guide explains every important C++ concept used in the game, from beginner to intermediate.

## 🎓 Table of Contents

1. [Object-Oriented Programming (OOP)](#object-oriented-programming)
2. [Classes and Objects](#classes-and-objects)
3. [Pointers and Memory Management](#pointers-and-memory-management)
4. [Game Loop Architecture](#game-loop-architecture)
5. [Collision Detection Math](#collision-detection-math)
6. [STL Containers (vector)](#stl-containers)
7. [Random Numbers](#random-numbers)

---

## Object-Oriented Programming

**What is it?**
OOP is a way of organizing code around "objects" rather than functions. Each object has:
- **State** (data/variables)
- **Behavior** (functions/methods)

**Real-world analogy:**
```
Car (object)
├── State: color, speed, position
└── Behavior: accelerate(), brake(), turn()

Player (our game object)
├── State: x, y, score
└── Behavior: moveUp(), moveDown(), addScore()
```

**Why use OOP?**
- Easier to organize large projects
- Reusable code
- Clearer structure
- Mimics real-world concepts

---

## Classes and Objects

### What is a Class?

A **class** is a blueprint. An **object** is an instance of that class.

```cpp
// BLUEPRINT (Class)
class Player {
public:
    float x, y;
    int score;
    
    void moveUp() {
        y -= 5;
    }
};

// INSTANCES (Objects)
Player player1;  // First player object
Player player2;  // Second player object - different from player1!

player1.x = 100;
player2.x = 200;  // Doesn't affect player1.x
```

### Public vs Private

```cpp
class Player {
private:
    // Only Player class can access these
    float x, y;
    int score;
    
public:
    // Anyone can access these
    float getX() const {
        return x;
    }
    
    void addScore(int points) {
        score += points;
    }
};

// Usage:
Player p;
// p.x = 100;           // ❌ ERROR! x is private
p.addScore(10);         // ✓ OK! addScore is public
float pos = p.getX();   // ✓ OK! getX is public
```

**Why?**
- **Encapsulation** - hide internal details
- **Data protection** - prevent accidental misuse
- **Flexible changes** - can change internals without affecting other code

### Constructors and Destructors

**Constructor** - runs when object is created:
```cpp
class Player {
public:
    float x, y;
    
    Player(float startX, float startY) {
        x = startX;
        y = startY;
        std::cout << "Player created at (" << x << ", " << y << ")" << std::endl;
    }
};

Player p(100, 200);  // Constructor called! Prints message
```

**Destructor** - runs when object is destroyed:
```cpp
class Player {
public:
    Player() {
        std::cout << "Created" << std::endl;
    }
    
    ~Player() {  // Destructor (tilde ~)
        std::cout << "Destroyed" << std::endl;
    }
};

{
    Player p;  // Constructor called
}              // Destructor called as scope ends
```

**Use cases:**
- Constructor: Initialize variables, set up resources
- Destructor: Free memory, close files, cleanup

### const Keyword

```cpp
// const after function name = won't modify object
float getX() const {
    return x;  // ✓ OK
    // x = 100;  // ❌ ERROR! Can't modify
}

// const variable = can't change
const int MAX_SCORE = 9999;
// MAX_SCORE = 10000;  // ❌ ERROR!

// const parameter = won't modify parameter
void setPosition(const Player& p) {
    // Can read p
    // Can't modify p
}
```

---

## Pointers and Memory Management

### What is a Pointer?

A **pointer** stores a memory address:

```cpp
int x = 100;
int* ptr = &x;  // & means "address of"

std::cout << ptr;     // Prints: 0x7fff5fbff8ac (memory address)
std::cout << *ptr;    // Prints: 100 (dereference: get value at address)

*ptr = 200;           // Change value
std::cout << x;       // Prints: 200 (x was changed!)
```

**Visual:**
```
Memory Layout:
Address    Value
0x1000     [    100    ]  <- x
0x1004     [  0x1000   ]  <- ptr (stores address of x)

*ptr = 200;
Address    Value
0x1000     [    200    ]  <- x (changed!)
0x1004     [  0x1000   ]
```

### Stack vs Heap

**Stack Allocation (Automatic):**
```cpp
Player p(100, 200);  // Created on stack
// Automatically deleted when goes out of scope
{
    Player p;
}  // p deleted here automatically
```

**Heap Allocation (Manual):**
```cpp
Player* p = new Player(100, 200);  // Created on heap
// Must manually delete!
delete p;  // Free memory
p = nullptr;  // Good practice - prevent accidental reuse
```

**Comparison:**
| Aspect | Stack | Heap |
|--------|-------|------|
| Speed | Fast | Slightly slower |
| Size | Limited | Larger |
| Lifetime | Automatic | Manual |
| Use case | Simple objects | Large/long-lived objects |

**Why use heap in our game?**
```cpp
// Game objects must exist for entire game run
Game* game = new Game(800, 600);
// ... game runs for 10 minutes ...
delete game;  // Free when done
```

### Pointer Syntax

```cpp
int x = 100;
int* ptr = &x;           // & = get address

std::cout << ptr;        // Address (0x1234...)
std::cout << *ptr;       // Value (100)
std::cout << &ptr;       // Address of pointer

// With objects:
Player* p = new Player();
p->x = 100;              // -> access member through pointer
p->moveUp();             // Same as (*p).x and (*p).moveUp()
```

---

## Game Loop Architecture

### Frame-Based vs Event-Based

**Frame-Based (what we use):**
```
while (running) {
    handle_input()
    update_logic()
    render_graphics()
    sleep_to_maintain_fps()
}
```
Runs continuously, same flow every frame. Standard for games.

**Event-Based:**
Reacts only to events (mouse click, key press). Used in GUIs.

### FPS and Frame Timing

```cpp
const int FPS = 60;
const int FRAME_DELAY = 1000 / FPS;  // 16.67 milliseconds

Uint32 frameStart = SDL_GetTicks();

// ... do game stuff ...

int frameTime = SDL_GetTicks() - frameStart;
if (frameTime < FRAME_DELAY) {
    SDL_Delay(FRAME_DELAY - frameTime);  // Wait remainder
}
```

**Why 60 FPS?**
- Human eye perceives smooth motion at 60+ fps
- Below 30 fps feels choppy
- 60 fps is industry standard

### Input Processing

```cpp
SDL_Event event;
while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) {
        running = false;
    }
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_UP) {
            player->moveUp();
        }
    }
}
```

**Key points:**
- SDL_PollEvent gets ONE event from queue
- Loop keeps calling until no more events
- Non-blocking - doesn't wait for events

---

## Collision Detection Math

### Circle-Rectangle Collision

This is the hardest math in the game:

```
Scenario: Player rectangle vs Point circle

Rectangle: (x=100, y=100, w=30, h=30)
Circle: (x=115, y=110, radius=10)

    y=100           y=130
     ┌─────────────┐
     │  (100,100)  │
     │   Player    │
     │  Rectangle  │
     │      ●(115,110) <- Circle center
     └─────────────┘
     x=100       x=130
```

**Algorithm:**
1. Find closest point on rectangle to circle center
2. Calculate distance from circle center to that point
3. If distance < radius, collision!

**Step-by-step:**

```cpp
// Step 1: Clamp circle center to rectangle bounds
float closestX = circleX;
float closestY = circleY;

if (circleX < rectX) closestX = rectX;
if (circleX > rectX + rectW) closestX = rectX + rectW;

if (circleY < rectY) closestY = rectY;
if (circleY > rectY + rectH) closestY = rectY + rectH;

// Now (closestX, closestY) is closest point on rectangle to circle

// Step 2: Calculate distance using Pythagorean theorem
// distance = √((x2-x1)² + (y2-y1)²)
float dx = circleX - closestX;
float dy = circleY - closestY;
float distance = sqrt(dx*dx + dy*dy);

// Step 3: Compare with radius
return distance < circleRadius;
```

### Pythagorean Theorem

```
Triangle:
        C
       /|
    c / |
     /  | b
    /   |
   /    |
  A─────B
    a

Theorem: a² + b² = c²

Example:
  a = 3, b = 4
  c² = 9 + 16 = 25
  c = 5

In code:
  distance = sqrt(3*3 + 4*4) = sqrt(25) = 5
```

---

## STL Containers

### Vector (Dynamic Array)

```cpp
#include <vector>

std::vector<int> numbers;

// Add elements
numbers.push_back(10);  // [10]
numbers.push_back(20);  // [10, 20]
numbers.push_back(30);  // [10, 20, 30]

// Access elements
std::cout << numbers[0];       // 10
std::cout << numbers.size();   // 3

// Iterate
for (int num : numbers) {
    std::cout << num;  // Prints: 10 20 30
}

// Remove
numbers.pop_back();  // [10, 20]

// Clear
numbers.clear();  // []
```

**In our game:**
```cpp
std::vector<Point*> points;  // Vector of Point pointers

// Add points
points.push_back(new Point(100, 200, 5));

// Check all points
for (Point* p : points) {
    if (p->checkCollision(...)) {
        // Handle collision
    }
}

// Clean up
for (Point* p : points) {
    delete p;
}
points.clear();
```

---

## Random Numbers

### Generating Random Numbers

```cpp
#include <cstdlib>    // rand, srand
#include <ctime>      // time

srand(time(0));  // Seed with current time (do once at start)

int random = rand();           // 0 to RAND_MAX (system dependent)
int randomX = rand() % 800;    // 0 to 799
int randomX = rand() % 600 + 100;  // 100 to 699

// In our game:
float randomX = rand() % (screenWidth - 20) + 10;
float randomY = rand() % (screenHeight - 20) + 10;
```

**Why seed with time()?**
- Without seed, program generates same random sequence every run
- time(0) gives different seed each run
- Results in different random points each game

**Modern C++ (C++11+):**
```cpp
#include <random>

std::mt19937 gen(time(0));  // Better random generator
std::uniform_int_distribution<> dis(0, 799);

int randomX = dis(gen);  // More random than rand()
```

---

## Summary - Putting It All Together

### Game Architecture:

```
main.cpp
    ↓
creates Game object
    ↓
Game::initialize()
    - Creates SDL window
    - Creates Player object
    - Spawns Point objects in vector
    ↓
Game::run()
    - Loop 60 times per second:
        - handleInput() (process keyboard)
        - update() (move player, check collisions)
        - render() (draw everything)
    ↓
User closes window
    ↓
Game::cleanup()
    - Delete all Point objects
    - Delete Player object
    - Destroy SDL window
    ↓
Program ends
```

### Key Learnings:

1. **OOP** - Organize code into classes
2. **Encapsulation** - Private data, public interface
3. **Pointers** - Reference objects, manage memory
4. **Game Loop** - Input → Update → Render
5. **Collision Detection** - Math-based intersection
6. **STL Containers** - Manage multiple objects (vector)
7. **Memory Management** - new/delete for heap allocation

---

## 🎯 Next Steps to Learn More

1. **Add features:**
   - Score display on screen (needs text rendering)
   - Sound effects
   - Difficulty progression
   - Different types of points

2. **Advanced OOP:**
   - Inheritance (make Enemy class inheriting from GameObject)
   - Virtual functions (polymorphism)
   - Interfaces/pure virtual classes

3. **More algorithms:**
   - Pathfinding (A* algorithm)
   - Physics simulation
   - Particle systems

4. **Graphics:**
   - Sprite animation
   - Particle effects
   - Lighting and shaders

5. **Performance:**
   - Spatial partitioning (faster collision detection)
   - Object pooling (reduce allocation/deallocation)
   - Profiling and optimization
