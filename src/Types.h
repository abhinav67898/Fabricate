#pragma once


enum class Terrain {
    GRASS, 
    WATER,
    IRON,
    COPPER,
    COAL,
    CORRUPTION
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
    ASSEMBLER,
    SPLITTER,
    COUNT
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
    MECHANICAL_UNIT,
    COUNT
};

enum class Corruption {
    NONE,
    CORRUPTED,
    SOURCE
};

struct CorruptionSourceData {
    int x = 0;
    int y = 0;
    int health = 10;
    float attackTimer = 0.0f;
};

struct SplitterData {
    Items item = Items::NONE;
    int nextOutput = 0;
};

struct playerInventory {
    int quantities[static_cast<int>(Items::COUNT)] = {};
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
    int quantities[static_cast<int>(Items::COUNT)] = {};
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
    SplitterData splitter;
};