#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include <raylib.h>
#include <math.h>
#include <raymath.h>

#include "Player/Player.h"
#include "Config/Config.h"
#include "World.h"
#include "IndO/Input.h"

int main() {
    static Player player;
    static World world{worldWidth, worldHeight, tileSize};

    //Initialise Window   
   #ifdef __EMSCRIPTEN__
        InitWindow(1280, 720, "Fabricate");
    #else
        InitWindow(windowWidth, windowHeight, "Fabricate");
        ToggleBorderlessWindowed();
        SetTargetFPS(frameRate);
    #endif

    static Camera2D camera = {
        {(float)GetScreenWidth()/2.0f, (float)GetScreenHeight()/2.0f},
        {player.x, player.y},
        0.0f,
        1.0f
    };

    static Machines selectedMachine = Machines::DRILL;
    static Direction selectedDirection = Direction::RIGHT;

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
    static Vector2 spawnPosition = {player.x, player.y};
    static playerInventory startingInventory = player.inventory;

    auto UpdateFrame = []() {
            if(player.health > 0 && !world.worldDefeated) {
                player.Update();
            }
            
            camera.offset = {
                GetScreenWidth() / 2.0f,
                GetScreenHeight() / 2.0f
            };
    
            float halfWidth = GetScreenWidth() / (2.0f * camera.zoom);
            float halfHeight = GetScreenHeight() / (2.0f * camera.zoom);
    
            float mapWidth = world.width * tileSize;
            float mapHeight = world.height * tileSize;
    
            camera.target.x = (mapWidth <= halfWidth * 2) ? mapWidth / 2.0f : Clamp(player.x, halfWidth, mapWidth - halfWidth);
            camera.target.y = (mapHeight <= halfHeight * 2) ? mapHeight / 2.0f : Clamp(player.y, halfHeight, mapHeight - halfHeight);
            
            Vector2 mousePosition = GetScreenToWorld2D(GetMousePosition(), camera);
            int mouseTileX = (int)floor(mousePosition.x/tileSize);
            int mouseTileY = (int)floor(mousePosition.y/tileSize);
            
            float dt = GetFrameTime();
            
            BeginDrawing();
            if(player.health > 0 && !world.worldDefeated) {
                HandleInput(player, world, selectedMachine, selectedDirection, player.inventory, mouseTileX, mouseTileY);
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
                world.UpdateCorruptionSpawning(dt);
                if(world.GetCorruptionPercentage() >= world.corruptionDefeatThreshold) {
                    world.worldDefeated = true;
                }
        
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
        
                    DrawText(TextFormat("World Corruption: %.2f%%", world.GetCorruptionPercentage()), 10, 130, 20, PURPLE);
        
                    DrawText(TextFormat("Active Sources: %d", static_cast<int>(world.corruptionSources.size())), 10, 100, 20, PURPLE);
        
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
                } else if(world.worldDefeated) {
                    ClearBackground(BLACK);
                    DrawText("WORLD LOST",
                        (GetScreenWidth() - MeasureText("WORLD LOST", 40)) / 2,
                        GetScreenHeight() / 2 - 40,
                        40, WHITE);
                    
                    DrawText("Press ENTER to START AGAIN",
                        (GetScreenWidth() - MeasureText("Press ENTER to START AGAIN", 20)) / 2,
                        GetScreenHeight() / 2 + 20,
                        20, GRAY);
                    if(IsKeyPressed(KEY_ENTER)) {
                        world.Generate();
                        player.health = player.maxHealth;
                        player.inventory = startingInventory;
                        player.x = spawnPosition.x;
                        player.y = spawnPosition.y;
    
                        selectedMachine = Machines::DRILL;
                        selectedDirection = Direction::RIGHT;
                    }
                } else {
                    ClearBackground(BLACK);
                    DrawText("GAME OVER",
                        (GetScreenWidth() - MeasureText("GAME OVER", 40)) / 2,
                        GetScreenHeight() / 2 - 40,
                        40, WHITE);
                    
                    DrawText("Press ENTER to Respawn",
                        (GetScreenWidth() - MeasureText("Press ENTER to Respawn", 20)) / 2,
                        GetScreenHeight() / 2 + 20,
                        20, GRAY);
                    if(IsKeyPressed(KEY_ENTER)) {
                        player.health = player.maxHealth;
                        player.x = spawnPosition.x;
                        player.y = spawnPosition.y;
                        for(auto& source : world.corruptionSources) {
                            source.attackTimer = 0.0f;
                        }
                    }
                }
                EndDrawing();
    };

    #ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(UpdateFrame, 0, 1);
    #else
        while (!WindowShouldClose()) {
            UpdateFrame();
        }
    #endif
    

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
};

