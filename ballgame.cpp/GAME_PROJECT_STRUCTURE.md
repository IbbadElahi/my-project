# Point Collection Game - Complete C++ Project Guide

## 📁 Project File Structure

```
PointCollectionGame/
│
├── src/
│   ├── main.cpp                 # Entry point - runs the game loop
│   ├── Game.h                   # Game class header
│   ├── Game.cpp                 # Game class implementation
│   ├── Player.h                 # Player class header
│   ├── Player.cpp               # Player class implementation
│   ├── Point.h                  # Point object class header
│   ├── Point.cpp                # Point object class implementation
│   └── Renderer.h               # Graphics rendering (for display)
│
├── CMakeLists.txt               # Build configuration file
├── README.md                    # Documentation
└── build/                       # Compiled output (generated)
```

## 📊 How Everything Works Together

### 1. **main.cpp** - The Starting Point
- Creates the game window
- Runs the game loop (60+ times per second)
- Handles events (player input, window close)
- Calls update and render functions

### 2. **Game.h/cpp** - The Game Manager
- Manages all game objects (player, points)
- Handles game logic (collision detection, scoring)
- Updates game state each frame
- Controls difficulty, spawning, etc.

### 3. **Player.h/cpp** - The Player Object
- Stores player position (x, y coordinates)
- Stores player size (width, height)
- Handles player movement based on input
- Has a score variable

### 4. **Point.h/cpp** - Collectible Objects
- Individual point objects scattered in the game
- Each has a position (x, y)
- Each has a size/radius
- Can be marked as "collected"

### 5. **Renderer.h** - Drawing to Screen
- Uses a graphics library (SDL2 or SFML)
- Draws the player as a square/circle
- Draws all points on screen
- Draws the score text
- Draws the game background

## 🎮 Game Flow Diagram

```
START
  ↓
Initialize Game (create player, spawn points)
  ↓
GAME LOOP (runs 60 times per second):
  ├─ Handle Input (arrow keys move player)
  ├─ Update Logic:
  │   ├─ Move player based on input
  │   ├─ Check if player collides with any point
  │   ├─ If collision → increase score, respawn point
  │   └─ Update positions
  ├─ Render (draw everything on screen):
  │   ├─ Draw background
  │   ├─ Draw player
  │   ├─ Draw all points
  │   ├─ Draw score text
  │   └─ Update screen display
  └─ Repeat until quit
  ↓
QUIT
```

## 🔧 Key Concepts Explained

### What is a Class?
A class is a blueprint for creating objects. Example:
```cpp
class Player {
public:
    float x, y;           // Position
    float width, height;  // Size
    int score;           // Score
    void move(float dx, float dy);  // Move the player
};
```

### What is Inheritance?
Making new classes from existing ones:
```cpp
class GameObject {
public:
    float x, y;
};

class Player : public GameObject {
    // Player now has x, y from GameObject
};
```

### What is Collision Detection?
Checking if two objects are touching:
```cpp
bool isColliding(Player p, Point pt) {
    // If point is within player's rectangle, they collide
    return (pt.x > p.x && pt.x < p.x + p.width &&
            pt.y > p.y && pt.y < p.y + p.height);
}
```

### What is a Game Loop?
The heart of any game - runs repeatedly:
```
while (game is running) {
    get user input
    update game logic
    render graphics
}
```

## 📦 Graphics Library Options for C++

### 1. **SDL2** (Recommended for beginners)
- Simple 2D graphics
- Easy to set up
- Good documentation
- `apt-get install libsdl2-dev` (Linux)

### 2. **SFML** (Also great)
- Easier syntax than SDL2
- Good for 2D games
- Modern C++

### 3. **OpenGL** (Advanced)
- Professional 3D graphics
- Steep learning curve
- Not recommended for first game

## 🚀 Compilation Steps

### Using CMake (recommended):
```bash
mkdir build
cd build
cmake ..
make
./PointCollectionGame
```

### Or direct compilation with g++:
```bash
g++ -std=c++17 src/main.cpp src/Game.cpp src/Player.cpp src/Point.cpp -o game -lSDL2
./game
```

## 🎯 Next Steps

1. Start with a console version (no graphics)
2. Add basic graphics (SDL2 or SFML)
3. Add collision detection
4. Add scoring system
5. Add difficulty progression (more points, faster movement)
6. Add audio/sounds
7. Add menus (start, game over, settings)

## 💡 Learning Points

- **Object-Oriented Programming**: Using classes and objects
- **Game Loop**: Understanding how games update 60 times per second
- **Collision Detection**: Math-based intersection checking
- **Graphics Rendering**: Drawing to screen
- **Event Handling**: Responding to user input
- **File Organization**: Separating code into logical files
