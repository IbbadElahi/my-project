#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Point.h"
#include <vector>  // For storing multiple points

// Forward declaration - we'll use SDL_Renderer later
struct SDL_Renderer;
struct SDL_Window;

// Main Game class - manages the entire game
class Game {
private:
    // Game objects
    Player* player;                    // The player character
    std::vector<Point*> points;        // All collectible points on screen
    
    // Game state
    bool isRunning;                    // Is game still active?
    int screenWidth, screenHeight;     // Screen size
    int frameCount;                    // How many frames have passed
    int pointsPerRound;                // How many points to spawn
    
    // Display
    SDL_Window* window;                // Game window
    SDL_Renderer* renderer;            // Graphics renderer
    
public:
    // Constructor
    Game(int width, int height);
    
    // Destructor
    ~Game();
    
    // Core game functions
    bool initialize();                 // Set up SDL and create window
    void handleInput();                // Process keyboard/mouse input
    void update();                     // Update game logic
    void render();                     // Draw everything on screen
    void run();                        // Main game loop
    
    // Game logic helpers
    void spawnPoints(int count);       // Create random points on screen
    void checkCollisions();            // Check if player touched any points
    void resetGame();                  // Start fresh
    
    // Getters
    bool getIsRunning() const;
    Player* getPlayer() const;
    int getFrameCount() const;
    
    // Cleanup
    void cleanup();                    // Free memory and close SDL
};

#endif // GAME_H
