#include "Game.h"
#include <SDL3/SDL.h>
#include <iostream>
#include <random>    // For random number generation
#include <ctime>     // For seeding random

// Constructor - initialize game variables
Game::Game(int width, int height)
    : screenWidth(width), screenHeight(height), isRunning(false),
      frameCount(0), pointsPerRound(10),
      player(nullptr), window(nullptr), renderer(nullptr) {
}

// Destructor - clean up everything
Game::~Game() {
    cleanup();
}

// Initialize SDL and create window
bool Game::initialize() {
    // Step 1: Initialize SDL library
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Step 2: Create the game window
    // SDL_WINDOW_SHOWN means the window is visible immediately
    window = SDL_CreateWindow(
        "Point Collection Game",        // Window title
        SDL_WINDOWPOS_CENTERED,         // X position (centered)
        SDL_WINDOWPOS_CENTERED,         // Y position (centered)
        screenWidth, screenHeight,      // Size
        SDL_WINDOW_SHOWN                // Flags
    );
    
    if (!window) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }
    
    // Step 3: Create renderer (for drawing graphics)
    renderer = SDL_CreateRenderer(
        window,
        -1,                             // Use default graphics driver
        SDL_RENDERER_ACCELERATED        // Use hardware acceleration
    );
    
    if (!renderer) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }
    
    // Step 4: Create player in the center of screen
    player = new Player(
        screenWidth / 2 - 15,   // X position (center, adjusted for width)
        screenHeight / 2 - 15,  // Y position (center, adjusted for height)
        30,                     // Width
        30,                     // Height
        screenWidth, screenHeight
    );
    
    // Step 5: Spawn initial points
    spawnPoints(pointsPerRound);
    
    // Step 6: Set game as running
    isRunning = true;
    
    // Step 7: Seed random number generator
    srand(time(0));
    
    return true;
}

// Handle keyboard input
void Game::handleInput() {
    SDL_Event event;
    
    // SDL_PollEvent retrieves events from the queue
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                // Window close button clicked
                isRunning = false;
                break;
                
            case SDL_KEYDOWN:
                // Key pressed - handle arrow keys
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                    case SDLK_w:
                        player->moveUp();
                        break;
                    case SDLK_DOWN:
                    case SDLK_s:
                        player->moveDown();
                        break;
                    case SDLK_LEFT:
                    case SDLK_a:
                        player->moveLeft();
                        break;
                    case SDLK_RIGHT:
                    case SDLK_d:
                        player->moveRight();
                        break;
                    case SDLK_ESCAPE:
                        isRunning = false;
                        break;
                }
                break;
        }
    }
}

// Update game logic
void Game::update() {
    frameCount++;  // Increment frame counter
    
    // Update player (keeps within bounds)
    player->update();
    
    // Check for collisions
    checkCollisions();
    
    // Spawn more points if all collected (optional difficulty increase)
    int uncollectedCount = 0;
    for (Point* p : points) {
        if (!p->isCollected()) {
            uncollectedCount++;
        }
    }
    
    if (uncollectedCount < 3) {  // Spawn new points if less than 3 remain
        spawnPoints(5);
    }
}

// Check collisions between player and points
void Game::checkCollisions() {
    for (Point* point : points) {
        // Skip if already collected
        if (point->isCollected()) {
            continue;
        }
        
        // Check if player collides with this point
        if (point->checkCollision(
            player->getX(), player->getY(),
            player->getWidth(), player->getHeight()
        )) {
            // Collision detected!
            point->setCollected(true);
            player->addScore(point->getPointValue());
            
            // Respawn the point at random location
            point->resetPoint(
                rand() % (screenWidth - 20) + 10,
                rand() % (screenHeight - 20) + 10
            );
        }
    }
}

// Spawn random points on screen
void Game::spawnPoints(int count) {
    for (int i = 0; i < count; i++) {
        float randomX = rand() % (screenWidth - 20) + 10;
        float randomY = rand() % (screenHeight - 20) + 10;
        
        Point* newPoint = new Point(randomX, randomY, 5, 1);
        points.push_back(newPoint);
    }
}

// Render - draw everything on screen
void Game::render() {
    // Step 1: Clear screen with background color (dark blue)
    SDL_SetRenderDrawColor(renderer, 20, 20, 40, 255);  // R, G, B, A
    SDL_RenderClear(renderer);
    
    // Step 2: Draw all points (collectibles)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);  // Red
    for (Point* point : points) {
        if (!point->isCollected()) {
            // Draw circle (simplified as filled circle)
            int x = point->getX();
            int y = point->getY();
            int r = point->getRadius();
            
            // Simple circle drawing using Midpoint algorithm
            for (int i = -r; i <= r; i++) {
                for (int j = -r; j <= r; j++) {
                    if (i*i + j*j <= r*r) {
                        SDL_RenderDrawPoint(renderer, x + i, y + j);
                    }
                }
            }
        }
    }
    
    // Step 3: Draw player (blue square)
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);  // Blue
    SDL_Rect playerRect = {
        (int)player->getX(),
        (int)player->getY(),
        (int)player->getWidth(),
        (int)player->getHeight()
    };
    SDL_RenderFillRect(renderer, &playerRect);
    
    // Step 4: Present the rendered frame to screen
    SDL_RenderPresent(renderer);
}

// Main game loop
void Game::run() {
    const int FPS = 60;                    // 60 frames per second
    const int FRAME_DELAY = 1000 / FPS;   // Milliseconds per frame (16.67 ms)
    
    Uint32 frameStart;  // When frame started
    int frameTime;      // How long frame took
    
    while (isRunning) {
        frameStart = SDL_GetTicks();  // Get current time in milliseconds
        
        // Game loop: Input -> Update -> Render
        handleInput();
        update();
        render();
        
        // Frame rate limiting - maintain 60 FPS
        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);  // Wait remainder of frame
        }
    }
}

// Check collisions
void Game::checkCollisions() {
    for (Point* point : points) {
        if (point->isCollected()) continue;
        
        if (point->checkCollision(
            player->getX(), player->getY(),
            player->getWidth(), player->getHeight()
        )) {
            point->setCollected(true);
            player->addScore(point->getPointValue());
            
            point->resetPoint(
                rand() % (screenWidth - 20) + 10,
                rand() % (screenHeight - 20) + 10
            );
        }
    }
}

// Reset game
void Game::resetGame() {
    player->resetScore();
    for (Point* p : points) {
        p->setCollected(false);
    }
}

// Cleanup - free memory
void Game::cleanup() {
    // Delete all points
    for (Point* p : points) {
        delete p;
    }
    points.clear();
    
    // Delete player
    if (player) {
        delete player;
        player = nullptr;
    }
    
    // Destroy SDL objects
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    
    SDL_Quit();
}

// Getter functions
bool Game::getIsRunning() const {
    return isRunning;
}

Player* Game::getPlayer() const {
    return player;
}

int Game::getFrameCount() const {
    return frameCount;
}
