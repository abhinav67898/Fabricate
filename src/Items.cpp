#include <raylib.h>
#include "Types.h"
#include "World.h"
#include "raymath.h"

void World::UpdateItems(float dt) {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& machine = machinesTiles[y][x];
            if(isConveyor(x,y) && machine.item.type != Items::NONE) {
                machine.item.progress += dt * 0.5f;
                machine.item.progress = Clamp(
                    machine.item.progress, 0.0f, 1.0f
                );
            }
        }
    }
}

void World::TransferItems() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];
            if(isConveyor(x,y)) {
                if(source.item.progress >= 1.0f && !isEmptyConveyor(x,y)) {
                    Vector2 dir = getDirectionVector(source.direction);
                    int nextX = x + (int)dir.x;
                    int nextY = y + (int)dir.y;

                    if(!isValidtile(nextX, nextY)){
                        continue;
                    }
                    
                    MachineData& destination = machinesTiles[nextY][nextX];

                    if(destination.type == Machines::CONVEYOR) {
                        if(destination.item.type == Items::NONE) {
                            destination.item = source.item;
                            destination.item.progress = 0.0f;
                            source.item = ItemData{};
                        }
                    }
                }
            }
        }
    }
}

void World::transferConveyorToStorage() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];
            if(isConveyor(x,y)) {
                if(source.item.progress >= 1.0f && !isEmptyConveyor(x,y)) {
                    Vector2 dir = getDirectionVector(source.direction);
                    int nextX = x + (int)dir.x;
                    int nextY = y + (int)dir.y;

                    if(!isValidtile(nextX, nextY)){
                        continue;
                    }
                    
                    MachineData& destination = machinesTiles[nextY][nextX];
                    if(destination.type == Machines::STORAGE) {
                        if(insertIntoStorage(destination.storage, source.item.type)) {
                            source.item.type = Items::NONE;
                            source.item = ItemData{};
                        } 
                    }
                }
            }
        }
    }
}


void World::transferConveyorToProcessor() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];
            if(isConveyor(x,y) && !isEmptyConveyor(x,y) && source.item.progress >= 1.0f) {
                Vector2 dir = getDirectionVector(source.direction);
                int nextX = x + (int)dir.x;
                int nextY = y + (int)dir.y;

                if(!isValidtile(nextX, nextY)) {
                    continue;
                }

                MachineData& dest = machinesTiles[nextY][nextX];
                if(insertIntoProcessor(dest, source.item.type)) {
                    source.item.type = Items::NONE;
                    source.item.progress = 0.0f;
                } 
            }
        }
    }
}

void World::transferConveyorToSplitter() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];
            if(isConveyor(x,y) && !isEmptyConveyor(x,y) && source.item.progress >= 1.0f) {
                Vector2 dir = getDirectionVector(source.direction);
                int nextX = x + (int)dir.x;
                int nextY = y + (int)dir.y;

                if(!isValidtile(nextX, nextY)) {
                    continue;
                }

                MachineData& dest = machinesTiles[nextY][nextX];
                if(source.direction == dest.direction && dest.type == Machines::SPLITTER) {
                    if(dest.splitter.item == Items::NONE) {
                        dest.splitter.item = source.item.type;
                        source.item.type = Items::NONE;
                        source.item.progress = 0.0f;
                    }
                }

            }
        }
    }
}

void World::transferSplitterToConveyor() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& source = machinesTiles[y][x];

            if(source.type != Machines::SPLITTER || source.splitter.item == Items::NONE) {
                continue;
            }

            int dir = static_cast<int>(source.direction);
        
            Direction left = static_cast<Direction>((dir + 3) %4);
            Direction right = static_cast<Direction>((dir + 1) %4);

            Direction outputs[2] = {left, right};

            
            
            for(int i = 0; i < 2; i++) {
                int outputIndex = (source.splitter.nextOutput + i) % 2;
                Vector2 outputDirection = getDirectionVector(outputs[outputIndex]);
                int nextX = x + (int)outputDirection.x;
                int nextY = y + (int)outputDirection.y;

                if(!isValidtile(nextX, nextY)) {
                    continue;
                }
                
                MachineData& dest = machinesTiles[nextY][nextX];    

                if(isConveyor(nextX, nextY) && isEmptyConveyor(nextX, nextY)) {
                    dest.item.type = source.splitter.item;
                    dest.item.progress = 0.0f;
                    source.splitter.item = Items::NONE;
                    source.splitter.nextOutput = 1 - outputIndex;
                    break;
                }
            }
        }
    }
}