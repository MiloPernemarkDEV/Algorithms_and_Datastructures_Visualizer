# DA Assignment - Sorting and Pathfinding Visualizer

Raylib + C++ project containing:

- A sorting visualizer (G requirement)
- A maze/pathfinding visualizer (VG requirement)

## Features

### Sorting Visualizer

Implemented sorting scenes:

- Bubble Sort
- Heap Sort
- Insertion Sort

Each sorting scene includes:

- Real-time visualization of the algorithm
- Start / Pause / Reset / Shuffle buttons
- Comparison and swap (or shift) counters
- Scene switching from the scene selector panel

### Maze Pathfinding Visualizer

Implemented pathfinding algorithms:

- BFS (Breadth-First Search)
- DFS (Depth-First Search)

Maze scene includes:

- 25x25 maze with walls
- Guaranteed solvable maze generation
- Step-by-step exploration visualization
- Final path highlight when found
- Mouse animation walking toward the goal ("cheese" bonus)

## Controls

### Scene Selector (left panel)

- Bubble
- Heap
- Insert
- Maze
- Main Menu

### Sorting Scene Buttons

- Start
- Pause
- Reset
- Shuffle

### Maze Scene Buttons

- BFS
- DFS
- Start
- Pause
- Reset
- New Maze

## Build Requirements

- Windows
- Visual Studio 2022 (or compatible MSVC toolset)
- Raylib installed

Project is configured to use local Raylib paths (example):

- Include path: `C:\raylib\raylib\src\`
- Library path: `C:\raylib\raylib\lib\`

If your Raylib installation path is different, update the paths in:

- `DAassignment/DAassignment.vcxproj`

## Build and Run

1. Open `DAassignment.slnx` in Visual Studio.
2. Select configuration: `Debug | x64` (or `Release | x64`).
3. Build the `DAassignment` project.
4. Run the project.

## Assignment Checklist

### G

- Sorting visualizer implemented
- At least 3 sorting algorithms implemented
- Scene switching via button press implemented
- Comparisons/swaps info shown

### VG

- All G requirements completed
- Maze visualizer implemented
- Maze size is at least 25x25
- Maze has walls and is solvable
- At least 2 pathfinding algorithms implemented (BFS + DFS)
- Mouse path animation bonus implemented
