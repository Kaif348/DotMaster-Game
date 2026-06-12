# Dot Master — Dots & Boxes Game (C++ | SFML | Minimax AI)

A complete implementation of the classic **Dots & Boxes** game (which i used to play with pen and paper-core childhood memory), built for the CS-112 (Object-Oriented Programming) course at Ghulam Ishaq Khan Institute. This repository contains **two versions** of the game:

1. A **graphical version** built with **SFML**, featuring animations, a GUI scoreboard, and an AI opponent.
2. A **console version** that demonstrates the same core game logic and AI in a simple text-based interface.

Both versions feature an AI opponent, **DotMaster**, powered by the **Minimax algorithm**.

---

## 📁 Repository Structure

```
DotMaster-Game/
├── main.cpp                       # Source code for the GUI (SFML) version
├── DotMasterGame.vcxproj          # Visual Studio project file (GUI version)
├── DotMasterGame.vcxproj.filters  # VS file organization (GUI version)
├── ConsoleVersion/
│   ├── main.cpp                   # Source code for the console (text-based) version
│   ├── DotMasterBasic.vcxproj     # Visual Studio project file (console version)
│   └── DotMasterBasic.vcxproj.filters
├── .gitignore
└── README.md
```

---

## 🎮 About the Game

Dots & Boxes is a classic pencil-and-paper game played on a grid of dots. I used to play it with my friends in my childhood (core memory). So, i thought of making a desktop version of it as a project. Players take turns drawing a line between two adjacent dots. Whenever a player completes the fourth side of a box, they claim that box and get an extra turn. The player with the most completed boxes when the grid is full wins.

---

## 🖥️ 1. GUI Version (SFML)

The main version of the project, located in the repo root (`main.cpp`).

### Features
- **Two Game Modes:**
  - Human vs Human
  - Human vs AI (DotMaster)
- **Interactive Graphical Board:**
  - Dots displayed as circles on a grid
  - Clickable lines between adjacent dots
  - Lines drawn in distinct colors per player (red for Player 1, blue for AI/Player 2)
  - Completed boxes filled with the owning player's color
- **Animations:** smooth line-drawing and box-fill animations, plus a winner announcement pop-up
- **Live Scoreboard:** displays player names, current scores, and whose turn it is
- **Gameplay Rules:** extra-turn on box completion, move validation (no overwriting existing lines), automatic win detection

### AI — DotMaster
- Uses the **Minimax algorithm** with **depth-limited search** (2–3 ply) for a balance of challenge and performance
- Evaluation function: `score = AI_boxes - Human_boxes`
- Strategy:
  - Completes boxes when possible
  - Avoids handing the human free boxes
  - Plans ahead to control chains of boxes

### Requirements to Build
- Visual Studio (2019/2022) with the Desktop C++ workload
- [SFML 2.x](https://www.sfml-dev.org/download.php) configured in your project (Include/Lib directories set, and the required DLLs — `sfml-graphics`, `sfml-window`, `sfml-system`, `sfml-audio`, `openal32` — placed alongside the built `.exe`)
- A `.ttf` font file (e.g. Arial) available at runtime for text rendering

### How to Build & Run
1. Clone the repository
2. Open `DotMasterGame.vcxproj` in Visual Studio
3. Ensure SFML include/lib paths are correctly set in project properties
4. Build the solution (x64, Release or Debug)
5. Make sure the required SFML DLLs and font file are in the same folder as the compiled `.exe`
6. Run `DotMasterGame.exe`

> 💡 **Don't want to build it yourself?** Check the [Releases](../../releases) section of this repo for a ready-to-run `.zip` containing the compiled game — just download, extract, and run the `.exe`.

---

## 💻 2. Console Version

A simplified, text-based implementation located in `ConsoleVersion/main.cpp`. This version demonstrates the **same core game logic and AI** without requiring any graphics library — making it lightweight, portable, and easy to compile on any system with a standard C++ compiler.

### Features
- Selectable grid sizes: **3x3**, **5x5**, or **7x7**
- Two Game Modes: Human vs Human, Human vs AI (DotMaster)
- Text-based board rendering using ASCII characters (`*`, `-`, `|`)
- Move input via simple text commands:
  - `H row col` → draws a Horizontal line
  - `V row col` → draws a Vertical line
  - Example: `H 0 0` draws the top-left horizontal line; `V 0 0` draws the leftmost vertical line
- Live scoreboard printed after every move
- Same Minimax-based AI (DotMaster) as the GUI version, adapted for console play

### Requirements to Build
- Any standard C++ compiler (g++, MSVC, clang) — **no external libraries needed**

### How to Build & Run
**Using Visual Studio:**
1. Open `ConsoleVersion/DotMasterBasic.vcxproj`
2. Build the solution
3. Run the generated `.exe`

**Using g++ (command line):**
```bash
cd ConsoleVersion
g++ main.cpp -o DotMasterBasic
./DotMasterBasic
```

### Sample Gameplay
```
+======================================+
|           DOTS AND BOXES             |
|           CS-112 OOP Project         |
+======================================+

Select Grid Size:
  1. 3x3
  2. 5x5
  3. 7x7
Choice (1-3): 1

Select Game Mode:
  1. Human VS Human
  2. Human VS AI (DotMaster)
Choice (1-2): 2

Enter name for Player 1: Kaif
Player 2 is set to: DotMaster (AI)

*** Game Start! Good luck! ***

HOW TO INPUT A MOVE:
  H = Horizontal line,  V = Vertical line
  Horizontal (H): row 0..2, col 0..2
  Vertical   (V): row 0..1, col 0..3
  Example:  H 0 0  -> top-left horizontal line
            V 0 0  -> leftmost vertical line
```

---

## 🧱 Object-Oriented Design

This project was built to demonstrate core OOP principles:

| Concept | Implementation |
|---|---|
| **Classes & Objects** | `Game`, `Board`, `Player`, `DotMaster`, `GUI` |
| **Encapsulation** | Private data members (grid, scores, turn) with public getter/setter methods |
| **Inheritance** | `Player` as base class; `HumanPlayer` and `AI_DotMaster` as derived classes |
| **Polymorphism** | Virtual functions such as `makeMove()`, overridden in derived classes |
| **Abstraction** | Internal logic of Minimax and board-state evaluation hidden behind clean interfaces |

---

## 📥 Downloading the Ready-to-Play Build

If you just want to **play the game** without setting up Visual Studio or SFML:

1. Go to the [Releases](../../releases) page of this repository
2. Download the latest `DotMasterGame.zip`
3. Extract the folder
4. Run `DotMasterGame.exe` — that's it, no installation required!

---

## 👥 Team

| Name | Role |
|---|---|
| Kaif ul Wara | Group Leader |
| Rumeha Asim | Team Member |
| Noor E Harram | Team Member |

**Course:** CS-112 — C++ Object-Oriented Programming
**Institute:** Ghulam Ishaq Khan Institute, BS Data Science
**Instructor:** Ms. Rabbia Hassan

---

## 📝 License

This project was created for academic purposes as part of a university course assignment.
