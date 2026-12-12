#include <raylib.h>
#include "World.h"
#include "Types.h"
#include <raymath.h>
#include <vector>
#include <algorithm>

void World::UpdateCorruption(float dt) {
    if(corruptionSources.empty()) {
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
        Vector2 playerCenter = {player.x + 24.0f, player.y + 24.0f};
        float distance = Vector2Distance(sourceCenter, playerCenter);
        float radius = corruptionAttackRadius * tileSize;
        
        if(distance <= radius) {
            
            source.attackTimer += dt;
            if(source.attackTimer >= corruptionAttackInterval) {
                player.health -= 5;
                source.attackTimer -= corruptionAttackInterval;
                TraceLog(LOG_INFO, "Haww player got attacked");
                if(player.health <= 0 ) {
                    player.health = 0;
                    break;
                }
            }
        } else {
            source.attackTimer = 0.0f;
        }
    }
}

void World::AttackCorruptionSource(Player& player) {
    if(player.health <= 0) {
        return;
    }

    int nearestIndex = -1;
    float nearestDistance = tileSize * 2.0f;

    Vector2 playerCenter = {player.x, player.y};

    // Find the nearest source
    for(int i = 0; i < static_cast<int>(corruptionSources.size()); i++) {
        CorruptionSourceData& source = corruptionSources[i];

        Vector2 sourceCenter = {
            (source.x + 0.5f) * tileSize,
            (source.y + 0.5f) * tileSize
        };

        float distance = Vector2Distance(sourceCenter, playerCenter);

        if(distance <= nearestDistance) {
            nearestDistance = distance;
            nearestIndex = i;
        }
    }

    // No source within attack range
    if(nearestIndex == -1) {
        return;
    }

    // Attack the selected source
    CorruptionSourceData& target = corruptionSources[nearestIndex];

    target.health--;

    TraceLog(LOG_INFO, "Source attacked! HP: %d/6", target.health);

    // Destroy the source
    if(target.health <= 0) {
        corruptionTiles[target.y][target.x] = Corruption::CORRUPTED;

        corruptionSources.erase(
            corruptionSources.begin() + nearestIndex
        );

        TraceLog(LOG_INFO, "Corruption source destroyed!");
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

float World::GetCorruptionPercentage() {
    int counter = 0;
    for(int x = 0; x < width; x++) {
        for(int y = 0; y < height; y++) {
            if(corruptionTiles[y][x] != Corruption::NONE) {
                counter++;
            }
        }
    }
    return(static_cast<float>(counter) / (width*height)) * 100.0f;
}