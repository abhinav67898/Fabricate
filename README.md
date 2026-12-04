# FABRICATE

So, it's a factory based 2D and automation game made using Cpp and raylib. 

You'll have to mine resources and build machines and automate production and make a good factory

I got inspired by Factorio (I am an addit) and Mindustry

**Current Version:** [v1.0-alpha.4](https://github.com/abhinav67898/Fabricate/releases/tag/v1.0.0-alpha2)
**Development Status:** Active 

---
## Installation and How to run

### Requirements

- C++ Compiler (GCC / G++)
- Raylib
- MSYS2 UCRT64
- Git

### Clone the Repo

```bash
git clone https://github.com/abhinav67898/Fabricate.git
cd Fabricate
```

### Compile and Run
Use any terminal (won't run without the requirement though)

```bash
g++ src/main.cpp -o Factorio.exe -lraylib -lopengl32 - lgdi32 -lwinmm
./Fabricate.exe
```
---

## Current Controls

- WASD -> Player Movement
- Left Mouse Click -> Mine Resources
- Right Mouse Click -> Place Selected Machine
- Hold Right Click -> Drag build Conveyors
- 1 -> Select Mining Drill
- 2 -> Select Conveyor
- 3 -> Select Storage
- 4 -> Select Smelter 
- 5 -> Select Caster
- R -> Rotate Placement / Direcetion of the Conveyor
- E -> Collect Resources From the Drill

## Development Progress - v1.0 Alpha

### World Generation
- [x] 100 x 100 tile based world
- [x] terrain generation using Perlin Noise
- [x] Multiple Terrain and resource Types
- [x] Mouse based Tile Selction

### Player 
- [x] WASD Movement
- [x] Delta time based movement
- [x] diagonal movement
- [x] Camera movement
- [x] Basic Inventory
- [x] Manual resource Extraction

### Mining and Automation
- [x] Mining Drill Placement
- [x] contruction costs
- [x] Internal Drill Storage
- [x] Manual Drill resource collection
- [x] AUtomatic Drill to conveyor resource output 
- [x] Direction Resource output

### Conveyor System
- [x] Conveyor Placement
- [x] Drag Building
- [x] Conveyor Rotaion
- [x] LERP
- [x] Basic Conveyor Handling 

### Graphics and Interface
- [x] Player Sprite
- [x] Animated Minind Drills (Love that shi)
- [x] Animated Convyors 
- [x] Resource Sprites

---

## Upcoming Freatures (v2.0-alpha1 ig?)

- [] Machine Removal
- [] Storage COntainers
- [] Smelters and resource Processing
- [] CRAFTING SYSTEMM
- [] Automated Production 
- [] Bijli aur pani (Electricity and Power management) 
- [] World saving and loading and more
- [] Custom UI and HUD
- [] Terrain Textures
- [] Sound Design 
- [] Main menu and Settings 
- [] Unique shit lol

---

## Tech stack

- C++ -> Programming Language
- Raylib -> GD Framework
- GCC / G++ -> Compiler
- MSYS2 UCRT64 -> Development Enviornment
- Git & Hub -> Version COntorl

---

## File Structure

```
Fabricate/
├── src/          # C++ source code
├── assets/       # Textures, sprites and other resources
├── build/        # Compiled executables
├── .gitignore    # Files Git should ignore
└── README.md     # You're reading this
```

---

## Version History 

v1.0.0-alpha1 - Initial Prototype
v1.0.0-alpha2 - Refactoring and Optimization
v1.0.0-alpha3 - Storage and Interaction
v1.0.0-alpha4 - Resource Processing and Smelting - 2026-12-04

**Still Under Development. Probablly Broken somwhere ofc**
