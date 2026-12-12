#include <raylib.h>
#include "../World.h"
#include "../Player/Player.h"

#include "../../assets/Sprites/characterSprite.c"
#include "../../assets/Sprites/Conveyor_UPSprite.c"
#include "../../assets/Sprites/oresSprites.c"
#include "../../assets/Sprites/MiningDrillbasic.c"
#include "../../assets/Sprites/storageContainerSprite.c"
#include "../../assets/Sprites/CasterSprite.c"
#include "../../assets/Sprites/SmelterSprite.c"
#include "../../assets/Sprites/IngotSprites.c"
#include "../../assets/Sprites/moltenIronBlobSprite.c"
#include "../../assets/Sprites/ironPlateSprite.c"
#include "../../assets/Sprites/ironDiskSprite.c"
#include "../../assets/Sprites/ironShaftSprite.c"
#include "../../assets/Sprites/gearWheelSprite.c"
#include "../../assets/Sprites/mechanichalUnitSprite.c"
#include "../../assets/Sprites/rollingMillSprite.c"
#include "../../assets/Sprites/stampingPressSprite.c"
#include "../../assets/Sprites/latheSprite.c"
#include "../../assets/Sprites/gearHobberSprite.c"
#include "../../assets/Sprites/assemblerSprite.c"
#include "../../assets/Sprites/splitterConveyorSprite.c"
#include "../../assets/Sprites/corruptionSourceSprite.c"

void Player::LoadPlayerTexture() {
    Image playerImage = {(void*)charactersprite_data[0], 16, 16, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    
    playerTexture = LoadTextureFromImage(playerImage);
    SetTextureFilter(playerTexture, TEXTURE_FILTER_POINT);
}

void World::LoadCorruptionSourceTexture() {
    for(int i = 0; i < CORRUPTIONSOURCESPRITE_FRAME_COUNT; i++) {
        Image frame = {
            (void*)corruptionsourcesprite_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };
        corruptionSourceTexture[i] = LoadTextureFromImage(frame);
        SetTextureFilter(corruptionSourceTexture[i], TEXTURE_FILTER_POINT);
    }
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

    for(int i = 0; i < SPLITTERCONVEYORSPRITE_FRAME_COUNT; i++) {
        Image frame = {
            (void*)splitterconveyorsprite_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };
        splitterConveyorTexture[i] = LoadTextureFromImage(frame);
        SetTextureFilter(splitterConveyorTexture[i], TEXTURE_FILTER_POINT);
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
    Items oreTypes[3] = {
        Items::IRON,
        Items::COPPER,
        Items::COAL
    };

    for(int i = 0; i < 3; i++) {
        int itemIndex = static_cast<int>(oreTypes[i]);
        Image frameOres = {
            (void*)oresSprites_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        itemTextures[itemIndex] = LoadTextureFromImage(frameOres);
        SetTextureFilter(itemTextures[itemIndex], TEXTURE_FILTER_POINT);
        oresTextures[i] = itemTextures[itemIndex];
    }
};

void World::LoadStorageTextures() {
    Image storageContainerImage = {(void*)storagecontainersprite_data[0], 16, 16, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    storageContainerTexture = LoadTextureFromImage(storageContainerImage);
    SetTextureFilter(storageContainerTexture, TEXTURE_FILTER_POINT);
}

void World::LoadProcessorTextures() {
    for(int i = 0; i < CASTERSPRITE_FRAME_COUNT; i++) {
        Image casterFrames = {
            (void*)castersprite_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        casterTexture[i] = LoadTextureFromImage(casterFrames);
        SetTextureFilter(casterTexture[i], TEXTURE_FILTER_POINT);
    }

    for(int i = 0; i < SMELTERSPRITE_FRAME_COUNT; i++) {
        Image smelterFrames = {
            (void*)smeltersprite_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        smelterTexture[i] = LoadTextureFromImage(smelterFrames);
        SetTextureFilter(smelterTexture[i], TEXTURE_FILTER_POINT);
    }

    for(int i = 0; i < STAMPINGPRESSSPRITE_FRAME_COUNT; i++) {
        Image stampingPressFrames = {
            (void*)stampingpresssprite_data[i],
            16, 16, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        stampingPressTexture[i] = LoadTextureFromImage(stampingPressFrames);
        SetTextureFilter(stampingPressTexture[i], TEXTURE_FILTER_POINT);
    }
}

void World::LoadIngotTextures() {
    for(int i = 0; i < INGOTSPRITES_FRAME_COUNT; i++) {
        Image ingotFrames = {
            (void*)ingotsprites_data[i],
            INGOTSPRITES_FRAME_WIDTH, INGOTSPRITES_FRAME_HEIGHT, 1,
            PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        ingotTextures[i] = LoadTextureFromImage(ingotFrames);
        SetTextureFilter(ingotTextures[i], TEXTURE_FILTER_POINT);
    }
    itemTextures[static_cast<int>(Items::IRON_INGOT)] = ingotTextures[0];
}

void World::LoadMoltenIronTexture() {
    int itemIndex = static_cast<int>(Items::MOLTEN_IRON);
    Image moltenIronFrame = {
        (void*)moltenironblob_data[0],
        MOLTENIRONBLOB_FRAME_WIDTH,
        MOLTENIRONBLOB_FRAME_HEIGHT,
        1,
        PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    itemTextures[itemIndex] = LoadTextureFromImage(moltenIronFrame);
    SetTextureFilter(itemTextures[itemIndex], TEXTURE_FILTER_POINT);
    moltenIronBlobTexture = itemTextures[itemIndex];
}

void World::LoadItemTextures(Items item, void* data, int width, int height) {
    int itemIndex = static_cast<int>(item);
    Image itemFrame = {
        data, 
        width,
        height,
        1,
        PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    itemTextures[itemIndex] = LoadTextureFromImage(itemFrame);
    SetTextureFilter(itemTextures[itemIndex], TEXTURE_FILTER_POINT);
}

void World::LoadManufacturingTextures() {
    LoadItemTextures(Items::IRON_PLATE, (void*)ironplatesprite_data[0], IRONPLATESPRITE_FRAME_WIDTH, IRONPLATESPRITE_FRAME_HEIGHT);
    LoadItemTextures(Items::IRON_DISK, (void*)irondisksprite_data[0], IRONDISKSPRITE_FRAME_WIDTH, IRONDISKSPRITE_FRAME_HEIGHT);
    LoadItemTextures(Items::IRON_SHAFT, (void*)ironshaftsprite_data[0], IRONSHAFTSPRITE_FRAME_WIDTH, IRONSHAFTSPRITE_FRAME_HEIGHT);
    LoadItemTextures(Items::GEAR_WHEEL, (void*)gearwheelsprite_data[0], GEARWHEELSPRITE_FRAME_WIDTH, GEARWHEELSPRITE_FRAME_HEIGHT);
    LoadItemTextures(Items::MECHANICAL_UNIT, (void*)mechanichalunitsprite_data[0], MECHANICHALUNITSPRITE_FRAME_WIDTH, MECHANICHALUNITSPRITE_FRAME_HEIGHT);
}

void World::LoadStaticMachineTextures(Machines machine, void* data, int width, int height) {
    int machineIndex = static_cast<int>(machine); 
    if(machineIndex > 0 && machineIndex < static_cast<int>(Machines::COUNT)) {
        Image machineFrame = {
            data, width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
        };

        staticMachineTextures[machineIndex] = LoadTextureFromImage(machineFrame);
        SetTextureFilter(staticMachineTextures[machineIndex], TEXTURE_FILTER_POINT);
    }
}

void World::LoadManufacturingMachineTextures() {
    LoadStaticMachineTextures(Machines::ROLLING_MILL, (void*)rollingmillsprite_data[0], ROLLINGMILLSPRITE_FRAME_WIDTH, ROLLINGMILLSPRITE_FRAME_HEIGHT);
    LoadStaticMachineTextures(Machines::LATHE, (void*)lathesprite_data[0], LATHESPRITE_FRAME_WIDTH, LATHESPRITE_FRAME_HEIGHT);
    LoadStaticMachineTextures(Machines::GEAR_HOBBER, (void*)gearhobbersprite_data[0], GEARHOBBERSPRITE_FRAME_WIDTH, GEARHOBBERSPRITE_FRAME_HEIGHT);
    LoadStaticMachineTextures(Machines::ASSEMBLER, (void*)assemblersprite_data[0], ASSEMBLERSPRITE_FRAME_WIDTH, ASSEMBLERSPRITE_FRAME_HEIGHT);

}