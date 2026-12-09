#include <raylib.h>
#include "Types.h"
#include "World.h"
 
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
            if((source.type == Machines::SMELTER || source.type == Machines::CASTER) && source.processor.output > 0 ) {
                Vector2 dir = getDirectionVector(source.direction);
                int nextX = x + (int)dir.x;
                int nextY = y + (int)dir.y;
                
                if(!isEmptyConveyor(nextX, nextY)) {
                    continue;
                }

                MachineData& dest = machinesTiles[nextY][nextX];
                Items outputItem = source.type == Machines::SMELTER ? Items:: MOLTEN_IRON : Items::IRON_INGOT;
                dest.item.type = outputItem;
                dest.item.progress = 0.0f;
                source.processor.output--;
            }
        }
    }
}

void World::UpdateProcessors(float dt) {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& machine = machinesTiles[y][x];
            if(machine.type != Machines::SMELTER && machine.type != Machines::CASTER) {
                continue;
            }
            float processingTime = machine.type == Machines::SMELTER ? 3.0f : 2.0f;
            if(machine.processor.input > 0 && machine.processor.output < machine.processor.capacityOutput) {
                machine.timer += dt;
                if(machine.timer >= processingTime) {
                    machine.processor.input--;
                    machine.processor.output++;
                    machine.timer = 0.0f;
                }
            }
        }
    }
}

int World::getStorageCount(const StorageData& storage) {
    return(storage.coal + storage.iron + storage.copper + storage.ironIngot);
}

bool World::isStorageFull(const StorageData& storage) {
    return(getStorageCount(storage) >= storage.capacity);
}

bool World::insertIntoStorage(StorageData& storage, Items item) {
    if(isStorageFull(storage) || item == Items::NONE) {
        return false;
    }
    switch(item) {
        case Items::COAL:
            storage.coal++;
            break;
        case Items::COPPER:
            storage.copper++;
            break;
        case Items::IRON:
            storage.iron++;
            break;
        case Items::IRON_INGOT:
            storage.ironIngot++;
            break;
        default:
            return false;
    }
    return true;
}

bool World::insertIntoProcessor(MachineData& machine, Items Item) {
    if(machine.processor.input >= machine.processor.capacityInput) {
        return false;
    }

    bool validInput = (machine.type == Machines::SMELTER && Item == Items::IRON) || (machine.type == Machines::CASTER && Item == Items::MOLTEN_IRON);
    
    if(!validInput) {
        return false;
    }

    machine.processor.input++;
    return true;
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
        default:
            return 0;
    }
}