#pragma once

struct playerInventory {
    int iron = 0;
    int copper = 0;
    int coal = 0;
    int ironIngots = 0;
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
    STORAGE,
    SMELTER,
    CASTER
};

struct ProcessorData {
    int input = 0;
    int capacityInput = 100;
    
    int output = 0;
    int capacityOutput = 100;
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
    COAL,
    MOLTEN_IRON,
    IRON_INGOT
};

struct ItemData {
    Items type = Items::NONE;
    float progress = 0.0f;
};

struct StorageData {
    int copper = 0;
    int iron = 0;
    int coal = 0;
    int ironIngot = 0;
    int capacity = 100;
};

struct MachineData {
    Machines type = Machines::NONE;
    float timer = 0.0f;
    int storedResources = 0;
    Direction direction = Direction::RIGHT;

    ItemData item;
    StorageData storage;
    ProcessorData processor;
};
