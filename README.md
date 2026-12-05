# The Shadow's Pursuit

An interactive 2D grid-based survival arcade game built in C++ using Windows console GDI graphics (`myconsole.h` and `mygraphics.h`). Navigate mazes, collect all coins and cash notes to win, and outmaneuver an accelerating shadow pursuer across three difficulty levels.

---

## 👥 Group Members

| Name | Roll Number |
| :--- | :--- |
| **Noor Zahra** | 26L0552 |
| **Abdullah Maqsood** | 26L0593 |
| **Rameen Waqar** | 26L0834 |

---

## 🎮 Gameplay & Features

- **4 Selectable Character Skins:** Choose from four custom-drawn character designs (light blue circle, light green square, light red circle, and rounded purple square). The shadow dynamically mirrors your chosen skin in dark obsidian and crimson tones.
- **3 Difficulty Maps:**
  | Map | Dead-Ends | Speed Boosts | Shields | Extra Lives | Target Money |
  | :--- | :---: | :---: | :---: | :---: | :---: |
  | **Easy** | 0 | 4 | 2 | 1 | 64 |
  | **Medium** | 4 | 2 | 2 | 1 | 52 |
  | **Hard** | 4 | 1 | 1 | 0 | 67 |
- **Collectibles & Power-Ups:**
  - **Coins (`1` pt) & Cash (`10` pts):** Collect every coin and cash note on the map to clear the stage and win.
  - **Speed Boost (`B`):** Activates immediately on pickup for **10 seconds**, significantly reducing player movement delay (`140 ms` → `55 ms`) and enabling continuous sprint movement while held.
  - **Shield (`+`):** Stored in your inventory. Press `SPACE` at any time to push the shadow up to 6 cells backward and freeze it for 1 second.
  - **Extra Lives (Hearts):** Restores 1 lost life when collected (up to a maximum of 3 lives).
- **Adaptive Shadow AI:**
  - Starts with a **2-second grace period** at the beginning of each round.
  - Accelerates continuously every second down to a map-specific minimum step delay (`200 ms` Easy, `170 ms` Medium, `140 ms` Hard).
  - Uses Manhattan distance scoring combined with step-visit tracking (`shadowVisits`) to navigate around walls and escape dead-ends without getting stuck in loops.
- **Top HUD Bar:** Real-time display of remaining hearts, collected shields, active speed boost indicator, current score, and remaining money required to win.

---

## 🕹️ Controls

### In-Game
| Key | Action |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Move Up / Left / Down / Right |
| `SPACE` | Activate a collected Shield |
| `ESC` | Open Exit Confirmation Window |

### Menus & Navigation
| Screen | Key | Action |
| :--- | :--- | :--- |
| **Main Menu** | `0` | Start Game |
| | `1` | Open Instructions |
| | `2` | Choose Player Skin |
| | `3` | Choose Difficulty Map |
| | `ESC` | Exit Confirmation |
| **Choose Player** | `1` – `4` | Select Skin 1–4 and return to Menu |
| | `0` | Return to Main Menu |
| **Choose Map** | `1` – `3` | Select Easy / Medium / Hard and return to Menu |
| | `0` | Return to Main Menu |
| **Instructions** | `1` | Return to Main Menu |
| **Win / Lose Screen** | `0` | Play Again |
| | `1` | Return to Main Menu |
| **Exit Popup** | `Y` / `N` | Confirm Exit / Resume Previous Screen |

---

## 🛠️ Requirements & How to Run

### Prerequisites
- **OS:** Windows (uses `<windows.h>`, `GetAsyncKeyState`, `GetTickCount`, and Win32 GDI console rendering)
- **Compiler:** MSVC (Visual Studio) or MinGW-w64 (`g++`)
- **Required Header/Source Files:** `myconsole.h`, `myconsole.cpp`, `mygraphics.h`, `mygraphics.cpp` in the same project directory

### Compiling & Running (MinGW / g++)
```bash
g++ "The_Shadow's_Pursuitt_3.cpp" myconsole.cpp mygraphics.cpp -o ShadowsPursuit.exe -lgdi32
./ShadowsPursuit.exe
