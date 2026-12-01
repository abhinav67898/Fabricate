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
        }
    }
};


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
            }
        }
    }
}

void World::drawStorageUI(int mouseTileX, int mouseTileY) {
    if(!isValidtile(mouseTileX, mouseTileY)) {
        return;
    }

    MachineData& machine = machinesTiles[mouseTileY][mouseTileX];

    if(machine.type != Machines::STORAGE) {
        return;
    }

    StorageData& storage = machine.storage;
    
    DrawRectangle(10, 160, 220, 160, DARKGRAY);
    DrawText("Basic Storage", 15, 165, 20, WHITE);
    DrawText(TextFormat("Iron: %i", storage.iron), 15, 180, 20, WHITE);
    DrawText(TextFormat("Copper: %i", storage.copper), 15, 195, 20, WHITE);
    DrawText(TextFormat("Coal: %i", storage.coal), 15, 210, 20, WHITE);
    DrawText(TextFormat("Capacity: %i / %i", getStorageCount(storage), storage.capacity), 15, 265, 20, WHITE);
}