#ifndef POINT_H
#define POINT_H

// This file defines a Point object that the player collects
// Similar to Player.h, but much simpler

class Point {
private:
    float x, y;              // Position on screen
    float radius;            // Size (radius of circle)
    bool collected;          // Has this point been collected?
    int pointValue;          // How many points is this worth? (usually 1)
    
public:
    // Constructor - create a point at position (x, y)
    Point(float startX, float startY, float r = 5.0f, int value = 1);
    
    // Destructor
    ~Point();
    
    // Getter functions
    float getX() const;
    float getY() const;
    float getRadius() const;
    bool isCollected() const;
    int getPointValue() const;
    
    // Setter functions
    void setCollected(bool c);      // Mark as collected
    void resetPoint(float newX, float newY);  // Respawn at new location
    
    // Utility functions
    bool checkCollision(float playerX, float playerY, float playerW, float playerH);
    // Checks if player rectangle collides with this point circle
};

#endif // POINT_H
