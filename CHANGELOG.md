# Changelog 

All Changes are docmented here

## v1.0.0-alpha6 - Advanced Logistics 01 & Corruption
So, this'll be the first playable release of Fabricate.

### Added:
- Splitter Conveyors
- Corruption Generation
- Player comact and health system
- Manual Coruption removal
- Player Respawning
- Camera Boundaries
- Procedural terrain Geneartion

### Changes:
- Congestion handling
- World map Improval

### Known Limitations
- Fair Conveyor management
- Basic Combact 
- No Save/load system
- Futher Balancing and UI 

---

## v1.0.0-alpha5 - Advanced Manufacturing
Released: 2026-12-11

### Added:
- Machines: Rolling Mill, Stamping Press, Lathe, Gear Hobber, Assembler.
- Items: Iron Plates, Iron Disks, Iron Shafts, Gear Wheels, Mechanical Units 
- Manufacturing Recipies
- Boderless FUllscreen

### Changes:
- Recipe based system
- Expanded Storage
- REDESIGNED PLAYER UI EVERTHING

### Fixes:
- Incorrect processor transfer
- Outofbound stuff
- Duplication compilations

### Known Issues:
- Mining Drill lack a panel - Scheduled for v1.0.0-alpha10

---

## v1.0.0-alpha4 - Resource Processing and Smelting

### Added:
- Smelter for converting iron ore into molten iron
- Caster for converting molten iron into iron ingots
- it'll go smthn like this: Drill -> smelter -> caster -> "IRON INGOTSSSS"
- Input and output buffers for processing machines
- Molten iron and iron ingots.
- Animated spirtes 
- Processor Ui and all 
- Keyboard Shortcuts:
    - 4: Smelter
    - 5: Caster

### Changes:
- Processordata structure for current and future processing machines
- Synchronised Processor animations w/ progress

### Fixes:
- None

### Known Issues
- User Interface 

---

## v1.0.0-alpha3 - Storage and Interaction

### Added:
- Functional Storage Containers
- Storage Management (100 resources per container)
- Automatic Conveyor to storage transportation
- Storage Resource collection using "E" key
- Storage UI
- Machine Removal using "Left mouse click"
- Drag to destroy 
- Placement and direction indicators
- Machine Info HUD

### Changes:

#### Codebase
- Removed unused variables and repeated conditions
- Refactored Machine Placement and removal functions
- Machine Placement and Machine Construction
- Helper functions

#### Gameplay
- "LMB" to Mine and remove stuff
- Storage containers can hold different stuff simultaneously
- Improved UI

#### Interface
- Screen Relative Positioning
- Improved Storage UI
- Improved Machine Selection Information
- Directional Arrows

### Fixes
- Incorrect Machine Refunds
- resourse loss
- HUD Positioning
- Mouse input conflicts
- Direction Indications

### Limitations
- No resource Processing or smelting system
- No crafting system
- no electricity or power management
- World rendering isn't optimised
- No world saving or laoding
- Game Progression not implemented
- Basic UI and Terrain graphics

### Development Notes

Pluh, alpha3 was mostly about making factorio playable lol and on the side improved UI and all, Still in dev mode but we'll improve :D

Alpha4 would be focus on resource processing, smelting and production chains :P

---

## v1.0.0-alpha2 - Refactoring and Optimization

### Added:
- Experimental Storage Containers
- Storage Container Sprites
- Storage Container Placement using KEY_3 (not numpad)
- World Boundaries

### Changes:

#### Codebase Refactoring
- Moved from a single "main.cpp" to multiple header and source files
- Removed Uncessasary functions and variables

#### Gameplay
- Improved Machine Placement
- Prevented Mining through occupied tiles
- Improved World Boundary Handling

### Fixes
- Player Movement
- Conveyor getting stuck after one rotation
- Unsafe array world boundaries
- Drills Placement on Grass
- Perlin noise handling over values of 225

### Limitations
- Storage containers can't receive items yet
- Storage Containers UI Not implemented
- World rendering not optimised
- Game progression not added
- No resource crafting or processing system

### Development Notes

Pluh, Alpha 2 was just for the codebase improvement, cuz wasen't easy to find a function or smthn in 1000 line code lol, alpha3 would be for playable thingies lol

### Next Release - v1.0.0-alpha3
- [] Functional Storage Containers
- [] Storage UI
- [] Conveyor to storage resource transportation
- [] Machine removal system
- [] Improved machine interaction

**Somehow managed to break everything while doing alla this lol, still fixed XD**

---

## v1.0.0-alpha1 - Initial Prototype

The first protoype of fabricate, for now it has animations construction and all the basic stuff a factory game should have

### Added: 

#### World Generation
- 100 x 100 tile-based world.
- Procedural terrain generation using Perlin Noise.
- Five terrain types: Grass, Water, Iron, Copper and Coal.
- Mouse-based tile selection.

#### Player
- WASD movement.
- Delta-time-based movement.
- Normalized diagonal movement.
- Player-following camera.
- Basic resource inventory.
- Manual resource extraction.

#### Mining and Automation
- Mining drill placement.
- Resource-based machine construction costs.
- Internal drill storage.
- Manual resource collection from drills.
- Automatic drill-to-conveyor resource output.
- Directional resource output.

#### Conveyor System
- Conveyor placement.
- Drag-to-build functionality.
- Four-directional conveyor rotation.
- Conveyor-to-conveyor item transportation.
- Smooth item movement using Linear Interpolation (LERP).
- Basic conveyor congestion handling.

#### Graphics and Interface
- Custom player sprite.
- Animated mining drills.
- Animated conveyors.
- Individual resource sprites.
- Basic inventory and debugging HUD.

### Technical
- Initial C++ and Raylib implementation.
- Git and GitHub integration.
- Basic project and asset directory structure.

### Known Limitations
- No machine removal system.
- No storage containers.
- No resource processing or crafting.
- No electricity or power management.
- No world saving and loading.
- Basic interface and terrain graphics.
- Performance optimization pending.
- Most game systems contained within a single source file.

### Development Notes

The initial foundation of Fabricate is complete. The game is currently an automation sandbox with basic mining and resource transportation mechanics.

Future releases will focus on expanding gameplay, improving code organization and introducing more complex factory systems.

**Still under development. Probably broken somewhere ofc.**