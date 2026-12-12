#include <raylib.h>
#include <math.h>
#include <raymath.h>

#include "Player/Player.h"
#include "Config/Config.h"
#include "World.h"
#include "IndO/Input.h"

int main() {
    Player player;
    static World world{worldWidth, worldHeight, tileSize};

    //Initialise Window   
    InitWindow(windowWidth, windowHeight, "Fabricate");
    int monitor = GetCurrentMonitor();
    ToggleBorderlessWindowed();
    SetTargetFPS(frameRate);

    Camera2D camera = {
        {(float)GetScreenWidth()/2.0f, (float)GetScreenHeight()/2.0f},
        {player.x, player.y},
        0.0f,
        1.0f
    };

    Machines selectedMachine = Machines::DRILL;
    Direction selectedDirection = Direction::RIGHT;

    player.LoadPlayerTexture();
    world.LoadConveyorTextures();
    world.LoadDrillTextures();
    world.LoadOresTextures();
    world.LoadStorageTextures();
    world.LoadProcessorTextures();
    world.LoadIngotTextures();
    world.LoadMoltenIronTexture();
    world.LoadManufacturingMachineTextures();
    world.LoadManufacturingTextures();
    world.LoadCorruptionSourceTexture();

    world.Generate();
    while(WindowShouldClose() == false) {
        player.Update();
        camera.target = {player.x, player.y};

        Vector2 mousePosition = GetScreenToWorld2D(GetMousePosition(), camera);
        int mouseTileX = (int)floor(mousePosition.x/tileSize);
        int mouseTileY = (int)floor(mousePosition.y/tileSize);

        HandleInput(player, world, selectedMachine, selectedDirection, player.inventory, mouseTileX, mouseTileY);
        float dt = GetFrameTime();

        world.UpdateMachines(dt);
        world.UpdateConveyorAnimation(dt);
        world.UpdateItems(dt);
        world.UpdateDrillAnimation(dt);
        world.UpdateProcessors(dt);
        world.UpdateSplitterConveyorAnimation(dt);
        world.UpdateCorruption(dt);

        world.TransferItems();
        world.transferConveyorToProcessor();
        world.transferConveyorToStorage();
        world.transferConveyorToSplitter();
        world.transferSplitterToConveyor();

        world.OutputDrillResources();
        world.OutputProcessorResources();

        world.UpdateCorruptionAttack(dt, player);

        BeginDrawing();
            ClearBackground(GREEN);
        
            BeginMode2D(camera);
                world.Draw();
                world.DrawCorruption();
                world.DrawMachines();
                world.DrawItems();
                player.Draw();
                world.DrawMachinePreview(mouseTileX, mouseTileY, selectedMachine, selectedDirection, player.inventory);
                if(world.isValidtile(mouseTileX, mouseTileY)) {
                    DrawRectangleLines(
                        mouseTileX * tileSize,
                        mouseTileY * tileSize,
                        tileSize,
                        tileSize,
                        RED
                    );
                }
            EndMode2D();

            DrawText(TextFormat("Player HP: %d", player.health), 10, 70, 20, RED);

            DrawText(TextFormat("Source HP: %d", world.corruptionSourceHealth), 10, 100, 20, PURPLE);

            DrawText(TextFormat("Corruption Active: %d", world.corruptionActive), 10, 130, 20, BLACK);

            if(world.isValidtile(mouseTileX, mouseTileY) && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::DRILL) {
                DrawText(
                    TextFormat("Drill Storage: %d / 10", world.machinesTiles[mouseTileY][mouseTileX].storedResources),
                    10, 160, 20, WHITE
                );
            }
            world.DrawMachineInfo(selectedMachine, player.inventory);
            DrawText(TextFormat("X: %.2f | Y: %2.f", mousePosition.x, mousePosition.y), 10, 40, 20, BLACK);
            DrawText(TextFormat("X : %.2f | Y: %.2f", player.x, player.y), 10, 10, 20, BLACK);
            world.drawStorageUI(mouseTileX, mouseTileY);
            world.drawProcessorUI(mouseTileX, mouseTileY);
            world.DrawInventoryUI(player.inventory);
        EndDrawing();
    };

    UnloadTexture(player.playerTexture);
    for(int i = 0; i < 15; i ++) {
        UnloadTexture(world.conveyorTexture[i]);
        UnloadTexture(world.casterTexture[i]);
    }
    for(int i = 0; i < 12; i ++) {
        UnloadTexture(world.drillTexture[i]);
    };
    for(int i = 0; i < 11; i++) {
        UnloadTexture(world.smelterTexture[i]);
    }
    for(int i = 0; i < 3; i++) {
        UnloadTexture(world.oresTextures[i]);
    }
    for(int i = 0; i < 2; i++) {
        UnloadTexture(world.ingotTextures[i]);
    }
    UnloadTexture(world.storageContainerTexture);
    UnloadTexture(world.moltenIronBlobTexture);
    CloseWindow();
    return 0;
}