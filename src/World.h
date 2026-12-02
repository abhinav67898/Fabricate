#pragma once

#include <raylib.h>
#include "Types.h"

class World {
    public: 
        int width;
        int height;
        int tileSize;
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

        Texture2D storageContainerTexture;

        void Generate(); //World generation
        void Draw(); //Terrain Draw
        void DrawMachines(); //Machine Drawing
        void drawItems(); //Draw Items
        void drawStorageUI(int mouseTileX, int mouseTileY);
        void DrawMachinePreview(int mouseTileX, int mouseTileY, Machines selectedMachine, Direction selectedDirection, const playerInventory& inventory);

        //Textures Loading
        void LoadConveyorTextures();
        void LoadDrillTextures();
        void LoadOresTextures();
        void LoadStorageTextures();

        //UI Functions
        void DrawMachineInfo(Machines selectedMachine, const playerInventory& inventory);

        //Machine Updates
        void UpdateMachines(float dt);
        void UpdateConveyorAnimation(float dt);
        void UpdateDrillAnimation(float dt);
        void UpdateItems(float dt);
        void TransferItems();
        void OutputDrillResources();
        
        //Storage Functions
        int getStorageCount(const StorageData& storage);
        bool isStorageFull(const StorageData& storage);
        bool insertIntoStorage(StorageData& storage, Items item);
        void transferConveyorToStorage();

        //Validation Functions
        bool isValidtile(int x, int y);
        bool isConveyor(int x, int y);
        bool isEmptyConveyor(int x, int y);
        bool isStorageContainer(int x, int y);
        bool isEmptyTile(int x, int y);
        bool canPlaceMachine(int x, int y, Machines machine, const playerInventory& inventory);

        //Helper Functions
        Vector2 getDirectionVector(Direction Direction);
        void DrawDirectionIndicator(int x, int y, Direction Direction);
        int getMachineCost(Machines machine);
        const char* getMachineName(Machines machine);
};