#include <raylib.h>
#include <math.h>
#include <raymath.h>
#include "World.h"

int main(){
    InitWindow(1280, 720, "UI SANBOX");
    SetTargetFPS(60);

    static World world{};
    playerInventory previewInventory{};

    world.LoadOresTextures();
    world.LoadIngotTextures();
    world.LoadMoltenIronTexture();
    world.LoadManufacturingTextures();

    
    for(int i = 1; i < static_cast<int>(Items::COUNT); i++) {
        previewInventory.quantities[i] += i * 20;
    }

    world.width = 100;
    world.height = 100;
    world.tileSize = 32;

    world.machinesTiles[0][0].type = Machines::STORAGE;
    world.machinesTiles[0][0].storage.quantities[static_cast<int>(Items::IRON)] = 25;
    world.machinesTiles[1][1].type = Machines::SMELTER;
    world.machinesTiles[1][1].processor.inputs[0].type = Items::IRON;
    world.machinesTiles[1][1].processor.inputs[0].amount = 10;
    world.machinesTiles[1][1].processor.inputs[1].type = Items::IRON_DISK;
    world.machinesTiles[1][1].processor.inputs[1].amount = 3;
    world.machinesTiles[1][1].processor.output.type = Items::MOLTEN_IRON;
    world.machinesTiles[1][1].processor.output.amount = 12;
    
    while(WindowShouldClose() == false) {
        Vector2 mousePosition = GetMousePosition();
        int mouseTileX = mousePosition.x;
        int mouseTileY = mousePosition.y;
        BeginDrawing();
        ClearBackground(GREEN);
            world.DrawInventoryUI(previewInventory);
            world.DrawMachineInfo(Machines::ROLLING_MILL, previewInventory);
            world.drawStorageUI(0,0);
            world.drawProcessorUI(1, 1);
        EndDrawing();
    };
    CloseWindow();
}