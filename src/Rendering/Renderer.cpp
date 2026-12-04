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
            float scaleCaster = (float)tileSize/casterTexture[0].width;
            DrawTextureEx(casterTexture[0], positionCaster, 0.0f, scaleCaster, tint);
            break;
        }
        case Machines::SMELTER: {
            Vector2 positionSmelter = {(float)(x*tileSize), (float)(y*tileSize)};
            float scaleSmelter = (float)tileSize/smelterTexture[0].width;
            DrawTextureEx(smelterTexture[0], positionSmelter, 0.0f, scaleSmelter, tint);
            break;
        }
        default: {
            break;
        }
    }
    if(selectedMachine == Machines::CONVEYOR || selectedMachine == Machines::DRILL || selectedMachine == Machines::CASTER || selectedMachine == Machines::SMELTER) {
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


void World::drawItems() {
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

                Vector2 positionOres = Vector2Lerp(start, end, machine.item.progress);

                positionOres.x -= 8.0f;
                positionOres.y -= 8.0f;

                if(machine.item.type == Items::IRON) {
                    DrawTextureEx(oresTextures[0], positionOres, 0.0f, 1.0f, WHITE);
                }
                if(machine.item.type == Items::COPPER) {
                    DrawTextureEx(oresTextures[1], positionOres, 0.0f, 1.0f, WHITE);
                }
                if(machine.item.type == Items::COAL) {
                    DrawTextureEx(oresTextures[2], positionOres, 0.0f, 1.0f, WHITE);
                }
                if(machine.item.type == Items::IRON_INGOT) {
                    DrawTextureEx(ingotTextures[0], positionOres, 0.0f, 2.0f, WHITE);
                }
                if(machine.item.type == Items::MOLTEN_IRON) {
                    DrawTextureEx(moltenIronBlobTexture, positionOres, 0.0f, 2.0f, WHITE);
                }
            }
        }
    }
}