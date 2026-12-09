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
    CASTER,
    ROLLING_MILL,
    STAMPING_PRESS,
    LATHE,
    GEAR_HOBBER,
    ASSEMBLER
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
    IRON_INGOT,
    IRON_PLATE,
    IRON_DISK,
    IRON_SHAFT,
    GEAR_WHEEL,
    MECHANICAL_UNIT
};

struct ResourceSlot {
    Items type = Items::NONE;
    int amount = 0;
    int capacity = 100;
};

struct ProcessorData {
    ResourceSlot inputs[2];
    ResourceSlot output;
};

struct RecipeIngredient {
    Items type = Items::NONE;
    int amount = 0;
};

struct Recipe {
    RecipeIngredient inputs[2];
    RecipeIngredient output;
    float processingTime = 0.0f;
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
