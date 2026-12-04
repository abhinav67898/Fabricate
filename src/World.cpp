#include <raylib.h>
#include "Config/Config.h"
#include "World.h"
#include "Types.h"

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
        }
    }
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
    switch(machine) {
        case Machines::DRILL:
            return(inventory.iron >= getMachineCost(machine) && tiles[y][x] != Terrain::GRASS);
        case Machines::CONVEYOR:
        case Machines::SMELTER:
        case Machines::CASTER:
        case Machines::STORAGE:
            return(inventory.iron >= getMachineCost(machine));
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
        default:
            return "NONE";
    }
}