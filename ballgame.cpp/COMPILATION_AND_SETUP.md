# How to Compile and Run the Game - Complete Guide

## 📋 Files You Now Have

```
Game Project/
├── main.cpp
├── Game.h
├── Game.cpp
├── Player.h
├── Player.cpp
├── Point.h
├── Point.cpp
├── CMakeLists.txt
├── GAME_PROJECT_STRUCTURE.md
├── COMPILATION_AND_SETUP.md
└── README.md (to create)
```

## 🔧 Prerequisites - Install SDL2

SDL2 is the graphics library we're using to draw on screen.

### **Linux (Ubuntu/Debian)**
```bash
sudo apt-get update
sudo apt-get install libsdl2-dev
```

### **macOS**
```bash
brew install sdl2
```

### **Windows**
1. Download from: https://libsdl.org/download-2.0.php
2. Download "SDL2-2.X.X.tar.gz"
3. Extract to a known location
4. In CMakeLists.txt, add:
   ```cmake
   set(SDL2_PATH "C:/path/to/SDL2")
   ```

## ✅ Verify SDL2 Installation

### Linux/macOS:
```bash
pkg-config --modversion sdl2
# Should output: 2.0.X or higher
```

### Windows:
Check if SDL2 is in your system PATH

## 🚀 Compile Using CMake (Recommended)

### Step 1: Organize your files
```bash
mkdir PointCollectionGame
cd PointCollectionGame

# Copy all .cpp, .h, and CMakeLists.txt here
# mkdir src  (optional - reorganize files into src folder)
```

### Step 2: Create build directory
```bash
mkdir build
cd build
```

### Step 3: Run CMake
```bash
cmake ..
# On Windows, might need to specify generator:
# cmake .. -G "Visual Studio 16 2019"
```

This generates build files (Makefiles on Linux/macOS, Visual Studio files on Windows)

### Step 4: Compile
```bash
# Linux/macOS:
make

# Windows (if using Visual Studio):
cmake --build . --config Release
```

### Step 5: Run the game
```bash
# Linux/macOS:
./bin/PointCollectionGame
# or:
./PointCollectionGame

# Windows:
.\bin\Release\PointCollectionGame.exe
```

## 🎮 Compile Using g++ (Simple Method)

If CMake is too complicated, use g++ directly:

```bash
g++ -std=c++17 src/main.cpp src/Game.cpp src/Player.cpp src/Point.cpp \
    -o PointCollectionGame \
    $(pkg-config --cflags --libs sdl2)
```

Then run:
```bash
./PointCollectionGame
```

## ❌ Troubleshooting

### Error: "SDL2 not found"
**Solution:** 
- Linux: `sudo apt-get install libsdl2-dev`
- macOS: `brew install sdl2`
- Windows: Install SDL2 development libraries

### Error: "undefined reference to SDL_*"
**Solution:** Make sure SDL2 is linked in CMakeLists.txt:
```cmake
target_link_libraries(PointCollectionGame ${SDL2_LIBRARIES})
```

### Error: "No rule to make target"
**Solution:** 
- Delete `build` folder
- Run `cmake ..` again
- Then `make` again

### Game runs but no window appears
**Solution:** Check terminal output for error messages

### Compilation fails with C++ errors
**Solution:** Make sure you're using C++17:
```bash
g++ -std=c++17 ...
# or in CMakeLists.txt:
set(CMAKE_CXX_STANDARD 17)
```

## 🔍 What Each Command Does

```bash
mkdir build              # Create build directory
cd build                # Enter build directory
cmake ..                # Tell CMake where source files are
                        # Reads CMakeLists.txt and generates Makefiles
make                    # Compile the code
                        # Reads Makefiles and calls g++/clang
./game                  # Run the executable
```

## 📊 Understanding the Build Process

```
Source Files (*.cpp, *.h)
        ↓
    CMake
    (reads CMakeLists.txt)
        ↓
Makefiles / Visual Studio Files
        ↓
    Compiler (g++/clang/MSVC)
        ↓
Object Files (*.o)
        ↓
    Linker
    (links with SDL2 library)
        ↓
Executable (PointCollectionGame)
        ↓
        Run!
```

## 🎯 Quick Compilation Commands

### One-liner compile:
```bash
cd build && cmake .. && make && cd .. && ./PointCollectionGame
```

### or with g++:
```bash
g++ -std=c++17 *.cpp -o game $(pkg-config --cflags --libs sdl2) && ./game
```

## 💾 Common File Locations

### After compilation, files are organized like:
```
PointCollectionGame/
├── build/
│   ├── CMakeFiles/          (CMake internals)
│   ├── Makefile              (build instructions)
│   ├── CMakeCache.txt        (CMake config)
│   └── bin/
│       └── PointCollectionGame    (the executable!)
├── src/
│   └── (your source files)
└── CMakeLists.txt
```

## 🐛 Debug Mode

If you want to debug with breakpoints:

```bash
# Compile with debug symbols
cmake .. -DCMAKE_BUILD_TYPE=Debug
make

# Run with debugger
gdb ./bin/PointCollectionGame
```

## 🔥 Clean Build

If something goes wrong and you want to start fresh:

```bash
rm -rf build/
mkdir build
cd build
cmake ..
make
```

This removes all old build files and compiles from scratch.

## ✨ Tips

1. **Use CMake** - it's the professional standard
2. **Keep source files organized** - use `src/` directory
3. **Use `-Wall -Wextra` flags** for warnings:
   ```cmake
   add_compile_options(-Wall -Wextra)
   ```
4. **Add optimization for release:**
   ```bash
   cmake .. -DCMAKE_BUILD_TYPE=Release
   ```
5. **Use an IDE** - CLion, VS Code with C++ extension, or Visual Studio

## 🎮 Running the Game

Once compiled successfully:

```bash
./PointCollectionGame
```

**What you should see:**
1. A window opens (800×600 pixels)
2. Blue square (player) in center
3. Red dots (points) scattered around
4. Use arrow keys to move the blue square
5. Collect all red dots to increase score
6. More points spawn as you collect them

**How to quit:**
- Press ESC
- Click window close button
