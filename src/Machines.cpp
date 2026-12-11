#include <raylib.h>
#include "Types.h"
#include "World.h"
#include "Recipes/Recipes.h"
 
void World::UpdateMachines(float dt) {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& machine = machinesTiles[y][x];
            if(machine.type == Machines::DRILL) {
                if(machine.storedResources < 10) {
                    machine.timer +=dt;
                    if(machine.timer >= 2.0f) {
                        machine.storedResources += 1;
                        machine.timer -= 2;                    
                    }
                }
            }
        }
    }
};

void World::UpdateConveyorAnimation(float dt) {
    conveyorTimer += dt;
    while(conveyorTimer >= 1.0f / conveyorFPS) {
        conveyorFrame = (conveyorFrame + 1) % 15;
        conveyorTimer -= 1.0f / conveyorFPS;
    }
}

void World::UpdateSplitterConveyorAnimation(float dt) {
    splitterConveyorTimer += dt;
    while(splitterConveyorTimer >= 1.0f / splitterConveyorFPS) {
        splitterConveyorFrame = (splitterConveyorFrame + 1) % 16;
        splitterConveyorTimer -= 1.0f / splitterConveyorFPS;
    }
}

void World::UpdateDrillAnimation(float dt) {
    drillFrameTimer += dt;
    while(drillFrameTimer >= 1.0f / drillFrameFPS) {
        drillFrame = (drillFrame + 1) % 12;
        drillFrameTimer -= 1.0f / drillFrameFPS;
    }
}

void World::OutputDrillResources() {
    for(int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];
            if(source.type == Machines::DRILL && source.storedResources > 0) {
                Vector2 dir = getDirectionVector(source.direction);
                int nextX = x + (int)dir.x;
                int nextY = y + (int)dir.y;

                if(!isEmptyConveyor(nextX, nextY)) {
                    continue;
                }

                MachineData& destination = machinesTiles[nextY][nextX];
                
                if(destination.item.type == Items::NONE) {
                    switch(tiles[y][x]) {
                        case Terrain::IRON: 
                            destination.item.type = Items::IRON;
                            break;
                        case Terrain::COAL: 
                            destination.item.type = Items::COAL;
                            break;
                        case Terrain::COPPER: 
                            destination.item.type = Items::COPPER;
                            break;
                        default:
                            continue;
                    };
                    source.storedResources--;
                    destination.item.progress = 0.0f;
                }
            }
        }
    }
}

void World::OutputProcessorResources() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];
            if((isProcessor(source.type)) && source.processor.output.amount > 0 ) {
                Vector2 dir = getDirectionVector(source.direction);
                int nextX = x + (int)dir.x;
                int nextY = y + (int)dir.y;
                
                if(!isEmptyConveyor(nextX, nextY)) {
                    continue;
                }

                MachineData& dest = machinesTiles[nextY][nextX];
                Items outputItem = source.processor.output.type;
                dest.item.type = outputItem;
                dest.item.progress = 0.0f;
                source.processor.output.amount--;
            }
        }
    }
}

void World::UpdateProcessors(float dt) {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& machine = machinesTiles[y][x];
            
            if(!isProcessor(machine.type)) {
                continue;
            }

            Recipe recipe = getRecipe(machine.type);

            bool hasIngredients = true;


            for(int i = 0; i < 2; i++) {
                if(!(machine.processor.inputs[i].amount >= recipe.inputs[i].amount && machine.processor.output.amount + recipe.output.amount <= machine.processor.output.capacity)) {
                    hasIngredients = false;
                    break;
                }
            }

            if(!hasIngredients) {
                continue;
            }
            
            machine.timer +=dt;
            
            if(machine.timer >= recipe.processingTime) {
                for(int j = 0; j < 2; j++) {
                        machine.processor.inputs[j].amount-= recipe.inputs[j].amount;
                }
                machine.processor.output.amount+=recipe.output.amount;
                machine.timer = 0.0f;
            }
        }
    }
}

int World::getStorageCount(const StorageData& storage) {
    int total = 0;
    for(int i = 0; i < static_cast<int>(Items::COUNT); i++) {
        total += storage.quantities[i];
    }
    return(total);
}

bool World::isStorageFull(const StorageData& storage) {
    return(getStorageCount(storage) >= storage.capacity);
}

bool World::insertIntoStorage(StorageData& storage, Items item) {
    if(isStorageFull(storage) || item == Items::NONE || item == Items::COUNT) {
        return false;
    }
    int itemIndex = static_cast<int>(item);
    storage.quantities[itemIndex]++;
    return true;
}

bool World::insertIntoProcessor(MachineData& machine, Items Item) {
    if(!isProcessor(machine.type) || Item == Items::NONE) {
        return false;
    }
    
    // bool validInput = (machine.type == Machines::SMELTER && Item == Items::IRON) || (machine.type == Machines::CASTER && Item == Items::MOLTEN_IRON);

    for(int i = 0; i < 2; i++) {
        if(Item == machine.processor.inputs[i].type ) {
            if(machine.processor.inputs[i].amount >= machine.processor.inputs[i].capacity) {
                return false;
            }
            machine.processor.inputs[i].amount++;
            return true;
        }
    }
    return false;
}

int World::getMachineCost(Machines machine) {
    switch(machine) {
        case Machines::DRILL: 
            return 5;
        case Machines::CONVEYOR:
            return 1;
        case Machines::STORAGE:
            return 10;
        case Machines::SMELTER:
            return 20;
        case Machines::CASTER:
            return 15;
        case Machines::ROLLING_MILL:
            return 25;
        case Machines::STAMPING_PRESS:
            return 20;
        case Machines::LATHE:
            return 25;
        case Machines::GEAR_HOBBER:
            return 30;
        case Machines::ASSEMBLER:
            return 40;
        case Machines::SPLITTER:
            return 5;
        default:
            return 0;
    }
}

void World::initializeProcessor(MachineData& machine) {
    if(!isProcessor(machine.type)) {
        return;
    }
    Recipe recipe = getRecipe(machine.type);
    for(int i = 0; i < 2; i++) {
        machine.processor.inputs[i].type = recipe.inputs[i].type;
    }
    machine.processor.output.type = recipe.output.type;
}