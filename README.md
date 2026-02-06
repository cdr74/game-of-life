# Conway's Game of Life

A beautiful 1000x1000 implementation of Conway's Game of Life with age-based cell visualization.

## Features

- 1000x1000 grid simulation with toroidal wraparound
- Age-based color gradient (cyan → purple → red)
- Adjustable simulation speed (1-60 generations per second)
- Pause/resume functionality
- Configurable initial population density
- Real-time generation and population statistics
- 60 FPS rendering with VSync

## Tech Stack

- **Language**: C++17
- **Build System**: CMake 3.15+
- **Graphics**: OpenGL 3.3+ with GLFW 3.4
- **Math**: GLM 0.9.9.8
- **UI**: Dear ImGui v1.90.1
- **Cross-Compilation**: MinGW-w64 for Windows 11

## Building

### Prerequisites (WSL2/Linux)

```bash
sudo apt update
sudo apt install -y build-essential cmake git mingw-w64
```

### Build Commands

```bash
cd /home/chris/dev/game-of-live
mkdir -p build && cd build
cmake -DCMAKE_TOOLCHAIN_FILE=../toolchain-mingw.cmake \
      -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

### Output

- Executable: `build/bin/GameOfLife.exe` (~4 MB)
- Shaders: `build/bin/shaders/*.glsl`
- Standalone Windows executable (no external dependencies)

## Running

On Windows 11:

```bash
cd build/bin
./GameOfLife.exe
```

## Controls

- **Pause/Resume**: Toggle simulation
- **Speed**: Adjust generations per second (1-60)
- **Initial %**: Set initial population density (5-95%)
- **Restart**: Reset grid with new random configuration

## Implementation Details

### Architecture

- **Double-Buffered Grid**: Two 1000x1000 uint8_t arrays (2 MB total)
- **Texture-Based Rendering**: Single GL_LUMINANCE texture updated each frame
- **Fixed Timestep Simulation**: Accumulator pattern for consistent behavior
- **Toroidal Topology**: Edges wrap around for infinite patterns

### Conway's Rules

- Dead cell + 3 neighbors → Born (age 1)
- Live cell + 2-3 neighbors → Survives (age increases, capped at 255)
- Otherwise → Dies (age 0)

### Color Gradient

- Dead cells: Dark background (#0f0f23)
- Young cells (age 1-51): Bright cyan → Purple
- Old cells (age 52-255): Purple → Deep red

### Performance

- Frame Rate: 60 FPS (VSync limited)
- Simulation Rate: 1-60 generations/second (user-configurable)
- Memory Usage: ~2-3 MB for grids + overhead
- CPU Usage: Moderate (1M cell updates per generation)

## Common Patterns

Watch for these emergent patterns:

- **Gliders**: 5-cell patterns moving diagonally
- **Blinkers**: 3-cell oscillators (period 2)
- **Beehives**: Stable 6-cell hexagons
- **Toads**: 6-cell oscillators (period 2)
- **Glider Guns**: Structures that spawn gliders

## License

This project follows the architecture and patterns of the double-pendulum project.
