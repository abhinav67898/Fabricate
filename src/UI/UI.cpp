#include <raylib.h>
#include "../Types.h"
#include "../World.h"

int panelWidth = 300;
int panelHeight = 140;
int margin = 10;
int padding = 10;
int spacing = 30;

void World::DrawMachineInfo(Machines selectedMachine, const playerInventory& inventory) {
    int panelX = GetScreenWidth() - panelWidth - margin;
    int panelY = margin;

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, Fade(BLACK, 0.75f));
    DrawText(TextFormat("Selected Machine: %s", getMachineName(selectedMachine)), panelX + padding, panelY + padding, 20, WHITE);
    DrawText(TextFormat("Iron Required: %i", getMachineCost(selectedMachine)),panelX + padding , panelY + padding + spacing, 20, WHITE);
    DrawText(TextFormat("Iron Available: %i", inventory.iron),panelX + padding , panelY + padding + spacing*2, 20, WHITE); 
    DrawText(TextFormat("%s", inventory.iron >= getMachineCost(selectedMachine)? "AFFORDABLE" : "CANNOT AFFORD"),panelX + padding , panelY + padding + spacing*3, 20, WHITE);
}


void World::drawStorageUI(int mouseTileX, int mouseTileY) {
    if(!isValidtile(mouseTileX, mouseTileY)) {
        return;
    }

    MachineData& machine = machinesTiles[mouseTileY][mouseTileX];

    if(machine.type != Machines::STORAGE) {
        return;
    }

    StorageData& storage = machine.storage;
    
    DrawRectangle(10, 160, 220, 160, DARKGRAY);
    DrawText("Basic Storage", 15, 165, 20, WHITE);
    DrawText(TextFormat("Iron: %i", storage.iron), 15, 185, 20, WHITE);
    DrawText(TextFormat("Copper: %i", storage.copper), 15, 205, 20, WHITE);
    DrawText(TextFormat("Coal: %i", storage.coal), 15, 225, 20, WHITE);
    DrawText(TextFormat("Iron Ingots: %i", storage.ironIngot), 15, 245, 20, WHITE);
    DrawText(TextFormat("Capacity: %i / %i", getStorageCount(storage), storage.capacity), 15, 265, 20, WHITE);
}

void World::drawProcessorUI(int x, int y) {
    int panelX = 10;
    int panelY = 190;
    if(!isValidtile(x,y)) {
        return;
    }
    MachineData& machine = machinesTiles[y][x];
    if(machine.type != Machines::SMELTER && machine.type != Machines::CASTER) {
        return;
    }

    DrawRectangle(10, 220, 280, 160, DARKGRAY);
    const char* statusText;
    Color statusColor;
    bool isSmelter = machine.type == Machines::SMELTER;

    DrawText(TextFormat("%s",(isSmelter ? "SMELTER" : "CASTER")), panelX + padding, panelY + padding, 20, WHITE);
    DrawText(TextFormat("INPUT: %s", (isSmelter ? "IRON ORE" : "MOLTEN IRON")), panelX + padding, panelY + padding + spacing, 16, GRAY);
    DrawText(TextFormat("%i / %i", machine.processor.input, machine.processor.capacityInput), panelX + padding, panelY + padding + spacing*2, 20, WHITE);
    DrawText(TextFormat("OUTPUT: %s", (isSmelter ? "MOLTEN IRON" : "IRON INGOTS")), panelX + padding, panelY + padding + spacing*3, 16, GRAY);
    DrawText(TextFormat("%i / %i", machine.processor.output, machine.processor.capacityOutput), panelX + padding, panelY + padding + spacing*4, 20, WHITE);

    float processingtime = isSmelter ? 3.0f : 2.0f;
    float progress = machine.timer / processingtime;
    int barX = panelX + padding;
    int barY = panelY + padding + spacing*6;
    int barWidth = 200;
    int barHeight = 12;
    DrawRectangle(barX, barY, barWidth, barHeight, GRAY);
    DrawRectangle(barX, barY, (int)(barWidth*progress), barHeight, ORANGE);

    if(machine.processor.input <=0) {
        statusText = "Input is Empty";
        statusColor = RED;
    } else if (machine.processor.output >= machine.processor.capacityOutput) {
        statusText = "Output is FUll";
        statusColor = GREEN;
    } else {
        statusText = "Processing";
        statusColor = YELLOW;
    }
    DrawRectangle(barX, barY, barWidth, barHeight, GRAY);
    DrawRectangle(barX, barY, (int)(barWidth*progress), barHeight, GREEN);
    DrawText(statusText, barX, barY + 18, 16, statusColor);
    DrawText(TextFormat("Cycle Duration: %s", isSmelter ? "3s" : "2s"), barX, barY + spacing, 12, GRAY);
}