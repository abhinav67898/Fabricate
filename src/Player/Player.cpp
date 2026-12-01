#include "Player.h"
#include <raylib.h>
#include <raymath.h>
#include "../Config/Config.h"

void Player::Draw() {
    DrawTextureEx(playerTexture, {x,y}, 0.0f, 3.0f, WHITE);
} 

void Player::Update() {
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
        
        // Apply movement
        x += direction.x * speed * dt;
        y += direction.y * speed * dt;
        
        x = Clamp(x, 0.0f, (float)(worldWidth * tileSize - 48));
        y = Clamp(y, 0.0f, (float)(worldHeight * tileSize - 48));
};