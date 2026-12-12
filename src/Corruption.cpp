#include <raylib.h>
#include "Config/Config.h"
#include "World.h"
#include "Types.h"
#include "Recipes/Recipes.h"
#include <raymath.h>
#include <vector>

void World::UpdateCorruption(float dt) {
    if(!corruptionActive) {
        return;
    }
    corruptionTimer += dt;
    if(corruptionTimer >= corruptionSpreadInterval) {
        corruptionTimer -= corruptionSpreadInterval;
        TraceLog(LOG_INFO, "DT: %.4f | Timer: %.4f | Interval: %.2f", dt, corruptionTimer, corruptionSpreadInterval);
        std::vector<Vector2> newCorruptionTiles;
        for(int x = 0; x < 100; x++) {
            for(int y = 0; y < 100; y++) {
                Corruption& corruption = corruptionTiles[y][x];
                if(corruption == Corruption::NONE) {
                    continue;
                }

                for(int i = 0; i < 4; i++) {
                    Direction direction = static_cast<Direction>(i);
                    Vector2 neighbourCoords = getDirectionVector(direction);
                    int nextX = x + (int)neighbourCoords.x;
                    int nextY = y + (int)neighbourCoords.y;
                    if(isValidtile(nextX, nextY)) {
                        if(tiles[nextY][nextX] != Terrain::WATER) {
                            if(corruptionTiles[nextY][nextX] == Corruption::NONE) {
                                newCorruptionTiles.push_back({
                                    (float)nextX,
                                    (float)nextY
                                });
                            }
                        }
                    }
                }
            }
        }
        for(const Vector2& tile: newCorruptionTiles) {
            int x = static_cast<int>(tile.x);
            int y = static_cast<int>(tile.y);
            if(corruptionTiles[y][x] != Corruption::NONE) {
                continue;
            }
            corruptionTiles[y][x] = Corruption::CORRUPTED;
            machinesTiles[y][x] = MachineData{};
        }
    }

}

void World::UpdateCorruptionAttack(float dt, Player& player) {
    Corruption& corruption = corruptionTiles[corruptionSourceY][corruptionSourceX];

    if(!corruptionActive || corruption != Corruption::SOURCE) {
        return;
    }

    Vector2 sourceCenter = {((corruptionSourceX + 0.5f)*tileSize), ((corruptionSourceY + 0.5f)*tileSize)};
    Vector2 playerCenter = {player.x, player.y};
    float distance = Vector2Distance(sourceCenter, playerCenter);
    float radius = corruptionAttackRadius * tileSize;
    
    if(distance <= radius) {
        
        corruptionAttacktimer += dt;
        if(corruptionAttacktimer >= corruptionAttackInterval) {
            player.health -= 5;
            corruptionAttacktimer -= corruptionAttackInterval;
            TraceLog(LOG_INFO, "Haww player got attacked");
            if(player.health < 0 ) {
                player.health = 0;
            }
        }
    } else {
        corruptionAttacktimer = 0.0f;
    }
}

void World::AttackCorruptionSource(Player& player) {
    Corruption& corruption = corruptionTiles[corruptionSourceY][corruptionSourceX];
    if(corruptionActive && player.health > 0 && corruption == Corruption::SOURCE) { 
        Vector2 sourceCenter = {((corruptionSourceX + 0.5f)*tileSize), ((corruptionSourceY + 0.5f)  *tileSize)};
        Vector2 playerCenter = {player.x, player.y};
        float distance = Vector2Distance(sourceCenter, playerCenter);
        if(distance < tileSize * 2) {
            corruptionSourceHealth--;
            TraceLog(LOG_INFO, "Source attacked! HP: %d/6", corruptionSourceHealth);
            if(corruptionSourceHealth <= 0) {
                corruption = Corruption::CORRUPTED;
                corruptionActive = false;
                corruptionSourceHealth = 0;
            }
        }
    }
}