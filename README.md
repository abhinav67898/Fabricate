### FABRICATE 

File Structure 

src - C++ Source Code
assets - Textures, Sprites and other resources
build - Compiled Executables
.gitignore - Files git should ignore

### How to Run

Git clone then - 
g++ src/main.cpp -o Fabricate.exe -lraylib -lopengl32 -lgdi32 -lwinmm && Fabricate.exe

to Play just download "Factorio.exe" and run it lol

### Current Controls
- W, A, S, D -> Player Movement
- Left Click -> Mine resources
- Right Mouse Click (Press) -> Build
- Right Mouse Click (Hold) -> Drag Building
- 1 -> Select Mining Drill
- 2 -> Select Conveyor
- R -> Rotate Machine
- E -> Hover and Collect Drill Resources

### Development Controls 
- F -> Spawn Test Item

### Shi used
- Language -> C++ (I hate my descicion making)
- Framework: RayLib
- Development Enviorment: MSYS2 UCRT64
- Version Control: Git & Github

### v1.0 Progress
- 100 x 100 tile based world
- Procedural terrain generation (perlin noise)
- mouse based tile selection
- WASD Movement
- delta time based moment
- basic resource inventory
- manual resource extraction
- mining drill placement
- resource based construction costs
- mining drill storage
- conveyor placenent and drag building
- four direction conveyor rotation
- coveyor and drill animation 
- resource inventory counter
- machine selection indicator
- player and mouse coordinates

### Work In Progress
- Automatic Drill to conveyor Resource Transfer
- Copper and coal item rendering
- Machine Boundary validation
- Bug Fixes

### Upcoming Freatures
- Machine Removal
- Storage Containers
- Smelters and resource Processing
- Crafting System
- Automated Resource Chains
- Electricity and Power Management
- Custom UI nd HUD
- Unique SHit 