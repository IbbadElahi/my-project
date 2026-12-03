#ifndef PLAYER_H
#define PLAYER_H

// This file defines what a Player object is and what it can do
// It's called a "header file" - it declares the interface
// The actual implementation is in Player.cpp

class Player {
private:
    // Private variables - only this class can access them
    float x, y;              // Player's position on screen (top-left corner)
    float width, height;     // Player's size
    float speed;             // How fast the player moves
    int score;               // Points collected
    
    // Boundary variables - player can't leave screen
    float maxX, maxY;        // Screen width and height
    
public:
    // Public functions - other code can call these
    
    // Constructor - runs when Player object is created
    Player(float startX, float startY, float w, float h, float screenWidth, float screenHeight);
    
    // Destructor - runs when Player object is destroyed
    ~Player();
    
    // Movement functions
    void moveUp();           // Move player up
    void moveDown();         // Move player down
    void moveLeft();         // Move player left
    void moveRight();        // Move player right
    void stopMovement();     // Stop all movement
    
    // Getter functions - return private variables safely
    float getX() const;      // Return player's X position
    float getY() const;      // Return player's Y position
    float getWidth() const;  // Return player's width
    float getHeight() const; // Return player's height
    int getScore() const;    // Return player's score
    
    // Setter functions - modify private variables safely
    void addScore(int points);  // Increase score
    void resetScore();          // Reset score to 0
    
    // Update function - called every frame to update position
    void update();
};

#endif // PLAYER_H
