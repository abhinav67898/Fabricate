#include <raylib.h>
#include "World.h"
#include "Types.h"
#include <raymath.h>
#include <vector>
#include <algorithm>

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
    if(player.health <= 0) {
        return;
    }
    for(CorruptionSourceData& source: corruptionSources) {
        Vector2 sourceCenter = {((source.x + 0.5f)*tileSize), ((source.y + 0.5f)*tileSize)};
        Vector2 playerCenter = {player.x, player.y};
        float distance = Vector2Distance(sourceCenter, playerCenter);
        float radius = corruptionAttackRadius * tileSize;
        
        if(distance <= radius) {
            
            source.attackTimer += dt;
            if(source.attackTimer >= corruptionAttackInterval) {
                player.health -= 5;
                source.attackTimer -= corruptionAttackInterval;
                TraceLog(LOG_INFO, "Haww player got attacked");
                if(player.health < 0 ) {
                    player.health = 0;
                }
            }
        } else {
            source.attackTimer = 0.0f;
        }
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

bool World::SpawnCorruptionSource() {
    for(int i = 0; i < 100; i++) {
        int x = GetRandomValue(0, width - 1);
        int y = GetRandomValue(0, height - 1);
        if(tiles[y][x] != Terrain::WATER && corruptionTiles[y][x] != Corruption::SOURCE && machinesTiles[y][x].type == Machines::NONE) {
            CorruptionSourceData source;
            source.x = x;
            source.y = y;
            corruptionSources.push_back(source);
            corruptionTiles[y][x] = Corruption::SOURCE;
            return true;
        }
    }
    return false;
}

void World::UpdateCorruptionSpawning(float dt) {
    int activeSourceCount = static_cast<int>(corruptionSources.size());
    float dynamicSpawningInterval = std::max(corruptionMinSpawnInterval, corruptionBaseSpawnInterval/ (1.0f + 0.25f * std::max(0, activeSourceCount -1)));

    corruptionSpawnTimer += dt;

    if(corruptionSpawnTimer >= dynamicSpawningInterval) {
        corruptionSpawnTimer -= dynamicSpawningInterval;
        if(SpawnCorruptionSource()) {
            TraceLog(LOG_INFO, "New Source Spawned!!!");
        }
    }
}