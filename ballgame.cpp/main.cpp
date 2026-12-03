#include "Game.h"
#include <iostream>

// MAIN ENTRY POINT
// This is the first code that runs when you execute the program
// Think of it as the "start button" for your game

int main(int argc, char* argv[]) {
    // argc = argument count (number of command line arguments)
    // argv = argument values (the actual arguments as strings)
    // We don't use them in this simple game, but it's standard practice
    
    std::cout << "================================" << std::endl;
    std::cout << "  POINT COLLECTION GAME v1.0   " << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << std::endl;
    std::cout << "CONTROLS:" << std::endl;
    std::cout << "  Arrow Keys or WASD - Move" << std::endl;
    std::cout << "  ESC - Quit" << std::endl;
    std::cout << std::endl;
    std::cout << "OBJECTIVE:" << std::endl;
    std::cout << "  Collect as many red points as possible!" << std::endl;
    std::cout << std::endl;
    
    // Screen dimensions
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;
    
    // Create game instance
    // This allocates memory for a new Game object
    Game* game = new Game(SCREEN_WIDTH, SCREEN_HEIGHT);
    
    std::cout << "Initializing game..." << std::endl;
    
    // Initialize SDL and create window
    if (!game->initialize()) {
        std::cerr << "Failed to initialize game!" << std::endl;
        delete game;  // Clean up before exiting
        return 1;     // Return error code
    }
    
    std::cout << "Game initialized successfully!" << std::endl;
    std::cout << "Starting game loop..." << std::endl;
    std::cout << std::endl;
    
    // Run the game loop
    // This will continue until the player closes the window or presses ESC
    game->run();
    
    // Print final score
    std::cout << std::endl;
    std::cout << "Game Over!" << std::endl;
    std::cout << "Final Score: " << game->getPlayer()->getScore() << std::endl;
    
    // Clean up - delete game object (calls destructor which frees all memory)
    delete game;
    game = nullptr;  // Set to nullptr after deletion (good practice)
    
    std::cout << "Thanks for playing!" << std::endl;
    
    return 0;  // Return success code
}

// IMPORTANT CONCEPTS EXPLAINED:
//
// 1. POINTER ALLOCATION ("new" keyword):
//    Game* game = new Game(800, 600);
//    - Creates a new Game object on the HEAP (dynamic memory)
//    - game is a POINTER (stores the memory address)
//    - Why? Because object lifetime is controlled by us
//
// 2. POINTER CLEANUP ("delete" keyword):
//    delete game;
//    - Deallocates the memory
//    - Calls the destructor (cleanup code)
//    - MUST do this or memory is wasted (memory leak!)
//
// 3. NULL SAFETY:
//    game = nullptr;
//    - Set to nullptr after deletion
//    - Prevents accidental reuse of deleted pointer
//
// 4. RETURN CODES:
//    return 0;  means success
//    return 1;  means failure
//    The operating system can check this code
//
// 5. WHY NEW/DELETE vs. STACK ALLOCATION?
//    Stack:   Game game(800, 600);  // Deleted when main() exits
//    Heap:    Game* game = new Game(800, 600);  // We control when deleted
//    We use heap because game must exist for the entire program run
//
// MEMORY FLOW DIAGRAM:
//
//    int main() starts
//         ↓
//    Game object created (initialize called)
//         ↓
//    game->run() starts
//         ↓
//    Game loop runs (input → update → render → repeat)
//         ↓
//    Player closes window
//         ↓
//    game->run() exits
//         ↓
//    delete game (cleanup called, memory freed)
//         ↓
//    main() returns success code
//         ↓
//    Program ends
