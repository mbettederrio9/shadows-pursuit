# The Shadow's Pursuit

A 2D grid-based arcade survival game built in C++ using Windows console graphics (`myconsole.h` and `mygraphics.h`) as a project in our 1st semester. Collect all the coins and cash on the map while outrunning an accelerating shadow pursuer.

## Group Members
- **Noor Zahra**
- **Abdullah Maqsood**
- **Rameen Waqar**

## Features
- **4 Player Skins:** Pick from 4 custom characters (the shadow mirrors your chosen skin in dark red/black).
- **3 Difficulty Maps:**
  - **Easy:** 0 dead-ends, 4 speed boosts, 2 shields, 1 extra life (Target: 64 points)
  - **Medium:** 4 dead-ends, 2 speed boosts, 2 shields, 1 extra life (Target: 52 points)
  - **Hard:** 4 dead-ends, 1 speed boost, 1 shield, 0 extra lives (Target: 67 points)
- **Items & Power-Ups:**
  - **Coins (`1` pt) & Cash (`10` pts):** Collect every coin and cash note on the map to win.
  - **Speed Boost:** Increases player speed for 10 seconds upon pickup.
  - **Shield:** Press `SPACE` to push the shadow back and freeze it for 1 second.
  - **Extra Lives:** Restores 1 lost heart (up to 3 max lives).
- **Adaptive Shadow:** Accelerates over time and navigates around walls and dead-ends to chase you.

## Controls
- **`W` `A` `S` `D`** — Move player
- **`SPACE`** — Use collected shield
- **`0` – `4`** — Navigate menus and select options
- **`ESC`** — Open exit confirmation (`Y` to quit, `N` to resume)

## Screenshots
<img width="3840" height="2040" alt="Main Menu" src="https://github.com/user-attachments/assets/60e84429-03e4-489f-a258-c270fa752bd8" />
<img width="3840" height="2040" alt="Choose Player" src="https://github.com/user-attachments/assets/707af6a1-2f42-4b88-a5cd-21dd1d3e5345" />
<img width="3840" height="2040" alt="Choose Map" src="https://github.com/user-attachments/assets/02b83a7d-0e98-4391-809e-b5487385d9c7" />
<img width="3840" height="2040" alt="Game Interface" src="https://github.com/user-attachments/assets/43a13608-063e-4fa7-afd0-59f4f83e3163" />

## How to Run (Windows)
Make sure `myconsole.h`, `myconsole.cpp`, `mygraphics.h`, and `mygraphics.cpp` are in the same folder, then compile and run:

```bash
g++ "The_Shadow's_Pursuitt_3.cpp" myconsole.cpp mygraphics.cpp -o ShadowsPursuit.exe -lgdi32
./ShadowsPursuit.exe
