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
    //Select Smelter
    if(IsKeyPressed(KEY_FOUR)) {
        selectedMachine = Machines::SMELTER;
    }
    // Select Caster
    if(IsKeyPressed(KEY_FIVE)) {
        selectedMachine = Machines::CASTER;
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
    if(!IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        return;
    }

    if(!world.canPlaceMachine(mouseTileX, mouseTileY, selectedMachine, player.inventory)) {
        return;
    }

    int costToDeduct = world.getMachineCost(selectedMachine);
    player.inventory.iron -= costToDeduct;

    MachineData& machine = world.machinesTiles[mouseTileY][mouseTileX];
    machine = {};
    machine.type = selectedMachine;
    machine.direction = selectedDirection;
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
        inventory.ironIngots += storage.ironIngot;
        storage.ironIngot = 0;
    }
}

void HandleMachineRemoval(Player& player, World& world, int mouseTileX, int mouseTileY) {
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        if(!world.isValidtile(mouseTileX, mouseTileY)) {
            return;
        }
        MachineData& machine = world.machinesTiles[mouseTileY][mouseTileX];
        if(machine.type == Machines::NONE) {
            return;
        }
        switch(machine.type) {
            case Machines::CONVEYOR:
                switch(machine.item.type) {
                    case Items::COPPER:
                        player.inventory.copper += 1;
                        break;
                    case Items::COAL:
                        player.inventory.coal += 1;
                        break;
                    case Items::IRON:
                        player.inventory.iron += 1;
                        break;
                    case Items::IRON_INGOT:
                        player.inventory.ironIngots +=1;
                        break;
                    default:
                        break;
                }
                break;
            case Machines::DRILL:
                switch(world.tiles[mouseTileY][mouseTileX]) {
                    case Terrain::COAL:
                    player.inventory.coal += machine.storedResources;
                    break;
                    case Terrain::COPPER:
                    player.inventory.copper += machine.storedResources;
                    break;
                    case Terrain::IRON:
                    player.inventory.iron += machine.storedResources;  
                    break;
                    default: 
                    break; 
                }
                break;
            case Machines::STORAGE:
                player.inventory.iron += machine.storage.iron;
                player.inventory.coal += machine.storage.coal;
                player.inventory.copper += machine.storage.copper;
                player.inventory.ironIngots += machine.storage.ironIngot;
                break;
            case Machines::CASTER:
                player.inventory.ironIngots += machine.processor.output;
                break;
            case Machines::SMELTER:
                player.inventory.iron += machine.processor.input;
                break;
            default:
                return;
        }
        player.inventory.iron += world.getMachineCost(machine.type);
        machine = MachineData{};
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
    HandleMachineRemoval(player, world, mouseTileX, mouseTileY);
}