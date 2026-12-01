#pragma once

#include <raylib.h>
#include "../Types.h"

class Player {
    public:
        Texture2D playerTexture;
        playerInventory inventory; // To add an item simply player.investory.iron++;

        float x = 200.0f;
        float y = 200.0f;
        float speed = 200.0f;
        int health = 10;

        void Draw();
        void Update();
        void LoadPlayerTexture();
};