# Game Architecture Guide - Visual Explanations

This guide provides visual diagrams and flow charts to help you understand how the game works.

## 📊 Class Relationships

### Inheritance/Composition Diagram

```
┌─────────────────────────────────┐
│           Game                  │
│  (Main Manager)                 │
├─────────────────────────────────┤
│ - Player* player                │
│ - vector<Point*> points         │
│ - SDL_Window* window            │
│ - SDL_Renderer* renderer        │
├─────────────────────────────────┤
│ + initialize()                  │
│ + handleInput()                 │
│ + update()                      │
│ + render()                      │
│ + run()                         │
│ + checkCollisions()             │
│ + cleanup()                     │
└────────────┬────────────────────┘
             │
             ├─────────────────────────┐
             │                         │
             ▼                         ▼
    ┌──────────────────┐      ┌──────────────────┐
    │     Player       │      │      Point       │
    │ (Blue Square)    │      │  (Red Circle)    │
    ├──────────────────┤      ├──────────────────┤
    │ - x, y: float    │      │ - x, y: float    │
    │ - width, height  │      │ - radius: float  │
    │ - score: int     │      │ - collected: bool│
    │ - speed: float   │      │ - pointValue: int│
    ├──────────────────┤      ├──────────────────┤
    │ + moveUp()       │      │ + getX/Y()       │
    │ + moveDown()     │      │ + checkCollision│
    │ + moveLeft()     │      │ + resetPoint()   │
    │ + moveRight()    │      │ + setCollected() │
    │ + addScore()     │      └──────────────────┘
    │ + getScore()     │
    │ + update()       │
    └──────────────────┘

Legend:
    - = private member
    + = public member
```

## 🎮 Game Loop Flow

### High-Level Flow

```
START PROGRAM
    ↓
    ├─→ main() [Entry Point]
    ├─→ Create Game object
    ├─→ game->initialize()
    │   ├─→ SDL_Init()
    │   ├─→ Create window
    │   ├─→ Create renderer
    │   ├─→ Create player
    │   └─→ Spawn points
    │
    ├─→ game->run() [GAME LOOP - 60 times per second]
    │   │
    │   ├─→ handleInput()
    │   │   └─→ SDL_PollEvent()
    │   │       └─→ player->moveUp/Down/Left/Right()
    │   │
    │   ├─→ update()
    │   │   ├─→ player->update()
    │   │   ├─→ checkCollisions()
    │   │   └─→ Spawn new points if needed
    │   │
    │   ├─→ render()
    │   │   ├─→ Clear screen
    │   │   ├─→ Draw points
    │   │   ├─→ Draw player
    │   │   └─→ SDL_RenderPresent()
    │   │
    │   ├─→ Frame rate limiting
    │   │   └─→ Sleep if frame too fast
    │   │
    │   └─→ Repeat until quit ↑
    │
    ├─→ game->cleanup()
    │   ├─→ Delete all points
    │   ├─→ Delete player
    │   ├─→ Destroy window/renderer
    │   └─→ SDL_Quit()
    │
    ├─→ Delete game object
    │
    └─→ PROGRAM ENDS
```

### Per-Frame Detailed Flow

```
One Frame (16.67 milliseconds at 60 FPS)

┌─────────────────────────────────────────┐
│ FRAME START                             │
│ frameStart = SDL_GetTicks()             │
└──────────────┬──────────────────────────┘
               │
┌──────────────▼──────────────────────────┐
│ HANDLE INPUT                            │
│ Check for keyboard/mouse events         │
│ Move player if key pressed              │
└──────────────┬──────────────────────────┘
               │
┌──────────────▼──────────────────────────┐
│ UPDATE LOGIC                            │
│ • Update player position (boundary)     │
│ • Check collisions                      │
│ • Respawn collected points              │
│ • Update game state                     │
└──────────────┬──────────────────────────┘
               │
┌──────────────▼──────────────────────────┐
│ RENDER GRAPHICS                         │
│ • Clear screen (black)                  │
│ • Draw all points (red)                 │
│ • Draw player (blue)                    │
│ • Send to screen                        │
└──────────────┬──────────────────────────┘
               │
┌──────────────▼──────────────────────────┐
│ FRAME RATE LIMITING                     │
│ frameTime = SDL_GetTicks() - frameStart │
│ if (frameTime < 16.67ms):               │
│     sleep(16.67ms - frameTime)          │
└──────────────┬──────────────────────────┘
               │
               └────→ Loop Back (60 times/sec)
```

## 💾 Memory Layout During Game

### Heap Memory (Dynamic Allocation)

```
Heap Memory Layout:

┌─────────────────────────────────────────┐
│        Game Object (1 instance)         │
│  ├─ screenWidth = 800                   │
│  ├─ screenHeight = 600                  │
│  ├─ isRunning = true                    │
│  └─ pointers to Player & Point objects  │
└────────────────┬────────────────────────┘
                 │
      ┌──────────┴──────────┐
      │                     │
      ▼                     ▼
┌──────────────┐      ┌──────────────────────┐
│ Player*      │      │ vector<Point*>       │
│ ├─ x=400     │      │ ├─ Point* → Heap    │
│ ├─ y=300     │      │ ├─ Point* → Heap    │
│ ├─ width=30  │      │ ├─ Point* → Heap    │
│ ├─ height=30 │      │ ├─ Point* → Heap    │
│ └─ score=42  │      │ ├─ Point* → Heap    │
└──────────────┘      │ ├─ Point* → Heap    │
                      │ └─ (10 total)       │
                      └──────────────────────┘
                              │
                      ┌───────┴───────┐
                      │               │
                      ▼               ▼
                  ┌─────────┐     ┌─────────┐
                  │Point    │     │Point    │
                  │x=100    │     │x=200    │
                  │y=150    │     │y=250    │
                  │r=5      │     │r=5      │
                  └─────────┘     └─────────┘
                      ...and 8 more...

Stack Memory:
┌──────────────────┐
│ main() variables │
├──────────────────┤
│ game pointer     │──→ Points to Game object on Heap
│ return address   │
└──────────────────┘
```

## 🎯 Collision Detection Process

### Step-by-Step Visualization

```
Scenario: Check if player collected a point

Player Rectangle:          Point Circle:
x=100, y=100              x=115, y=110
w=30, h=30                radius=10

Screen Layout:
    0        50       100      150
    |---------|---------|---------|
 50 |
100 |        ┌──────────────┐
    |        │              │
150 |        │      ●       │
    |        │              │
200 |        └──────────────┘
    0        50       100      150


COLLISION CHECK STEPS:

Step 1: Find Closest Point on Rectangle to Circle Center
────────────────────────────────────────────────────────
  Circle center: (115, 110)
  Rectangle bounds: x=[100,130], y=[100,130]
  
  circleX = 115
  100 < 115 < 130  →  keep circleX = 115
  
  circleY = 110
  100 < 110 < 130  →  keep circleY = 110
  
  Result: Closest point = (115, 110)
  (Circle is INSIDE rectangle!)


Step 2: Calculate Distance
──────────────────────────
  From (115, 110) to (115, 110)
  
  dx = 115 - 115 = 0
  dy = 110 - 110 = 0
  distance = √(0² + 0²) = √0 = 0


Step 3: Compare with Radius
────────────────────────────
  distance (0) < radius (10)?
  
  YES! COLLISION DETECTED! ✓


Collision Response:
  • Mark point as collected
  • Add 1 to player score
  • Respawn point at random location
```

### Non-Collision Example

```
Player at x=100, y=100, w=30, h=30
Point at x=50, y=80, radius=5

Step 1: Clamp circle to rectangle
  circleX=50, rectX_min=100, rectX_max=130
  50 < 100  →  clamp to 100
  
  circleY=80, rectY_min=100, rectY_max=130
  80 < 100  →  clamp to 100
  
  Closest point on rectangle: (100, 100)

Step 2: Calculate distance
  From (50, 80) to (100, 100)
  dx = 50 - 100 = -50
  dy = 80 - 100 = -20
  distance = √(2500 + 400) = √2900 ≈ 53.9

Step 3: Compare
  distance (53.9) < radius (5)?
  NO! No collision ✗
```

## 📈 Data Flow

### Input to Output Pipeline

```
User Input
    │
    ├─→ Keyboard pressed (arrow key)
    │
    ▼
SDL_PollEvent()
    │
    ├─→ Event stored in SDL_Event struct
    │
    ▼
handleInput()
    │
    ├─→ Check event type (KEYDOWN)
    ├─→ Check which key (SDLK_UP, SDLK_LEFT, etc.)
    │
    ▼
Player::moveUp()  (example)
    │
    ├─→ Modify player.y -= speed
    │
    ▼
update()
    │
    ├─→ Player::update() - clamp to screen bounds
    ├─→ checkCollisions() - detect interactions
    │
    ▼
render()
    │
    ├─→ Clear screen
    ├─→ Draw player at new position
    │
    ▼
Screen Update
    │
    └─→ User sees player moved!
```

### Score Tracking

```
Player collides with Point
    │
    ├─→ point->isCollected() == false
    │
    ▼
player->addScore(point->getPointValue())
    │
    ├─→ player.score += 1
    │
    ▼
render()  (next frame)
    │
    ├─→ Display score value (needs text rendering)
    │   [Not implemented in basic version]
    │
    ▼
Game Over
    │
    └─→ Output: "Final Score: 42"
```

## 🔄 Object Lifecycle

### Player Object Lifecycle

```
START
 │
 ├─→ new Player(...) [Constructor called]
 │   ├─→ Set x, y position
 │   ├─→ Set width, height
 │   ├─→ Initialize score = 0
 │   └─→ Set speed = 5
 │
 ├─→ GAME LOOP [Runs 60 times/second]
 │   ├─→ Each frame: player->update()
 │   │   └─→ Boundary checking
 │   ├─→ Each frame: player->moveUp/Down/Left/Right()
 │   │   └─→ Modify x or y
 │   ├─→ Collision: player->addScore()
 │   │   └─→ Increment score
 │   └─→ Each frame: render player at current position
 │
 ├─→ Game ends
 │
 └─→ delete player [Destructor called]
    ├─→ Free memory
    ├─→ (No dynamic allocations, so nothing special)
    └─→ Object destroyed
```

### Point Object Lifecycle

```
[For each point in game]

START
 │
 ├─→ new Point(...) [Constructor]
 │   ├─→ Set x, y position (random)
 │   ├─→ Set radius
 │   ├─→ Set collected = false
 │   └─→ Set pointValue = 1
 │
 ├─→ GAME LOOP
 │   ├─→ render() - Draw point (if not collected)
 │   ├─→ checkCollisions() - Check if player touched
 │   │
 │   ├─→ IF COLLISION:
 │   │   ├─→ point->setCollected(true)
 │   │   ├─→ point not drawn next frame
 │   │   ├─→ point->resetPoint(newX, newY)
 │   │   │   ├─→ x, y = new random location
 │   │   │   └─→ collected = false
 │   │   └─→ Back to normal (rendered again)
 │   │
 │   └─→ Repeat until game ends
 │
 ├─→ Game ends
 │
 └─→ delete point [Destructor]
    └─→ Free memory
```

## 📱 SDL2 Integration

### SDL2 Components Used

```
SDL2 Library
│
├─→ SDL_Init()
│   └─→ Initialize SDL systems (video, audio, etc.)
│
├─→ SDL_CreateWindow()
│   └─→ Create game window (800x600)
│
├─→ SDL_CreateRenderer()
│   └─→ Create graphics renderer
│
├─→ SDL_PollEvent()
│   └─→ Get keyboard/mouse events
│
├─→ SDL_RenderClear()
│   └─→ Clear screen (fill with color)
│
├─→ SDL_SetRenderDrawColor()
│   └─→ Set drawing color (RGB)
│
├─→ SDL_RenderDrawPoint()
│   └─→ Draw single pixel
│
├─→ SDL_RenderFillRect()
│   └─→ Draw filled rectangle
│
├─→ SDL_RenderPresent()
│   └─→ Display rendered frame
│
├─→ SDL_GetTicks()
│   └─→ Get current time (milliseconds)
│
├─→ SDL_Delay()
│   └─→ Sleep for milliseconds
│
└─→ SDL_Quit()
    └─→ Clean up and exit SDL
```

### Rendering Pipeline

```
Rendering Each Frame:

SDL_RenderClear()
    ↓
    ├─→ Fill screen with background color (dark blue)
    ├─→ All previous frame content erased
    │
SDL_SetRenderDrawColor(red)
    ├─→ Set drawing color to red
    │
    ├─→ For each point: SDL_RenderDrawPoint()
    │   └─→ Draw filled circle (multiple points in circle pattern)
    │
SDL_SetRenderDrawColor(blue)
    ├─→ Set drawing color to blue
    │
    ├─→ SDL_RenderFillRect()
    │   └─→ Draw player rectangle
    │
SDL_RenderPresent()
    └─→ Display all drawn content on screen
        └─→ User sees new frame!
```

## 🎓 Learning Paths

### Path 1: Understanding Game Structure (Beginner)
```
1. Read main.cpp
   └─→ Understand entry point
2. Read Game::initialize()
   └─→ See initialization sequence
3. Read Game::run()
   └─→ Understand game loop concept
4. Read handleInput()
   └─→ See how input works
5. Read update()
   └─→ See game logic
6. Read render()
   └─→ See graphics drawing
```

### Path 2: Understanding OOP (Intermediate)
```
1. Read Player.h - class interface
   └─→ What public functions exist?
2. Read Player.cpp - class implementation
   └─→ How do they work?
3. Compare Point.h/cpp
   └─→ Similar structure, different logic
4. See how Game uses them
   └─→ Polymorphism, composition
5. Understand encapsulation
   └─→ Private data, public interface
```

### Path 3: Understanding Collision Detection (Advanced)
```
1. Study Point::checkCollision()
   └─→ Circle-rectangle algorithm
2. Understand Pythagorean theorem
   └─→ Distance calculation
3. Visualize collision scenarios
   └─→ Circle at different positions
4. Implement your own collision
   └─→ Circle-circle, rectangle-rectangle
```

---

This guide provides the visual thinking needed to understand game architecture!
