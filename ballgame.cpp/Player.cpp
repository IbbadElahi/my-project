#include "Player.h"
#include <algorithm>  // For std::min and std::max (clamping values)

// Constructor - initializes the player
// Parameters: starting position (x, y), size (width, height), screen dimensions
Player::Player(float startX, float startY, float w, float h, float screenWidth, float screenHeight)
    : x(startX), y(startY), width(w), height(h), speed(5.0f), score(0),
      maxX(screenWidth), maxY(screenHeight) {
    // The : after the function name is "member initializer list"
    // It sets the private variables before the function body runs
    
    // Example: x(startX) means "set x to the value of startX parameter"
}

// Destructor - runs when player object is deleted
// We don't need to delete anything (no dynamic memory), so it's empty
Player::~Player() {
}

// Movement functions - set velocity or update position
void Player::moveUp() {
    y -= speed;  // Decrease Y (moving up on screen)
}

void Player::moveDown() {
    y += speed;  // Increase Y (moving down on screen)
}

void Player::moveLeft() {
    x -= speed;  // Decrease X (moving left on screen)
}

void Player::moveRight() {
    x += speed;  // Increase X (moving right on screen)
}

void Player::stopMovement() {
    // This function doesn't do anything right now
    // But it's here for future use (if we add velocity-based movement)
}

// Update function - called every frame
// Keeps player within screen boundaries
void Player::update() {
    // Clamp X position (keep it between 0 and maxX - width)
    // This prevents the player from going off the left or right side
    if (x < 0) x = 0;
    if (x + width > maxX) x = maxX - width;
    
    // Clamp Y position (keep it between 0 and maxY - height)
    // This prevents the player from going off the top or bottom
    if (y < 0) y = 0;
    if (y + height > maxY) y = maxY - height;
}

// Getter functions - return private variables
float Player::getX() const {
    return x;
}

float Player::getY() const {
    return y;
}

float Player::getWidth() const {
    return width;
}

float Player::getHeight() const {
    return height;
}

int Player::getScore() const {
    return score;
}

// Setter functions - modify private variables
void Player::addScore(int points) {
    score += points;  // Add points to total score
}

void Player::resetScore() {
    score = 0;  // Set score back to zero
}

// EXPLANATION OF KEY CONCEPTS:
//
// 1. CONST keyword:
//    - "const" after function name means function doesn't modify object
//    - Example: "float getX() const" won't change x value
//    - Getters should be const
//
// 2. BOUNDARY CHECKING:
//    - Prevents player from leaving screen
//    - Uses if statements to clamp position
//    - This is important for collision detection later
//
// 3. PRIVATE vs PUBLIC:
//    - Private variables (x, y, score) can't be accessed directly from outside
//    - Must use getter/setter functions
//    - This is "encapsulation" - protects data from misuse
//
// 4. MEMBER INITIALIZER LIST:
//    - The ": x(startX), y(startY)..." after constructor
//    - More efficient than setting in function body
//    - Runs before the constructor body
