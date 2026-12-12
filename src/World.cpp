#include <raylib.h>
#include "Config/Config.h"
#include "World.h"
#include "Types.h"
#include "Recipes/Recipes.h"

//World Generation Function
void World::Generate() {
    int number; 

    Image perlinNoise = GenImagePerlinNoise(
        worldWidth, worldHeight, 0, 0, 2.0f
    );
    for(int i = 0; i < worldHeight; i++) {
        for (int j = 0; j < worldWidth; j++) {
            Color pixel = GetImageColor(perlinNoise, j, i);
            number = pixel.r;
            // 225 / 50% = 112
            // 225 / 20% = 45 
            // 225 / 10% = 23
            if(number <= 147) {
                tiles[i][j] = Terrain::GRASS;
            } else if(number > 147 && number <= 157) {
                tiles[i][j] = Terrain::WATER;
            } else if(number > 157 && number <= 180) {
                tiles[i][j] = Terrain::IRON;
            } else if(number > 180 && number <= 203) {
                tiles[i][j] = Terrain::COPPER;
            } else {    
                tiles[i][j] = Terrain::COAL;
            };
            //Machine Generation
            machinesTiles[i][j].type = Machines::NONE;
            //Corruption Generation
            corruptionTiles[i][j] = Corruption::NONE;
        }
    }
    corruptionTiles[corruptionSourceY][corruptionSourceX] = Corruption::SOURCE;
    UnloadImage(perlinNoise);
}

//Validation Functions
bool World::isValidtile(int x, int y) {
    return (x >= 0 && x < width && y >=0 && y < height);
}
        
bool World::isConveyor(int x, int y) {
    return(isValidtile(x,y) && machinesTiles[y][x].type == Machines::CONVEYOR);
}

bool World::isEmptyConveyor(int x, int y) {
    return(isConveyor(x,y) && machinesTiles[y][x].item.type == Items::NONE);
}

bool World::isStorageContainer(int x, int y) {
    return(isValidtile(x,y) && machinesTiles[y][x].type == Machines::STORAGE);
}

bool World::isEmptyTile(int x, int y) {
    return(isValidtile(x,y) && machinesTiles[y][x].type == Machines::NONE);
}

bool World::isProcessor(Machines type) {
    Recipe recipe = getRecipe(type);
    return (recipe.output.type != Items::NONE);
}

bool World::canPlaceMachine(int x, int y, Machines machine, const playerInventory& inventory) {
    if(!isValidtile(x,y)) {
        return false;
    }
    if(tiles[y][x] == Terrain::WATER) {
        return false;
    }
    if(machinesTiles[y][x].type != Machines::NONE) {
        return false;
    }
    if(corruptionTiles[y][x] != Corruption::NONE) {
        return false;
    }
    switch(machine) {
        case Machines::DRILL:
            return(inventory.quantities[static_cast<int>(Items::IRON)] >= getMachineCost(machine) && tiles[y][x] != Terrain::GRASS);
        case Machines::CONVEYOR:
        case Machines::SMELTER:
        case Machines::CASTER:
        case Machines::STORAGE:
        case Machines::ROLLING_MILL:
        case Machines::STAMPING_PRESS:
        case Machines::LATHE:
        case Machines::GEAR_HOBBER:
        case Machines::ASSEMBLER:
        case Machines::SPLITTER:
            return(inventory.quantities[static_cast<int>(Items::IRON)] >= getMachineCost(machine));
        default:
            return false;
    }
}

Vector2 World::getDirectionVector(Direction direction) {
        switch(direction) {
            case Direction::UP:
                return {0, -1};
            case Direction::DOWN: 
                return {0, 1};
            case Direction::RIGHT:
                return {1, 0};
            case Direction::LEFT:
                return {-1, 0};
            default:
                return {0, 0};
    }
}

const char* World::getMachineName(Machines machine) {
    switch(machine) {
        case Machines::CONVEYOR:
            return "CONVEYOR";
        case Machines::DRILL:
            return "DRILL";
        case Machines::STORAGE:
            return "STORAGE";
        case Machines::SMELTER:
            return "SMELTER";
        case Machines::CASTER:
            return "CASTER";
        case Machines::ROLLING_MILL:
            return "ROLLING MILL";
        case Machines::STAMPING_PRESS:
            return "STAMPING PRESS";
        case Machines::LATHE:
            return "LATHE";
        case Machines::GEAR_HOBBER:
            return "GEAR HOBBER";
        case Machines::ASSEMBLER:
            return "ASSEMBLER";
        case Machines::SPLITTER:
            return "SPLITTER CONVEYOR";
        default:
            return "NONE";
    }
}

const char* World::getItemName(Items item) {
    switch(item) {
        case Items::IRON:
            return "IRON";
        case Items::COPPER:
            return "COPPER";
        case Items::COAL:
            return "COAL";
        case Items::MOLTEN_IRON:
            return "MOLTEN IRON";
        case Items::IRON_PLATE:
            return "IRON PLATE";
        case Items::IRON_DISK:
            return "IRON DISK";
        case Items::IRON_SHAFT:
            return "IRON SHAFT";
        case Items::GEAR_WHEEL:
            return "GEAR WHEEL";
        case Items::MECHANICAL_UNIT:
            return "MECHANICAL UNIT";
        default:
            return "NONE";
    }
}