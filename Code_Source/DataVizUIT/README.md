# DataVizUIT – Data Structures & Algorithms Visualizer

DataVizUIT is an execution explorer for data structure code. You run a C++ operation one line at a time and see what each line does: to the variables, to the pointers and to the structure. Then you check that you understood by predicting what comes next.

Interface languages: **French / English**. Themes: **dark (neon) / light (minimalist)**. Both can be switched at any time with the buttons on the home page and in the top bar.

## Learning mode

Every operation and algorithm opens a lesson with four parts that always describe the same instant:

- **Code:** the C++ that is running. The coloured line has *just* been executed, and conditions show whether they were true or false.
- **Drawing:** the structure after that line. Labels show which element each variable designates. A node that exists in memory but is not linked yet is marked as such.
- **Variables and call stack:** current values, with the ones that just changed in colour.
- **Explanation:** what the line did and why, with the actual values.

| Control | Effect |
|---|---|
| `→` / `←` | Execute the next line / return to the exact previous state |
| `Space` | Play or pause |
| **Detail** | Line by line, or only the key steps |
| **Predictions** | Before some lines, the application asks a question: is this condition true? which line runs next? where will this pointer go? You answer by clicking the code or the drawing. |
| `Esc` | Close the lesson |

"Animation only", at the bottom of the left panel, plays operations without the code.

### The code shown is the code that runs

Each lesson executes its own displayed lines, on the real structure, through a few macros (`pedagogie/Traceur.h`). A macro runs a statement and hands its literal text to the tracer, which finds it in the listing. The tests fail if an executed line is not in the listing, if a displayed line never runs, or if the result differs from the independent implementations in `structures/`.

To add a lesson: declare the class with `DECLARER_OPERATION`, write its listing in `source()` and the same code with the macros in `derouler()`, then add it to `GestionnaireAlgorithmes` and to the tests.
## Features

### Home page
One entry per data structure (cards in the dark theme, a plain index in the light one), a short guide, the credits, the theme and language switches and a quit button. Keyboard: `1`–`6` open a structure, `Enter` opens the array.

### Data structures

| Structure | Operations |
|---|---|
| Array | Insert (anywhere, with the shifting animated), delete, search, read |
| Linked list | Insert at head / tail / position, delete, search |
| Stack | Push, pop, peek |
| Queue | Enqueue, dequeue, front |
| Binary search tree | Insert, delete (leaf / one child / two children), search (shows the comparison path) |
| Graph (directed, weighted) | Add / remove vertices and edges, change a weight, drag vertices |

Each structure has a **Random** and a **Clear** tool.

### Algorithms (all animated, with an explanation per step and the complexity)

| Family | Algorithms |
|---|---|
| Sorting (array) | Bubble, selection, insertion, merge, quick |
| Searching | Linear (array and list), binary (array, must be sorted) |
| Linked list | Middle node (slow / fast pointers), reversal |
| Tree | Preorder, inorder, postorder, level order, minimum, maximum, height |
| Graph | BFS, DFS, Dijkstra (shows distances), topological sort (detects cycles) |

### Mouse interaction
- **Right-click** an element, an edge or the background: a menu offers the actions (insert before / after, delete, search, run an algorithm...). Insertions open a small pop-up asking for the value.
- **Drag** an element (`Esc` cancels). What a drop does respects the rule of each structure, see the table below.
- **Left-click** selects an element; `Delete` removes it.
- **Graph:** drag vertices, double-click the background to add a vertex, right-click a vertex → *Create an edge* then click the destination, right-click an edge to change its weight or delete it.

| Structure | Dragging an element |
|---|---|
| Array | Moves it to another index. A thread links the elements and stretches while the others make room. |
| Linked list | Moves the node to another position. Its arrows stretch, then the pointers are relinked. |
| Stack | Pull the top out to pop it. Other elements resist and spring back. |
| Queue | Pull the front out to dequeue it. Other elements resist and spring back. |
| Binary search tree | The links stretch and the subtree follows, then the node springs back: its value fixes its place. |
| Graph | Moves the vertex freely, its edges follow. |

### Animation controls
Playback bar under the drawing area: previous step, play / pause (or replay), next step, skip to the end, speed slider, progress bar. Shortcuts: `Space` play / pause, `←` `→` step.

Colour code (**blue** replaces cyan in the light theme): **cyan** active / inserted, **amber** compared, **green** found / done, **red** removed. Small badges show pointers (`i`, `j`, `pivot`, `slow`...), visit order and distances.

## How to run

### 1. Requirements

| Tool | Version |
|---|---|
| C++17 compiler | GCC 11+ (MinGW-w64 on Windows), Clang or MSVC |
| CMake | 3.24 or newer |
| Ninja (recommended) or Make | any |
| Git | any |
| SFML | 3.x, installed **or** downloaded automatically by CMake |

**Windows:** install [WinLibs](https://winlibs.com/) (GCC + CMake + Ninja in one archive), unzip it, and put its `bin` folder on the `PATH`. For the current PowerShell window only:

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
git clone https://github.com/meryem-ZRIOUIL/2026_2027_Master_Excellence_AI_Groupe5.git
cd 2026_2027_Master_Excellence_AI_Groupe5/Code_Source/DataVizUIT
```

### 3. Build

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

The first configure downloads and builds SFML 3.0.2 (about 5 minutes). Later builds only recompile what changed. Without Ninja, drop `-G Ninja`.

### 4. Run

```bash
# Windows
.\build\DataVizUIT.exe

# Linux / macOS
./build/DataVizUIT
```

The `assets` folder (fonts) is copied next to the executable by the build.

### 5. Run the tests

```bash
ctest --test-dir build --output-on-failure
```

`test_algorithmes` runs every lesson on fixed and random data, compares the results with independent code, and checks that each trace matches its listing. `test_bubble_sort` is the team's bubble sort test.

### Running from VS Code
1. Install the extensions **C/C++** and **CMake Tools**.
2. Open `Code_Source/DataVizUIT`, press `Ctrl+Shift+P` → **CMake: Select a Kit** and choose your GCC kit.
3. Use **Build** (`F7`) then **Run** in the bottom status bar.

### Troubleshooting (Windows)

| Problem | Fix |
|---|---|
| `Compatibility with CMake < 3.5 has been removed` | Add `"-DCMAKE_POLICY_VERSION_MINIMUM=3.5"` to the configure command (keep the quotes in PowerShell). |
| `windres` fails with a path cut at a space | The **build folder** path contains a space. Build elsewhere, e.g. `cmake -S . -B C:/build-dataviz -G Ninja`. |
| `git-submodule: fork: Resource temporarily unavailable` while downloading SFML or FreeType | Download the sources as zip files and point CMake at them: `"-DFETCHCONTENT_SOURCE_DIR_SFML=C:/libs/SFML-3.0.2" "-DFETCHCONTENT_SOURCE_DIR_FREETYPE=C:/libs/freetype-2.13.2"` (FreeType 2.13.2: `github.com/freetype/freetype/archive/refs/tags/VER-2-13-2.zip`). |
| `cannot open output file DataVizUIT.exe: Permission denied` | The app is still running: close its window, then build again. |
| `no font found` at startup | Run the exe from the build folder, or keep `assets/fonts/DejaVuSans.ttf` in the project. |
| `not enough space on the disk` | Free space on the system drive; the compiler and Git use it for temporary files. |

## Project structure

```text
Code_Source/DataVizUIT/
├── assets/fonts/              DejaVu Sans and Orbitron (dark), IBM Plex Sans (light)
├── include/dataviz/ and src/
│   ├── application/           Application, Controleur
│   ├── structures/            Array, LinkedList, Stack, Queue, BinarySearchTree,
│   │                          Graph (Sommet, Arete), nodes
│   ├── algorithms/            Algorithme, GestionnaireAlgorithmes, Operations* (one file per
│   │                          structure: code, listing and explanations), BubbleSort
│   ├── pedagogie/             Traceur, CodeSource, EtatProgramme, Predicteur
│   ├── animation/             Instantane, EtapeAnimation, MoteurAnimation
│   └── visualization/         Visualiseur, Interface, PanneauLecon, PageAccueil, Traduction, Theme, Dessin
│       └── ui/                Bouton, BoutonIcone, ChampTexte, Etiquette, Glissiere,
│                              MenuContextuel, BoiteDialogue
├── tests/
└── CMakeLists.txt
```

How it fits together (follows the design document):

- `Application` opens the window, owns the home page and the `Controleur`.
- `Controleur` receives every action, asks `GestionnaireAlgorithmes` to run the operation on the active structure, and runs the lesson (steps, questions, answers).
- Each `EtapeAnimation` holds a **snapshot** (`Instantane`) of the structure, what to highlight, and the state of the program (`EtatProgramme`: line, variables, call stack, explanation). `MoteurAnimation` plays the steps over time.
- `Visualiseur` only draws a snapshot (it never changes a structure); elements glide, pop in and fade out.
- `Interface` is the window chrome (tabs, panel, playback bar, status bar, context menu, pop-up).

## Developer tool: screenshots

`DataVizUIT --capture <folder>` plays a scripted tour of the app and saves PNG screenshots of each screen.

## Credits

Groupe 5 - Master Excellence AI 2026/2027

1. Meryem ZRIOUIL (Code Apogée : 23002945)
2. Zainab Elkamit (Code Apogée : 22005453)
3. Zouhayre Zarouk (Code Apogée : 22003046)
4. Mohammed Tchichi (Code Apogée : 22002273)

Fonts: [DejaVu Sans](https://dejavu-fonts.github.io/), [Orbitron](https://fonts.google.com/specimen/Orbitron) and [IBM Plex Sans](https://github.com/IBM/plex). Licences are in `assets/fonts`.
