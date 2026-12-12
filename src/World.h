#pragma once

#include <raylib.h>
#include "Types.h"
#include "Recipes/Recipes.h"
#include "Player/Player.h"
#include <vector>

class World {
    public: 
        int width;
        int height;
        int tileSize;
        Color tileColor;
        Terrain tiles[100][100];
        Corruption corruptionTiles[100][100];
        MachineData machinesTiles[100][100];
        Texture2D drillTexture[12];
        int drillFrame = 0;
        float drillFrameTimer = 0.0f;
        float drillFrameFPS = 24.0f;

        Texture2D conveyorTexture[15];
        int conveyorFrame = 0;
        float conveyorTimer = 0.0f;
        float conveyorFPS = 24.0f;

        Texture2D splitterConveyorTexture[16];
        int splitterConveyorFrame = 0;
        float splitterConveyorTimer = 0.0f;
        float splitterConveyorFPS = 24.0f;

        Texture2D corruptionSourceTexture[8];
        int corruptionSourceFrame = 0;
        float corruptionSourceTimer = 0.0f;
        float corruptionSourceFPS = 24.0f;
        float corruptionTimer = 0.0f;
        float corruptionSpreadInterval = 5.0f;
        int corruptionSourceHealth = 6;
        float corruptionAttacktimer = 0.0f;
        float corruptionAttackRadius = 10.0f;
        float corruptionAttackInterval = 1.0;
        bool corruptionActive = true;
        int corruptionSourceX = 50;
        int corruptionSourceY = 50;
        std::vector<CorruptionSourceData> corruptionSources;
        float corruptionSpawnTimer = 0.0f;
        float corruptionBaseSpawnInterval = 90.0f;
        float corruptionMinSpawnInterval = 15.0f;
        
        Texture2D oresTextures[3];
        Texture2D ingotTextures[2];
        Texture2D moltenIronBlobTexture;
        Texture2D itemTextures[static_cast<int>(Items::COUNT)] = {};
        
        Texture2D storageContainerTexture;
        Texture2D smelterTexture[11];
        Texture2D casterTexture[15];
        Texture2D stampingPressTexture[4];
        Texture2D staticMachineTextures[static_cast<int>(Items::COUNT)] = {};
        
        void Generate(); //World generation
        void Draw(); //Terrain Draw
        void DrawCorruption(); //Dra coprton bruh
        void DrawMachines(); //Machine Drawing
        void DrawItems(); //Draw Items
        void drawStorageUI(int mouseTileX, int mouseTileY);
        void DrawMachinePreview(int mouseTileX, int mouseTileY, Machines selectedMachine, Direction selectedDirection, const playerInventory& inventory);
        
        //Textures Loading
        void LoadConveyorTextures();
        void LoadDrillTextures();
        void LoadOresTextures();
        void LoadStorageTextures();
        void LoadProcessorTextures();
        void LoadIngotTextures();
        void LoadMoltenIronTexture();
        void LoadItemTextures(Items item, void* data, int width, int height);
        void LoadManufacturingTextures();
        void LoadStaticMachineTextures(Machines machine, void* data, int width, int height);
        void LoadManufacturingMachineTextures();
        void LoadCorruptionSourceTexture();
        
        //UI Functions
        void DrawMachineInfo(Machines selectedMachine, const playerInventory& inventory);
        void drawProcessorUI(int x, int y);
        void DrawInventoryUI(const playerInventory& inventory);
        
        //Machine Updates
        void UpdateMachines(float dt);
        void UpdateConveyorAnimation(float dt);
        void UpdateDrillAnimation(float dt);
        void UpdateSplitterConveyorAnimation(float dt);
        void UpdateItems(float dt);
        void UpdateProcessors(float dt);
        void UpdateCorruption(float dt);
        void TransferItems();
        void OutputDrillResources();
        void OutputProcessorResources();
        
        //Corruption
        void UpdateCorruptionAttack(float dt, Player& player);
        void AttackCorruptionSource(Player& player);
        bool SpawnCorruptionSource();
        void UpdateCorruptionSpawning(float dt);
        
        //Transferring
        void transferConveyorToSplitter();
        void transferConveyorToProcessor();
        void transferConveyorToStorage();
        void transferSplitterToConveyor();

        //Storage Functions
        int getStorageCount(const StorageData& storage);
        bool isStorageFull(const StorageData& storage);
        
        //Validation Functions
        bool isValidtile(int x, int y);
        bool isConveyor(int x, int y);
        bool isEmptyConveyor(int x, int y);
        bool isStorageContainer(int x, int y);
        bool isEmptyTile(int x, int y);
        bool canPlaceMachine(int x, int y, Machines machine, const playerInventory& inventory);
        bool isProcessor(Machines type);
        
        //Helper Functions
        Vector2 getDirectionVector(Direction Direction);
        void DrawDirectionIndicator(int x, int y, Direction Direction);
        int getMachineCost(Machines machine);
        const char* getMachineName(Machines machine);
        bool insertIntoStorage(StorageData& storage, Items item);
        bool insertIntoProcessor(MachineData& machine, Items Item);
        const char* getItemName(Items item);

        //Initialization
        void initializeProcessor(MachineData& machine);
};