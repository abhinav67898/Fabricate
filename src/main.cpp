#include <raylib.h>
#include "../assets/Sprites/characterSprite.c"
#include "../assets/Sprites/Conveyor_UPSprite.c"
#include "../assets/Sprites/oresSprites.c"
#include "../assets/Sprites/MiningDrillbasic.c"
#include <iostream>
#include <math.h>
#include <raymath.h>

const int windowHeight = 800;
const int windowWidth = 800;
const int frameRate = 24;
int cellSize = 20;
const int tileSize = 32;
const int worldWidth = 100;
const int worldHeight = 100;

using namespace std;

enum class Terrain {
    GRASS, 
    WATER,
    IRON,
    COPPER,
    COAL
};

enum class Machines {
    NONE,
    DRILL,
    CONVEYOR
};

enum class Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

enum class Items {
    NONE,
    IRON,
    COPPER,
    COAL
};

struct ItemData {
    Items type = Items::NONE;
    float progress = 0.0f;
};

struct MachineData {
    Machines type = Machines::NONE;
    float timer = 0.0f;
    int storedResources = 0;
    Direction direction = Direction::RIGHT;

    ItemData item;
};

struct playerInventory {
    int iron = 0;
    int copper = 0;
    int coal = 0;
};

class World {
    public: 
        int width;
        int height;
        int tileSize;
        int number;
        Color tileColor;
        Terrain tiles[100][100];
        MachineData machinesTiles[100][100];
        Texture2D drillTexture[12];
        int drillFrame = 0;
        float drillFrameTimer = 0.0f;
        float drillFrameFPS = 24.0f;

        Texture2D conveyorTexture[15];
        int conveyorFrame = 0;
        float conveyorTimer = 0.0f;
        float conveyorFPS = 24.0f;

        Texture2D oresTextures[3];


        void Generate() {
            Image perlinNoise = GenImagePerlinNoise(
                worldWidth, worldHeight, 0, 0, 2.0f
            );

            for(int i = 0; i < worldHeight; i++) {
                for (int j = 0; j < worldWidth; j++) {
                    Color pixel = GetImageColor(perlinNoise, j, i);

                    number = pixel.r;

                    // 225 / 50% = 112
                    // 225 / 20% = 45 
                    // 225 / 10% = 23
                    if(number <= 147) {
                        tiles[i][j] = Terrain::GRASS;
                    } else if(number > 147 && number <= 157) {
                        tiles[i][j] = Terrain::WATER;
                    } else if(number > 157 && number <= 180) {
                        tiles[i][j] = Terrain::IRON;
                    } else if(number > 180 && number <= 203) {
                        tiles[i][j] = Terrain::COPPER;
                    } else if(number > 203 && number <= 225) {
                        tiles[i][j] = Terrain::COAL;
                    };

                    //Machine Generation
                    machinesTiles[i][j].type = Machines::NONE;

                }
            }
        }

        bool isValidtile(int x, int y) {
            return (x >= 0 && x < width && y >=0 && y < height);
        }
        
        bool isConveyor(int x, int y) {
            return(isValidtile(x,y) && machinesTiles[y][x].type == Machines::CONVEYOR);
        }

        bool isEmptyConveyor(int x, int y) {
            return(isConveyor(x,y) && machinesTiles[y][x].item.type == Items::NONE);
        }

        void getTerrainItem(Terrain terrain) {
        }

        void Draw() {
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

        void DrawMachines() {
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

                    if(machine.type == Machines::CONVEYOR) {
                        Vector2 positionConveyor = {
                            (float)(x*tileSize),
                            (float)(y*tileSize)
                        };
                        float scale = (float)tileSize / 16;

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
                }
            }
        };

        void UpdateMachines(float dt) {
            for(int y = 0; y < height; y++) {
                for(int x = 0; x < width; x++) {
                    MachineData& machine = machinesTiles[y][x];
                    if(machine.type == Machines::DRILL) {
                        if(machine.storedResources < 10) {
                            machine.timer +=dt;
                            if(machine.timer >= 2.0f) {
                                machine.storedResources += 1;
                                machine.timer -= 2;
                                cout << ">> Storage of machine at " << y << ", " << x << "is: " << machine.storedResources << "\n";
                            }
                        }
                    }
                }
            }
        };

        void LoadConveyorTextures() {
            for(int i = 0; i < 15; i++) {
                Image frame = {
                    (void*)Conveyor_UpSprite_data[i],
                    16, 16, 1,
                    PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
                };

                conveyorTexture[i] = LoadTextureFromImage(frame);
                SetTextureFilter(conveyorTexture[i], TEXTURE_FILTER_POINT);
            }
        }

        void LoadDrillTextures() {
            for(int i = 0; i < 12; i++) {
                Image frame = {
                    (void*)miningdrillbasic_data[i], 
                    16, 16, 1, 
                    PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
                };

                drillTexture[i] = LoadTextureFromImage(frame);
                SetTextureFilter(drillTexture[i], TEXTURE_FILTER_POINT);
            }
        }

        void UpdateConveyorAnimation(float dt) {
            conveyorTimer += dt;
            while(conveyorTimer >= 1.0f / conveyorFPS) {
                conveyorFrame = (conveyorFrame + 1) % 15;
                conveyorTimer -= 1.0f / conveyorFPS;
            }
        }

        void UpdateDrillAnimation(float dt) {
            drillFrameTimer += dt;
            while(drillFrameTimer >= 1.0f / drillFrameFPS) {
                drillFrame = (drillFrame + 1) % 12;
                drillFrameTimer -= 1.0f / drillFrameFPS;
            }
        }

        void LoadOresTextures() {
            for(int i = 0; i < 3; i++) {
                Image frameOres = {
                    (void*)oresSprites_data[i],
                    16, 16, 1,
                    PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
                };

                oresTextures[i] = LoadTextureFromImage(frameOres);
                SetTextureFilter(oresTextures[i], TEXTURE_FILTER_POINT);
            }
        }

        void drawItems() {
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

        
        Vector2 getDirectionVector(Direction direction) {
            switch(direction) {
                case Direction::UP:
                return {0, -1};
                case Direction::DOWN: 
                return {0, 1};
                case Direction::RIGHT:
                    return {1, 0};
                case Direction::LEFT:
                    return {-1, 0};
                default:
                    return {0, 0};
                }
            }

        void TransferItems() {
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

        void UpdateItems(float dt) {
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
        
        void OutputDrillResources() {
            for(int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    MachineData& source = machinesTiles[y][x];
                    if(source.type == Machines::DRILL && source.storedResources > 0) {
                        Vector2 dir = getDirectionVector(source.direction);
                        int nextX = x + (int)dir.x;
                        int nextY = y + (int)dir.y;

                        if(!isValidtile(nextX, nextY)) {
                            continue;
                        }

                        MachineData& destination = machinesTiles[nextY][nextX];

                        if(!isConveyor(nextX, nextY)) {
                            continue;
                        }
                        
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
};

class Player {
    public: 
        Texture2D texture;
        playerInventory inventory; // To add an item simply player.investory.iron++;
        float x;
        float y;
        float speed;
        int health;

    void Draw() {
        DrawTextureEx(texture, {x,y}, 0.0f, 3.0f, WHITE);
    }

    void Update() {
        float dt = GetFrameTime(); 
        Vector2 direction = {0.0f, 0.0f};

        if(IsKeyDown(KEY_W)) {
            direction.y -= 1.0f;
        };

        if(IsKeyDown(KEY_A)) {
            direction.x -= 1.0f;
        };

        if(IsKeyDown(KEY_S)) {
            direction.y += 1.0f;
        };

        if(IsKeyDown(KEY_D)) {
            direction.x += 1.0f;
        }

        direction = Vector2Normalize(direction);
        
        x += direction.x * speed * dt;
        y += direction.y * speed * dt;
    }
};

int main() {
    Player player;
    World world;
    cout << " >> Player Intialized" << endl;

    Image image = {(void*)charactersprite_data[0], 16, 16, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    cout << ">> Image Object Intialized and Populated" << endl;

    world = {worldWidth, worldHeight, tileSize};

    //Initialise Window   
    InitWindow(cellSize*40 , cellSize*40, "Fabricate");
    SetTargetFPS(frameRate);
    cout << ">> Window Created" << endl;

    player = {LoadTextureFromImage(image), {0} , (float)cellSize*10, (float)cellSize*10, 200.00f, 10};

    world.LoadConveyorTextures();
    world.LoadDrillTextures();
    world.LoadOresTextures();
    
    Camera2D camera = {{(float)cellSize*20, (float)cellSize*20}, {player.x, player.y}, 0.0f, 1.0f};

    Machines selectedMachine = Machines::DRILL;
    Direction selectedDirection = Direction::RIGHT;

    world.Generate();
    //GAME LOOP STARS HERE
    while(WindowShouldClose() == false) {

        //Updates
        player.Update();
        camera.target = {player.x, player.y};

        Vector2 mousePosition = GetScreenToWorld2D(GetMousePosition(), camera);
        int mouseTileX = (int)floor(mousePosition.x/tileSize);
        int mouseTileY = (int)floor(mousePosition.y/tileSize);


        bool validTile = {
            mouseTileX >=0 &&
            mouseTileX < world.width &&
            mouseTileY >=0 &&
            mouseTileY < world.height
        };

        world.UpdateMachines(GetFrameTime());
        world.UpdateConveyorAnimation(GetFrameTime());
        world.UpdateItems(GetFrameTime());
        world.UpdateDrillAnimation(GetFrameTime());
        world.TransferItems();
        world.OutputDrillResources();

        BeginDrawing();
            ClearBackground(GREEN);
        
            BeginMode2D(camera);
                world.Draw();
                world.DrawMachines();
                world.drawItems();
                player.Draw();

                //Select Drill
                if(IsKeyPressed(KEY_ONE)) {
                    selectedMachine = Machines::DRILL;
                };

                //Select Conveyor
                if(IsKeyPressed(KEY_TWO)) {
                    selectedMachine = Machines::CONVEYOR;
                }

                if(IsKeyPressed(KEY_R)) {
                    selectedDirection = static_cast<Direction>((static_cast<int>(selectedDirection) + 1) % 4);
                };
                
                //Tile Validator
                if(validTile) {
                    DrawRectangleLines(mouseTileX * tileSize, mouseTileY * tileSize, tileSize, tileSize, RED);
                };

                if(validTile && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if(world.machinesTiles[mouseTileY][mouseTileX].type != Machines::DRILL) {
                        switch(world.tiles[mouseTileY][mouseTileX]) {
                            case Terrain::IRON: 
                                player.inventory.iron++;
                                break;
                            case Terrain::COAL: 
                                player.inventory.coal++;
                                break;
                            case Terrain::COPPER:
                                player.inventory.copper++;
                                break;
                            default:
                                break;
                        };
                    };
                };

                if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                    // cout << ">> Right Mouse Cick detected \n";
                    if(validTile) {
                        // cout << ">> Tile is Valid \n";
                        if(player.inventory.iron >=5) {
                            // cout << "Player Has Sufficient Iron: " << player.inventory.iron <<"\n";
                            if(world.machinesTiles[mouseTileY][mouseTileX].type == Machines::NONE && selectedMachine == Machines::DRILL) {
                                if(world.tiles[mouseTileY][mouseTileX] != Terrain::WATER && world.tiles[mouseTileY][mouseTileX] != Terrain::GRASS) {
                                    player.inventory.iron -= 5;
                                    world.machinesTiles[mouseTileY][mouseTileX].type = Machines::DRILL;
                                    world.machinesTiles[mouseTileY][mouseTileX].direction = selectedDirection;
                                }
                            };
                        };
                    };
                };

                
                if(IsKeyPressed(KEY_E) && validTile && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::DRILL) {
                    int temp = world.machinesTiles[mouseTileY][mouseTileX].storedResources;
                    switch(world.tiles[mouseTileY][mouseTileX]) {
                        case Terrain::IRON:
                            player.inventory.iron += temp;
                            world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                            break;
                        case Terrain::COAL:
                            player.inventory.coal += temp;
                            world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                            break;
                        case Terrain::COPPER:
                            player.inventory.copper += temp;
                            world.machinesTiles[mouseTileY][mouseTileX].storedResources -= temp;
                            break;                            
                        default:
                            break;
                    }
                }

                if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && validTile && player.inventory.iron >= 1 && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::NONE && selectedMachine == Machines::CONVEYOR) {
                    if(world.tiles[mouseTileY][mouseTileX] != Terrain::WATER) {
                        player.inventory.iron -= 1;
                        world.machinesTiles[mouseTileY][mouseTileX].type = Machines::CONVEYOR;
                        world.machinesTiles[mouseTileY][mouseTileX].direction = selectedDirection;
                    }
                }

                //Conveyor Rotation 
                if(validTile && IsKeyPressed(KEY_R)) {
                    if(world.machinesTiles[mouseTileY][mouseTileX].type == Machines::CONVEYOR) {
                        world.machinesTiles[mouseTileY][mouseTileX].direction = static_cast<Direction>((static_cast<int>(world.machinesTiles[mouseTileY][mouseTileX].direction) + 1 ) %4);
                    }
                }

                if(IsKeyPressed(KEY_F)) {
                    if(validTile) {
                        if(world.machinesTiles[mouseTileY][mouseTileX].type == Machines::CONVEYOR) {
                            if(world.machinesTiles[mouseTileY][mouseTileX].item.type == Items::NONE) {
                                world.machinesTiles[mouseTileY][mouseTileX].item.type = Items::IRON;
                                world.machinesTiles[mouseTileY][mouseTileX].item.progress = 0.0f;
                            }
                        }
                    }
                }

                
            EndMode2D();
            if(validTile && world.machinesTiles[mouseTileY][mouseTileX].type == Machines::DRILL) {
                DrawText(
                    TextFormat("Drill Storage: %d / 10", world.machinesTiles[mouseTileY][mouseTileX].storedResources),
                    10, 160, 20, WHITE
                );
            }
            const char* machineName = selectedMachine == Machines::DRILL ? "Drill" : "Conveyor";
            DrawText(TextFormat("Selected: %s", machineName), 10, 190, 20, WHITE);
            DrawText(TextFormat("X: %.2f | Y: %2.f", mousePosition.x, mousePosition.y), 10, 40, 20, BLACK);
            DrawText(TextFormat("X : %.2f | Y: %.2f", player.x, player.y), 10, 10, 20, BLACK);
            DrawText(TextFormat("Iron: %d", player.inventory.iron), 10, 70, 20, WHITE);
            DrawText(TextFormat("Copper: %d", player.inventory.copper), 10, 100, 20, WHITE);
            DrawText(TextFormat("Coal: %d", player.inventory.coal), 10, 130, 20, WHITE);
        EndDrawing();
    };

    UnloadTexture(player.texture);
    for(int i = 0; i < 15; i ++) {
        UnloadTexture(world.conveyorTexture[i]);
    }
    for(int i = 0; i < 12; i ++) {
        UnloadTexture(world.drillTexture[i]);
    };
    CloseWindow();
    return 0;
}