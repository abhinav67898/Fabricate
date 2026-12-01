#pragma once

#include "../Player/Player.h"
#include "../World.h"
#include "../Types.h"

void HandleInput(
    Player& player,
    World& world,
    Machines& selectedMachine,
    Direction& selectedDirection,
    playerInventory& inventory,
    int mouseTileX,
    int mouseTileY
);