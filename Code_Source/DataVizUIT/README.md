# DataVizUIT – Data Structures Visualizer

## Project Overview

DataVizUIT is an educational C++ application designed to help students understand data structures and algorithms through interactive visualization.

You manipulate a data structure from a control panel and see the result drawn on screen, with colours showing what the last operation did (inserted, compared, found, visited).

## Objectives

- Visualize fundamental data structures.
- Understand insertion, deletion and search operations.
- Demonstrate sorting and graph algorithms.
- Provide an interactive graphical interface.
- Support algorithm animation and step-by-step execution.

## Current Status

| Part | Status |
|---|---|
| Data structures (Array, Linked List, Stack, Queue, BST, Graph) | Implemented |
| Graph algorithms (BFS, DFS, Dijkstra) | Implemented |
| SFML graphical interface (static drawing + operations) | **Implemented** |
| FR / EN language switch | **Implemented** |
| Step-by-step animation engine (`MoteurAnimation`) | Planned |
| `BubbleSort` and `Algorithme` / `GestionnaireAlgorithmes` classes | Planned |

## Features

### Data Structures

| Structure | Operations in the interface |
|---|---|
| Array | Insert (at an index or at the end), delete, search, get, clear |
| Linked List | Insert at head / tail, delete by position, search, clear |
| Stack | Push, pop, peek, clear |
| Queue | Enqueue, dequeue, front, clear |
| Binary Search Tree | Insert, delete, search (shows the comparison path), inorder traversal, clear |
| Graph (directed, weighted) | Add / remove vertices and edges, BFS, DFS, Dijkstra, circle layout, clear |

### Interface

- Tabs to switch between the six structures. Each tab keeps its own data.
- Left panel with the operations of the selected structure.
- Canvas that draws the structure (boxes, arrows, tree, graph).
- Colour code: blue = inserted / active, yellow = compared, green = found / visited.
- Graph vertices can be **dragged with the mouse**.
- Badges on the graph and tree: visit order (BFS / DFS / inorder) and shortest distances (Dijkstra).
- Status bar with the result or error of each action.
- **Language button (top right) switches between French and English** at any time.
- "Random" button fills the current structure with sample data.
- Keyboard: `Enter` runs the main action, `Tab` moves to the next field.

## Technologies

- C++17
- CMake (3.24+)
- SFML 3
- Git and GitHub

## Project Structure

```text
DataVizUIT/
├── assets/
│   └── fonts/                 DejaVuSans.ttf (UI font)
├── include/dataviz/
│   ├── application/           Application, Controleur
│   ├── structures/            Array, LinkedList, Stack, Queue, BinarySearchTree,
│   │                          Graph, Sommet, Arete, nodes
│   └── visualization/         Visualiseur, Interface, Traduction, Theme
│       └── ui/                Bouton, ChampTexte, Etiquette (widgets)
├── src/                       Implementations (same layout as include/)
├── CMakeLists.txt
└── README.md
```

How it fits together:

- `Application` opens the window and runs the event / draw loop.
- `Controleur` receives the user's actions, updates the active structure and decides what to highlight.
- `Interface` is the window chrome (tabs, panel, status bar).
- `Visualiseur` only draws; it reads the structures through `const` accessors and never changes them.

## How to Run

### 1. Requirements

| Tool | Version |
|---|---|
| C++ compiler with C++17 | GCC 11+ (MinGW-w64 on Windows), Clang or MSVC |
| CMake | 3.24 or newer |
| Ninja (recommended) or Make | any |
| Git | any |
| SFML | 3.x. Installed on the system **or** downloaded automatically by CMake (see below) |

**Windows:** install [WinLibs](https://winlibs.com/) (GCC + CMake + Ninja in one archive), unzip it, for example to `C:\Tools\mingw64`, and add its `bin` folder to your `PATH`. In PowerShell, for the current window only:

```powershell
$env:PATH = "C:\Tools\mingw64\bin;" + $env:PATH
```

**Linux (Debian / Ubuntu):**

```bash
sudo apt install build-essential cmake ninja-build git libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev libfreetype-dev
```

**macOS:** `brew install cmake ninja`

### 2. Get the code

```bash
git clone https://github.com/meryem-ZRIOUIL/DataVizUIT.git
cd DataVizUIT
```

### 3. Build

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

- The first configure **downloads and builds SFML 3.0.2** (about 5 minutes). Later builds only recompile what you changed.
- If SFML 3 is already installed on your system, CMake uses it instead.
- Without Ninja, remove `-G Ninja`.

### 4. Run

```bash
# Windows
.\build\DataVizUIT.exe

# Linux / macOS
./build/DataVizUIT
```

The `assets` folder (font) is copied next to the executable by the build.

### Running from VS Code

1. Install the extensions **C/C++** and **CMake Tools**.
2. Open the project folder, press `Ctrl+Shift+P` → **CMake: Select a Kit** and choose your GCC kit.
3. Use **Build** (`F7`) then **Run** in the bottom status bar.

### Troubleshooting (Windows)

| Problem | Fix |
|---|---|
| `Compatibility with CMake < 3.5 has been removed` | Add `"-DCMAKE_POLICY_VERSION_MINIMUM=3.5"` to the configure command (keep the quotes in PowerShell). |
| `windres` / `No such file or directory` with a path cut at a space | The **build folder** path contains a space. Build somewhere else, for example `cmake -S . -B C:/build-dataviz -G Ninja`. |
| `git-submodule: fork: Resource temporarily unavailable` while downloading SFML or FreeType | Git's helper crashes on some machines. Download the sources as zip files and tell CMake where they are: `"-DFETCHCONTENT_SOURCE_DIR_SFML=C:/libs/SFML-3.0.2" "-DFETCHCONTENT_SOURCE_DIR_FREETYPE=C:/libs/freetype-2.13.2"` (FreeType 2.13.2 from `github.com/freetype/freetype/archive/refs/tags/VER-2-13-2.zip`). |
| `no font found` at startup | Start the exe from the build folder, or keep `assets/fonts/DejaVuSans.ttf` in the project. |
| `not enough space on the disk` | Free some space on the system drive; the compiler and Git use it for temporary files. |

## Design Reference

The class design follows the "Étape 1 – Conception" document (UML class diagram: `Application`, `Controleur`, structures, algorithms, `Visualiseur`, animation). Packages map to the folders `application/`, `structures/`, `algorithms/`, `visualization/` and `animation/`. The `algorithms/` and `animation/` packages are the next steps.

## Credits

The UI font is [DejaVu Sans](https://dejavu-fonts.github.io/) (free licence, see `assets/fonts/DejaVu-LICENSE.txt`).
