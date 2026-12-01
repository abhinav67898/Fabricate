#include <raylib.h>
#include "../World.h"
#include "../Player/Player.h"

#include "../../assets/Sprites/characterSprite.c"
#include "../../assets/Sprites/Conveyor_UPSprite.c"
#include "../../assets/Sprites/oresSprites.c"
#include "../../assets/Sprites/MiningDrillbasic.c"
#include "../../assets/Sprites/storageContainerSprite.c"

void Player::LoadPlayerTexture() {
    Image playerImage = {(void*)charactersprite_data[0], 16, 16, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    
    playerTexture = LoadTextureFromImage(playerImage);
    SetTextureFilter(playerTexture, TEXTURE_FILTER_POINT);
}

void World::LoadConveyorTextures() {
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

void World::LoadDrillTextures() {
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

void World::LoadOresTextures() {
    for(int i = 0; i < 3; i++) {
        Image frameOres = {
            (void*)oresSprites_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        oresTextures[i] = LoadTextureFromImage(frameOres);
        SetTextureFilter(oresTextures[i], TEXTURE_FILTER_POINT);
    }
};

void World::LoadStorageTextures() {
    Image storageContainerImage = {(void*)storagecontainersprite_data[0], 16, 16, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    storageContainerTexture = LoadTextureFromImage(storageContainerImage);
    SetTextureFilter(storageContainerTexture, TEXTURE_FILTER_POINT);
}
