#include <raylib.h>
#include "../Types.h"
#include "../World.h"
#include "Input.h"
#include "../Recipes/Recipes.h"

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
    // Select Rolling Mill
    if(IsKeyPressed(KEY_SIX)) {
        selectedMachine = Machines::ROLLING_MILL;
    }
    // Select Stamping Press
    if(IsKeyPressed(KEY_SEVEN)) {
        selectedMachine = Machines::STAMPING_PRESS;
    }
    // Select Lathe
    if(IsKeyPressed(KEY_EIGHT)) {
        selectedMachine = Machines::LATHE;
    }
    // Select Gear Hobber
    if(IsKeyPressed(KEY_NINE)) {
        selectedMachine = Machines::GEAR_HOBBER;
    }
    // Select Assembler
    if(IsKeyPressed(KEY_ZERO)) {
        selectedMachine = Machines::ASSEMBLER;
    }
    //ToggleFullScreen
    #ifndef __EMSCRIPTEN__
        if(IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }
    #endif
    if(IsKeyPressed(KEY_MINUS)) {
        selectedMachine = Machines::SPLITTER;
    }
}

void HandlePlayerAttacks(World& world, Player& player) {
    if(IsKeyPressed(KEY_SPACE)) {
        world.AttackCorruptionSource(player);
    }
}

void HandleManualMining(Player& player, World& world, int mouseTileX, int mouseTileY) {
    if(!world.isValidtile(mouseTileX, mouseTileY)) {
        return;
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if(world.corruptionTiles[mouseTileY][mouseTileX] == Corruption::SOURCE) {
            return;
        }
        if(world.corruptionTiles[mouseTileY][mouseTileX] == Corruption::CORRUPTED) {
            if(!world.corruptionSources.empty()) {
                return;
            } else {
                world.corruptionTiles[mouseTileY][mouseTileX] = Corruption::NONE;
                return;
            }
        }
        if(world.machinesTiles[mouseTileY][mouseTileX].type != Machines::DRILL) {
            switch(world.tiles[mouseTileY][mouseTileX]) {
                case Terrain::IRON: 
                    player.inventory.quantities[static_cast<int>(Items::IRON)]++;
                    break;
                case Terrain::COAL: 
                    player.inventory.quantities[static_cast<int>(Items::COAL)]++;
                    break;
                case Terrain::COPPER:
                    player.inventory.quantities[static_cast<int>(Items::COPPER)]++;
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
                player.inventory.quantities[static_cast<int>(Items::IRON)] += temp;
                world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                break;
            case Terrain::COAL:
                player.inventory.quantities[static_cast<int>(Items::COAL)] += temp;
                world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                break;
            case Terrain::COPPER:
                player.inventory.quantities[static_cast<int>(Items::COPPER)] += temp;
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
    player.inventory.quantities[static_cast<int>(Items::IRON)] -= costToDeduct;

    MachineData& machine = world.machinesTiles[mouseTileY][mouseTileX];
    machine = {};
    machine.type = selectedMachine;
    machine.direction = selectedDirection;

    world.initializeProcessor(machine);
}

void collectFromStorage(World& world, playerInventory& inventory, int mouseTileX, int mouseTileY) {
    if(!world.isValidtile(mouseTileX, mouseTileY)) {
        return;
    }

    if(IsKeyPressed(KEY_E) && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::STORAGE) {
        StorageData& storage = world.machinesTiles[mouseTileY][mouseTileX].storage;
        for(int i = 1; i < static_cast<int>(Items::COUNT); i++){
            inventory.quantities[i] += storage.quantities[i]; 
            storage.quantities[i] = 0;
        }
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

        if(world.isProcessor(machine.type)) {
            for(int i = 0; i < 2; i++) {
                if(machine.processor.inputs[i].type != Items::NONE && machine.processor.inputs[i].type != Items::COUNT) {
                    int itemIndex = static_cast<int>(machine.processor.inputs[i].type);
                    player.inventory.quantities[itemIndex] += machine.processor.inputs[i].amount;
                    machine.processor.inputs[i].amount = 0;
                }
            }
            if(machine.processor.output.type != Items::NONE && machine.processor.output.type != Items::COUNT) {
                int output_itemIndex = static_cast<int>(machine.processor.output.type);
                player.inventory.quantities[output_itemIndex] += machine.processor.output.amount;
                machine.processor.output.amount = 0;
            }
        }

        switch(machine.type) {
            case Machines::CONVEYOR: {
                if(machine.item.type != Items::NONE && machine.item.type != Items::COUNT) {
                    int conveyor_itemIndex = static_cast<int>(machine.item.type);
                    player.inventory.quantities[conveyor_itemIndex]++;
                }
                break;
            }
            case Machines::DRILL:
                switch(world.tiles[mouseTileY][mouseTileX]) {
                    case Terrain::COAL:
                        player.inventory.quantities[static_cast<int>(Items::COAL)] += machine.storedResources;
                        break;
                    case Terrain::COPPER:
                        player.inventory.quantities[static_cast<int>(Items::COPPER)] += machine.storedResources;
                        break;
                    case Terrain::IRON:
                        player.inventory.quantities[static_cast<int>(Items::IRON)] += machine.storedResources;  
                        break;
                    default: 
                        break; 
                }
                break;
            case Machines::STORAGE: {
                for(int i = 0; i < static_cast<int>(Items::COUNT); i++) {
                    player.inventory.quantities[i] += machine.storage.quantities[i];
                }
                break;
            }
            case Machines::SPLITTER: {
                if(machine.splitter.item != Items::NONE && machine.splitter.item != Items::COUNT) {
                    player.inventory.quantities[static_cast<int>(machine.splitter.item)]++;
                }
                break;
            }
            default:
                break;
        }
        player.inventory.quantities[static_cast<int>(Items::IRON)] += world.getMachineCost(machine.type);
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
    HandlePlayerAttacks(world, player);
}