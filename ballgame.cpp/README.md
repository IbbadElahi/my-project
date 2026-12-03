# Point Collection Game - C++ Educational Project

A complete, educational point-collection game built from scratch in C++ using SDL2. Learn game development, OOP, and graphics programming!

## 🎮 Game Features

- **Player Movement** - Control a blue square with arrow keys
- **Point Collection** - Collect red dots to increase your score
- **Dynamic Spawning** - New points appear as you collect them
- **Smooth Graphics** - 60 FPS rendering with SDL2
- **Collision Detection** - Circle-rectangle collision math

## 📁 Project Structure

```
├── main.cpp                      # Entry point - starts the game
├── Game.h / Game.cpp             # Game manager and main loop
├── Player.h / Player.cpp         # Player object and controls
├── Point.h / Point.cpp           # Collectible point objects
├── CMakeLists.txt                # Build configuration
├── GAME_PROJECT_STRUCTURE.md     # Detailed file explanations
├── COMPILATION_AND_SETUP.md      # How to compile and run
├── LEARNING_GUIDE.md             # Educational explanations
└── README.md                     # This file
```

## 🚀 Quick Start

### Prerequisites
- C++ 17 compiler (g++, clang, or MSVC)
- SDL2 development libraries
- CMake (optional, but recommended)

### Install SDL2

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install libsdl2-dev
```

**macOS:**
```bash
brew install sdl2
```

**Windows:**
Download from: https://libsdl.org/download-2.0.php

### Compile

**Method 1: CMake (Recommended)**
```bash
mkdir build
cd build
cmake ..
make
./bin/PointCollectionGame
```

**Method 2: Direct g++ compilation**
```bash
g++ -std=c++17 *.cpp -o game $(pkg-config --cflags --libs sdl2)
./game
```

## 🎮 How to Play

- **Move**: Arrow keys or WASD
- **Collect**: Move the blue square over red dots
- **Score**: Increases as you collect points
- **Quit**: Press ESC or close window

## 📚 Learning Resources

### For Beginners
1. Start with **GAME_PROJECT_STRUCTURE.md** - understand the overall design
2. Read **LEARNING_GUIDE.md** - learn C++ concepts
3. Examine **main.cpp** - understand entry point
4. Study **Player.h/cpp** - simple class example

### For Intermediate
1. Understand **collision detection** in Point.cpp
2. Study **game loop** in Game.cpp
3. Learn about **memory management** (new/delete)
4. Explore **SDL2 graphics** in Game::render()

### Key Concepts Covered

- ✅ Object-Oriented Programming (OOP)
- ✅ Classes and Objects
- ✅ Pointers and Memory Management
- ✅ Game Loop Architecture
- ✅ Collision Detection Math
- ✅ Graphics Rendering (SDL2)
- ✅ Event Handling
- ✅ STL Containers (vector)

## 🔧 Project Files Explained

### Game.h / Game.cpp
**Main game manager**
- Initializes SDL2 window and renderer
- Implements game loop (60 FPS)
- Manages player and point objects
- Handles collision detection
- Renders graphics each frame

**Key functions:**
- `initialize()` - Set up SDL and game objects
- `handleInput()` - Process keyboard input
- `update()` - Game logic
- `render()` - Draw to screen
- `run()` - Main game loop
- `checkCollisions()` - Detect player-point collisions

### Player.h / Player.cpp
**The player character**
- Represents blue square on screen
- Handles movement (up, down, left, right)
- Tracks score
- Prevents player from leaving screen

**Key functions:**
- `moveUp/Down/Left/Right()` - Move player
- `addScore()` - Increase score
- `update()` - Boundary checking

### Point.h / Point.cpp
**Collectible objects**
- Represents red dots on screen
- Implements collision detection
- Can be respawned at new locations

**Key functions:**
- `checkCollision()` - Circle-rectangle collision math
- `resetPoint()` - Respawn at new location
- `setCollected()` - Mark as collected

## 🎯 Important Concepts

### Game Loop
```
while (game running) {
    Handle Input (keyboard)
    Update Logic (movement, collisions)
    Render Graphics (draw)
    Frame Rate Limit (60 fps)
}
```

### Collision Detection
Circle-rectangle collision using closest-point algorithm:
1. Find closest point on rectangle to circle center
2. Calculate distance
3. If distance < radius, collision!

### Object Management
```cpp
// Create on heap (explicit memory control)
Player* player = new Player(x, y, w, h);

// Use the player
player->moveUp();
int score = player->getScore();

// Clean up (IMPORTANT!)
delete player;
player = nullptr;
```

## 🎓 What You'll Learn

**C++ Fundamentals:**
- Classes and objects
- Access modifiers (public/private)
- Constructors and destructors
- Pointers and references
- Dynamic memory (new/delete)
- STL containers (vector)

**Game Development:**
- Game loop architecture
- Input handling
- Collision detection
- Graphics rendering
- Game state management
- Object lifecycle

**Software Engineering:**
- Project structure
- File organization
- Build systems (CMake)
- Code documentation
- Debugging techniques

## 📈 Enhancement Ideas

1. **Easy:**
   - Display score on screen
   - Sound effects (point collected)
   - Difficulty levels
   - Color variations

2. **Medium:**
   - Enemy objects
   - Power-ups
   - Different game modes
   - High score tracking

3. **Hard:**
   - Particle effects
   - Animation
   - Level progression
   - AI enemies with pathfinding

## 🐛 Troubleshooting

**"SDL2 not found"**
- Install SDL2 development libraries (see prerequisites)
- On Linux: `sudo apt-get install libsdl2-dev`

**"undefined reference to SDL_*"**
- Make sure SDL2 is linked in CMakeLists.txt
- Or include it in g++ command: `$(pkg-config --cflags --libs sdl2)`

**"Compilation failed"**
- Ensure C++17 support: `g++ -std=c++17`
- Check for syntax errors in code

**"Game window won't open"**
- Check console output for error messages
- Verify SDL2 is properly installed

## 📖 Documentation

- **GAME_PROJECT_STRUCTURE.md** - File organization and architecture
- **COMPILATION_AND_SETUP.md** - How to compile and run
- **LEARNING_GUIDE.md** - Detailed educational explanations
- **Code Comments** - Inline explanations in every file

## 🔗 Additional Resources

### C++ Learning
- C++ Reference: https://en.cppreference.com/
- Modern C++: https://www.cplusplus.com/
- Game Programming Patterns: https://gameprogrammingpatterns.com/

### SDL2 Documentation
- Official: https://wiki.libsdl.org/
- Tutorials: https://lazyfoo.net/tutorials/SDL/

### Game Development
- Game Engine Architecture: http://www.gameenginearchitecture.com/
- Game Development Stack Exchange: https://gamedev.stackexchange.com/

## 📝 License

Educational project - feel free to use, modify, and learn!

## 🎓 Learning Outcomes

After completing this project, you'll understand:

✅ How games work at a fundamental level
✅ How to structure a C++ project professionally
✅ Object-oriented programming principles
✅ Memory management in C++
✅ Game loop and event-driven architecture
✅ Collision detection algorithms
✅ Graphics programming with SDL2
✅ How to compile and build C++ projects

## 💡 Tips for Learning

1. **Don't just read** - write code, experiment, break things!
2. **Modify the game** - change colors, speeds, spawning patterns
3. **Add features** - implement your own ideas
4. **Debug** - use `std::cout` to print values
5. **Ask questions** - consult Learning Guide when confused

## 🚀 Next Steps

1. ✅ Compile and run the game
2. ✅ Read through LEARNING_GUIDE.md
3. ✅ Study the code in Game.cpp and understand game loop
4. ✅ Modify Point color or size in Game::render()
5. ✅ Add your own features (display score, add sounds, etc.)

---

**Happy Learning! 🎮**

Start with `COMPILATION_AND_SETUP.md` to get the game running!
