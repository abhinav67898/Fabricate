#pragma once

struct playerInventory {
    int iron = 0;
    int copper = 0;
    int coal = 0;
};

enum class Terrain {
    GRASS, 
    WATER,
    IRON,
    COPPER,
    COAL
};

enum class Machines {
    NONE,
    DRILL,
    CONVEYOR,
    STORAGE
};

enum class Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

enum class Items {
    NONE,
    IRON,
    COPPER,
    COAL
};

struct ItemData {
    Items type = Items::NONE;
    float progress = 0.0f;
};

struct StorageData {
    int copper = 0;
    int iron = 0;
    int coal = 0;
    int capacity = 100;
};

struct MachineData {
    Machines type = Machines::NONE;
    float timer = 0.0f;
    int storedResources = 0;
    Direction direction = Direction::RIGHT;

    ItemData item;
    StorageData storage;
};
