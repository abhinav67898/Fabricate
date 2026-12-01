#include <raylib.h>
#include "../Types.h"
#include "../World.h"
#include "Input.h"

void HandleRotation(World& world, int mouseTileX, int mouseTileY, Direction& selectedDirection) {
    if(IsKeyPressed(KEY_R)) {
        if(world.isConveyor(mouseTileX, mouseTileY)) {
            MachineData& machine = world.machinesTiles[mouseTileY][mouseTileX];
            machine.direction = static_cast<Direction>((static_cast<int>(machine.direction) + 1) % 4);
        } else {
            selectedDirection = static_cast<Direction>((static_cast<int>(selectedDirection) + 1) % 4);
        }
    };
}

void HandleMachineSelection(Machines& selectedMachine) {
    //Select Drill
    if(IsKeyPressed(KEY_ONE)) {
        selectedMachine = Machines::DRILL;
    };
    //Select Conveyor
    if(IsKeyPressed(KEY_TWO)) {
        selectedMachine = Machines::CONVEYOR;
    }
    //Select Storage Contianer
    if(IsKeyPressed(KEY_THREE)) {
        selectedMachine = Machines::STORAGE;
    }
}

void HandleManualMining(Player& player, World& world, int mouseTileX, int mouseTileY) {
    if(!world.isValidtile(mouseTileX, mouseTileY) || !world.isEmptyTile(mouseTileX, mouseTileY)) {
        return;
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if(world.machinesTiles[mouseTileY][mouseTileX].type != Machines::DRILL) {
            switch(world.tiles[mouseTileY][mouseTileX]) {
                case Terrain::IRON: 
                    player.inventory.iron++;
                    break;
                case Terrain::COAL: 
                    player.inventory.coal++;
                    break;
                case Terrain::COPPER:
                    player.inventory.copper++;
                    break;
                default:
                    break;
            };
        };
    };
}

void HandleManualMachineResourceExtraction(Player& player, World& world, int mouseTileX, int mouseTileY) {
    if(!world.isValidtile(mouseTileX, mouseTileY)) {
        return;
    }
    if(IsKeyPressed(KEY_E) && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::DRILL) {
        int temp = world.machinesTiles[mouseTileY][mouseTileX].storedResources;
        switch(world.tiles[mouseTileY][mouseTileX]) {
            case Terrain::IRON:
                player.inventory.iron += temp;
                world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                break;
            case Terrain::COAL:
                player.inventory.coal += temp;
                world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                break;
            case Terrain::COPPER:
                player.inventory.copper += temp;
                world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                break;                            
            default:
                break;
        }
    }
}

void HandleMachinePlacement(Player& player, World& world, int mouseTileX, int mouseTileY, Machines& selectedMachine, Direction& selectedDirection) {
    if(!world.isValidtile(mouseTileX, mouseTileY)) {
        return;
    }
    if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        if(world.tiles[mouseTileY][mouseTileX] != Terrain::WATER) {
            if(world.machinesTiles[mouseTileY][mouseTileX].type == Machines::NONE) {
                //Drill Placement
                if(player.inventory.iron >= 5 && selectedMachine == Machines::DRILL && world.tiles[mouseTileY][mouseTileX] != Terrain::GRASS) {
                    player.inventory.iron -= 5;
                    world.machinesTiles[mouseTileY][mouseTileX].type = Machines::DRILL;
                    world.machinesTiles[mouseTileY][mouseTileX].direction = selectedDirection;
                }
                //Conveyor Placement
                if(player.inventory.iron >= 1 && selectedMachine == Machines::CONVEYOR) {
                    player.inventory.iron -= 1;
                    world.machinesTiles[mouseTileY][mouseTileX].type = Machines::CONVEYOR;
                    world.machinesTiles[mouseTileY][mouseTileX].direction = selectedDirection;
                }
                //Storage Placement
                if(player.inventory.iron >= 10 && selectedMachine == Machines::STORAGE) {
                    player.inventory.iron -= 10;
                    world.machinesTiles[mouseTileY][mouseTileX].type = Machines::STORAGE;
                }
            }
        }
    }
}

void collectFromStorage(World& world, playerInventory& inventory, int mouseTileX, int mouseTileY) {
    if(!world.isValidtile(mouseTileX, mouseTileY)) {
        return;
    }

    if(IsKeyPressed(KEY_E) && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::STORAGE) {
        StorageData& storage = world.machinesTiles[mouseTileY][mouseTileX].storage;
        inventory.iron += storage.iron;
        storage.iron = 0;
        inventory.copper += storage.copper;
        storage.copper = 0;
        inventory.coal += storage.coal;
        storage.coal = 0;
    }
}

void HandleInput(
    Player& player, 
    World& world,
    Machines& selectedMachine,
    Direction& selectedDirection,
    playerInventory& inventory,
    int mouseTileX,
    int mouseTileY
) {
    HandleMachineSelection(selectedMachine);
    HandleRotation(world, mouseTileX, mouseTileY, selectedDirection);
    HandleManualMining(player, world, mouseTileX, mouseTileY);
    HandleManualMachineResourceExtraction(player, world, mouseTileX, mouseTileY);
    HandleMachinePlacement(player, world, mouseTileX, mouseTileY, selectedMachine, selectedDirection);
    collectFromStorage(world, inventory, mouseTileX, mouseTileY);
}