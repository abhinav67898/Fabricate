# FABRICATE

So, it's a factory based 2D and automation game made using Cpp and raylib. 

You'll have to mine resources and build machines and automate production and make a good factory

I got inspired by Factorio (I am an addit) and Mindustry

**Current Version:** [v1.0.0-alpha.5](https://github.com/abhinav67898/Fabricate/releases/tag/v1.0.0-alpha5)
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
- 6 -> Select Rolling Mill
- 7 -> Seect Stamping Press
- 8 -> Select Lathe
- 9 -> Select Gear Hobber
- 0 -> Select Assembler
- R -> Rotate Placement / Direcetion of the Conveyor
- E -> Collect Resources From the Drill

---

## Tech stack

- C++ -> Programming Language
- Raylib -> GD Framework
- GCC / G++ -> Compiler
- MSYS2 UCRT64 -> Development Enviornment
- Git & Hub -> Version COntorl
- Piskel -> Asset development

---

## File Structure

```
Fabricate/
├── src/          # C++ source code
├── assets/       # Textures, sprites and other resources
├── build/        # Compiled executables
├── sandbox/      # UI testing enviornment
├── Devlogs/      # uhm 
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
