#include <raylib.h>
#include "../World.h"
#include "../Types.h"
#include <raymath.h>

//Terrain Drawing
void World::Draw() {
    for(int x = 0; x < 100; x++) {
        for(int y = 0; y < 100; y++) {
            switch (tiles[y][x]) {
                case Terrain::GRASS:
                    DrawRectangle(x*tileSize, y*tileSize, tileSize, tileSize, GREEN);
                    break;

                case Terrain::WATER:
                    DrawRectangle(x*tileSize, y*tileSize, tileSize, tileSize, BLUE);
                    break;

                case Terrain::IRON:
                    DrawRectangle(x*tileSize, y*tileSize, tileSize, tileSize, GRAY);
                    break;

                case Terrain::COPPER:
                    DrawRectangle(x*tileSize, y*tileSize, tileSize, tileSize, ORANGE);
                    break;

                case Terrain::COAL:
                    DrawRectangle(x*tileSize, y*tileSize, tileSize, tileSize, BLACK);
                    break;
            }
        }
    }
}

void World::DrawCorruption() {
    for(int x = 0; x < 100; x++) {
        for(int y = 0; y < 100; y++) {
            switch(corruptionTiles[y][x]) {
                case Corruption::NONE:
                    break;
                case Corruption::SOURCE: {
                    Vector2 position = {
                        (float)(x*tileSize), 
                        (float)(y*tileSize)
                    };
                    int frame = static_cast<int>(GetTime() * 8) % 8;
                    float scale = (float)tileSize/corruptionSourceTexture[frame].width;
                    DrawTextureEx(corruptionSourceTexture[frame], position, 0.0f, scale, WHITE);
                    break;
                }
                case Corruption::CORRUPTED:
                    DrawRectangle(x*tileSize, y * tileSize, tileSize, tileSize, Color{128, 0, 128, 255});
                    break;
                default:
                    break;
            }
        }
    }
}

//Machine Drawing
void World::DrawMachines() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& machine = machinesTiles[y][x];
            if(machine.type == Machines::DRILL) {
                Vector2 positionDrill = {
                    (float)(x*tileSize), 
                    (float)(y*tileSize)
                };
                int frame = machine.storedResources < 10 ? drillFrame : 0;
                float scale = (float)tileSize/drillTexture[frame].width;
                DrawTextureEx(drillTexture[frame], positionDrill, 0.0f, scale, WHITE);
            }

            if(isConveyor(x,y)) {
                Rectangle source = {0, 0, 16, 16};
                Rectangle dest = {
                    x * tileSize + tileSize / 2.0f,
                    y * tileSize + tileSize / 2.0f,
                    (float)tileSize,
                    (float)tileSize
                };
                Vector2 origin = { tileSize / 2.0f, tileSize/ 2.0f};
                float rotation = static_cast<int>(machine.direction) * 90.0f;
                DrawTexturePro(conveyorTexture[conveyorFrame], source, dest, origin, rotation, WHITE);
            }

            if(machine.type == Machines::SPLITTER) {
                Rectangle source = {0, 0, 16, 16};
                Rectangle dest = {
                    x * tileSize + tileSize / 2.0f,
                    y * tileSize + tileSize / 2.0f,
                    (float)tileSize,
                    (float)tileSize
                };
                Vector2 origin = { tileSize / 2.0f, tileSize/ 2.0f};
                float rotation = static_cast<int>(machine.direction) * 90.0f;
                DrawTexturePro(splitterConveyorTexture[splitterConveyorFrame], source, dest, origin, rotation, WHITE);
            }

            if(isStorageContainer(x,y)) {
                Vector2 positionStorage =  {
                    (float)(x*tileSize),
                    (float)(y*tileSize)
                };
                float scale = (float)tileSize/storageContainerTexture.width;
                DrawTextureEx(storageContainerTexture, positionStorage, 0.0f, scale, WHITE);
            }

            if(machine.type == Machines::CASTER) {
                Vector2 positionCaster =  {
                    (float)(x*tileSize),
                    (float)(y*tileSize)
                };
                int frame = (int)Clamp((machine.timer/2.0f) * 15,0.0f, 14.0f);
                float scale = (float)tileSize/casterTexture[frame].width;
                DrawTextureEx(casterTexture[frame], positionCaster, 0.0f, scale, WHITE);
            }

            if(machine.type == Machines::SMELTER) {
                Vector2 positionSmelter =  {
                    (float)(x*tileSize),
                    (float)(y*tileSize)
                };
                int frame = (int)Clamp((machine.timer/3.0f) * 11,0.0f, 10.0f);
                float scale = (float)tileSize/smelterTexture[frame].width;
                DrawTextureEx(smelterTexture[frame], positionSmelter, 0.0f, scale, WHITE);
            }

            if(machine.type == Machines::STAMPING_PRESS) {
                Vector2 positionStampingPress =  {
                    (float)(x*tileSize),
                    (float)(y*tileSize)
                };
                int frame = (int)Clamp((machine.timer/2.0f) * 4, 0.0f, 3.0f);
                float scale = (float)tileSize/stampingPressTexture[frame].width;
                DrawTextureEx(stampingPressTexture[frame], positionStampingPress, 0.0f, scale, WHITE);
            }


            int machineIndex = static_cast<int>(machine.type);
            if(machineIndex > 0 && machineIndex < static_cast<int>(Machines::COUNT)) {
                Vector2 positionStaticMachine =  {
                    (float)(x*tileSize),
                    (float)(y*tileSize)
                };
                Texture2D texture = staticMachineTextures[machineIndex];
                if(texture.id > 0 && texture.width > 0) {
                    float scale = (float)tileSize/texture.width;
                    DrawTextureEx(texture, positionStaticMachine, 0.0f, scale, WHITE);
                }
            }
        }
    }
};

void World::DrawMachinePreview(int x, int y, Machines selectedMachine, Direction selectedDirection, const playerInventory& inventory) {
    if(!isValidtile(x, y)) {
        return;
    }

    bool canPlaceMachinePerm = canPlaceMachine(x, y, selectedMachine, inventory);
    Color tint = Fade(canPlaceMachinePerm ? GREEN : RED, 0.5f);

    switch(selectedMachine) {
        case Machines::DRILL: {
            Vector2 positionDrill = {(float)(x*tileSize), (float)(y*tileSize)};
            float scaleDrill = (float)tileSize/drillTexture[0].width;
            DrawTextureEx(drillTexture[0], positionDrill, 0.0f, scaleDrill, tint);
            break;
        }
        case Machines::CONVEYOR: {
            Rectangle source = {0, 0, 16, 16};
            Rectangle dest = {
                x * tileSize + tileSize / 2.0f,
                y * tileSize + tileSize / 2.0f,
                (float)tileSize, (float)tileSize
            };
            Vector2 origin = {tileSize/2.0f, tileSize/2.0f};
            float rotation = static_cast<int>(selectedDirection) * 90.0f;
            DrawTexturePro(conveyorTexture[conveyorFrame], source, dest, origin, rotation, tint); 
            break;
        }
        case Machines::SPLITTER: {
            Rectangle source = {0, 0, 16, 16};
            Rectangle dest = {
                x * tileSize + tileSize / 2.0f,
                y * tileSize + tileSize / 2.0f,
                (float)tileSize, (float)tileSize
            };
            Vector2 origin = {tileSize/2.0f, tileSize/2.0f};
            float rotation = static_cast<int>(selectedDirection) * 90.0f;
            DrawTexturePro(splitterConveyorTexture[splitterConveyorFrame], source, dest, origin, rotation, tint); 
            break;
        }
        case Machines::STORAGE: {
            Vector2 positionStorage =  {
                    (float)(x*tileSize),
                    (float)(y*tileSize)
            };
            float scaleStorage = (float)tileSize/storageContainerTexture.width;
            DrawTextureEx(storageContainerTexture, positionStorage, 0.0f, scaleStorage, tint);
            break;
        }
        case Machines::CASTER: {
            Vector2 positionCaster = {(float)(x*tileSize), (float)(y*tileSize)};
            float scale = (float)tileSize/casterTexture[0].width;
            DrawTextureEx(casterTexture[0], positionCaster, 0.0f, scale, tint);
            break;
        }
        case Machines::SMELTER: {
            Vector2 positionSmelter = {(float)(x*tileSize), (float)(y*tileSize)};
            float scale = (float)tileSize/smelterTexture[0].width;
            DrawTextureEx(smelterTexture[0], positionSmelter, 0.0f, scale, tint);
            break;
        }
        case Machines::STAMPING_PRESS: {
            Vector2 position = {(float)(x*tileSize), (float)(y*tileSize)};
            float scale = (float)tileSize/stampingPressTexture[0].width;
            DrawTextureEx(stampingPressTexture[0], position, 0.0f, scale, tint);
            break;
        }
        default: {
            int machineIndex = static_cast<int>(selectedMachine);
            if(machineIndex > 0 && machineIndex < static_cast<int>(Machines::COUNT)) {
                Texture2D texture = staticMachineTextures[machineIndex];
                if(texture.id > 0 && texture.width > 0) {
                    Vector2 position = {(float)(x*tileSize), (float)(y*tileSize)};
                    float scale = (float)tileSize/staticMachineTextures[machineIndex].width;
                    DrawTextureEx(staticMachineTextures[machineIndex], position, 0.0f, scale, tint);
                }
            }
            break;
        }
    }
    if(selectedMachine == Machines::CONVEYOR || selectedMachine == Machines::DRILL || isProcessor(selectedMachine) || selectedMachine == Machines::SPLITTER) {
        DrawDirectionIndicator(x, y, selectedDirection);
    }
}

void World::DrawDirectionIndicator(int x, int y, Direction direction) {
    if(!isValidtile(x,y)) {
        return;
    }
    Vector2 center = {
        x * tileSize + tileSize / 2.0f,
        y * tileSize + tileSize / 2.0f
    };
    float length = tileSize * 0.75f;
    Vector2 dir = getDirectionVector(direction);
    Vector2 end = {
        center.x + dir.x * length,
        center.y + dir.y * length
    };
    DrawLineEx(center, end, 2.0f, WHITE);
    Vector2 perpendicular = {-dir.y, dir.x};
    float back = tileSize * 0.1875f;
    float side = tileSize * 0.125f;
    Vector2 pointA = {
        end.x - dir.x * back + perpendicular.x * side,
        end.y - dir.y * back + perpendicular.y * side
    };
    Vector2 pointB = {
        end.x - dir.x * back - perpendicular.x * side,
        end.y - dir.y * back - perpendicular.y * side
    };
    DrawLineEx(end, pointA, 2.0f, WHITE);
    DrawLineEx(end, pointB, 2.0f, WHITE);
}


void World::DrawItems() {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            MachineData& machine = machinesTiles[y][x];
            if(machine.item.type != Items::NONE) {
                Vector2 dir = getDirectionVector(
                    machine.direction
                );

                Vector2 center = {
                    x * tileSize + tileSize / 2.0f,
                    y * tileSize + tileSize / 2.0f
                };

                Vector2 start = Vector2Subtract(
                    center, Vector2Scale(dir, tileSize / 2.0f)
                );

                Vector2 end = Vector2Add(
                    center, Vector2Scale(dir, tileSize / 2.0f)
                );

                Vector2 itemPosition = Vector2Lerp(start, end, machine.item.progress);

                itemPosition.x -= 8.0f;
                itemPosition.y -= 8.0f;

                int itemIndex = static_cast<int>(machine.item.type);
                if(itemIndex > 0 && itemIndex < static_cast<int>(Items::COUNT)) {
                    Texture2D texture = itemTextures[itemIndex];
                    if(texture.id > 0 && texture.width > 0) {
                        float scale = 16.0f / texture.width;
                        DrawTextureEx(texture, itemPosition, 0.0f, scale, WHITE);
                    }
                }
            }
        }
    }
}