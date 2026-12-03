#include "Point.h"
#include <cmath>  // For sqrt function (distance calculation)

// Constructor - initialize a point object
Point::Point(float startX, float startY, float r, int value)
    : x(startX), y(startY), radius(r), collected(false), pointValue(value) {
    // Parameters:
    // startX, startY - where to place the point
    // r - how big the point is (default 5 pixels)
    // value - how many points it's worth (default 1)
}

// Destructor - clean up when point is deleted
Point::~Point() {
}

// Getter functions - return private variables
float Point::getX() const {
    return x;
}

float Point::getY() const {
    return y;
}

float Point::getRadius() const {
    return radius;
}

bool Point::isCollected() const {
    return collected;
}

int Point::getPointValue() const {
    return pointValue;
}

// Setter functions - modify private variables
void Point::setCollected(bool c) {
    collected = c;
}

void Point::resetPoint(float newX, float newY) {
    x = newX;
    y = newY;
    collected = false;  // Mark as not collected again
}

// COLLISION DETECTION - the important part!
bool Point::checkCollision(float playerX, float playerY, float playerW, float playerH) {
    // This checks if the player rectangle touches this point circle
    // Returns true if they overlap, false otherwise
    
    // Step 1: Find the closest point on the rectangle to the circle center
    // This is the most important part of circle-rectangle collision
    
    // Clamp the circle's center point to the rectangle's boundaries
    float closestX = x;
    float closestY = y;
    
    // If circle center X is to the left of rectangle, clamp it to left edge
    if (x < playerX) {
        closestX = playerX;
    }
    // If circle center X is to the right of rectangle, clamp it to right edge
    else if (x > playerX + playerW) {
        closestX = playerX + playerW;
    }
    
    // Same for Y axis
    if (y < playerY) {
        closestY = playerY;
    }
    else if (y > playerY + playerH) {
        closestY = playerY + playerH;
    }
    
    // Step 2: Calculate distance from circle center to closest point on rectangle
    // Using Pythagorean theorem: distance = sqrt((x2-x1)² + (y2-y1)²)
    float distanceX = x - closestX;
    float distanceY = y - closestY;
    float distance = std::sqrt(distanceX * distanceX + distanceY * distanceY);
    
    // Step 3: If distance is less than radius, they're touching!
    return distance < radius;
}

// COLLISION DETECTION EXPLANATION:
//
// Why this algorithm?
// - Circle-Circle collision is easy: distance < radius1 + radius2
// - Rectangle-Rectangle collision is easy: check overlapping edges
// - Circle-Rectangle is harder: need "closest point" algorithm
//
// Example scenario:
//   Player rectangle at (100, 100) size 30x30
//   Point circle at (90, 110) radius 10
//
//   Step 1: Closest point on rectangle to circle center (90, 110):
//     - X=90 is LEFT of rectangle (100), so clamp to 100
//     - Y=110 is INSIDE rectangle (100 to 130), so keep 110
//     - Closest point = (100, 110)
//
//   Step 2: Distance from (90, 110) to (100, 110):
//     - distanceX = 90 - 100 = -10
//     - distanceY = 110 - 110 = 0
//     - distance = sqrt(100 + 0) = 10
//
//   Step 3: Is 10 < 10 (radius)? NO, just touching!
//           (You might use <= for inclusive collision)
//
// This algorithm works for:
// - Circle completely inside rectangle
// - Circle partially overlapping rectangle
// - Circle touching rectangle edge
// - Circle completely outside rectangle
