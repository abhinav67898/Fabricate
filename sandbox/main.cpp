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
        previewInventory.quantities[i] += i * 25;
    }

    while(WindowShouldClose() == false) {
        BeginDrawing();
            ClearBackground(GREEN);
            world.DrawInventoryUI(previewInventory);
        EndDrawing();
    };
    CloseWindow();
}