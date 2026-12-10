#include <raylib.h>
#include "../Types.h"
#include "../World.h"
#include "UITheme.h"

int panelWidth = 300;
int panelHeight = 140;
int margin = 10;
int padding = 10;
int spacing = 30;

void World::drawStorageUI(int mouseTileX, int mouseTileY) {
    if(!isValidtile(mouseTileX, mouseTileY)) {
        return;
    }
    MachineData& machine = machinesTiles[mouseTileY][mouseTileX];
    if(machine.type != Machines::STORAGE) {
        return;
    }
    StorageData& storage = machine.storage;

    int panelWidth = 268;
    int panelHeight = 240;
    int margin = 16;
    int padding = 14;
    int columns = 5;
    int rows = 2;
    int slotSize = 44;
    int slotGap = 4;
    int spriteSize = 24;
    int progressBarHeight = 6; 
    int accentThickness = 3;
    int spacing = 16;

    int panelX = margin;
    int panelY = margin;

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, UITheme::PANEL_BACKGROUND);
    DrawRectangle(panelX, panelY, panelWidth, accentThickness, UITheme::ACCENT);
    DrawText("SELECTED MACHINE", panelX + padding, panelY + padding, 12, UITheme::TEXT_SECONDARY);
    DrawText("Basic Storage", panelX + padding, panelY + padding + spacing, 20, UITheme::TEXT_PRIMARY);

    DrawLine(panelX + padding, panelY + padding + spacing * 3, panelX + panelWidth - padding, panelY + padding + spacing * 3, UITheme::BORDER);

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < columns; j++) {
            int slotX = panelX + padding + slotGap * j + j * slotSize ;
            int slotY = panelY + padding + slotGap * i + i * slotSize + spacing * 4;

            DrawRectangle(slotX, slotY, slotSize, slotSize, UITheme::SLOT_BACKGROUND);
            DrawRectangleLines(slotX, slotY, slotSize, slotSize, UITheme::BORDER);

            int itemIndex = i * columns + j + 1;
            Texture2D texture = itemTextures[itemIndex];
            if(itemIndex > 0 && itemIndex < static_cast<int>(Items::COUNT) && texture.id > 0 && texture.width > 0) {
                int itemQuantity = storage.quantities[itemIndex];
                int horizontalOffset = (slotSize - spriteSize) / 2;
                int verticalOffset = (slotSize - spriteSize) / 4;
                float scale = (float)spriteSize / texture.width;
                Vector2 position = {(float)(slotX + horizontalOffset), (float)(slotY + verticalOffset)};
                DrawTextureEx(texture, position, 0.0f, scale, WHITE);
                const char* quantityText = TextFormat("%i", itemQuantity);
                int textWidth = MeasureText(quantityText, 12);
                DrawText(quantityText, slotX + (slotSize - textWidth)/2, slotY + 29, 12, UITheme::TEXT_PRIMARY);
            }
        }
    }
    DrawText("Storage capacity", panelX + padding, panelY + slotSize * 2 + spacing * 6, 12, UITheme::TEXT_SECONDARY); 
    const char* capacityDisplayText = TextFormat("%i / %i", getStorageCount(storage), storage.capacity);
    int capacityDisplayText_measurement = MeasureText(capacityDisplayText, 12);
    DrawText(capacityDisplayText, panelX + panelWidth - padding - capacityDisplayText_measurement, panelY + slotSize * 2 + spacing * 6, 12, UITheme::TEXT_PRIMARY); 

    int barWidth = panelWidth - padding * 2;
    float progress = (float)getStorageCount(storage) / storage.capacity;
    DrawRectangle(panelX + padding, panelY + slotSize *2 + spacing * 7, barWidth, progressBarHeight, UITheme::SLOT_BACKGROUND);
    DrawRectangle(panelX + padding, panelY + slotSize *2 + spacing * 7, barWidth * progress, progressBarHeight, UITheme::ACCENT);

    DrawText("Press E to collect Resources", panelWidth / 4, panelY + slotSize *2 + spacing*8, 12, UITheme::TEXT_SECONDARY);
}

void World::drawProcessorUI(int x, int y) {
    if(!isValidtile(x,y)) {
        return;
    }
    MachineData& machine = machinesTiles[y][x];
    if(machine.type != Machines::SMELTER && machine.type != Machines::CASTER) {
        return;
    }
    if(!isProcessor(machine.type)) {
        return;
    }
    Recipe recipe = getRecipe(machine.type);

    int panelWidth = 300;
    int panelHeight = 300;
    int margin = 16;
    int padding = 14;
    int accentThickness = 3;
    int resourceSlotHeight = 36;
    int resourceSpriteSize = 24;
    int slotGap = 6;
    int progressBarHeight = 6;
    int machineTitleFontSize = 20;
    int resourceNameFontSize = 14;
    int secondaryTextFontSize = 12;
    int interUIspacing = 8;
    int spacing = 16;

    int panelX = GetScreenWidth() - panelWidth - margin;
    int panelY =  154 + margin + interUIspacing;

    Texture2D texture = itemTextures[static_cast<int>(machine.processor.inputs[0].type)];

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, UITheme::PANEL_BACKGROUND);
    DrawRectangle(panelX, panelY, panelWidth, accentThickness, UITheme::ACCENT);

    DrawText("MANUFACTURING MACHINE", panelX + padding, panelY + padding, 12, UITheme::TEXT_SECONDARY);
    DrawText(TextFormat("%s", getMachineName(machine.type)), panelX + padding, panelY + padding + spacing, 20, UITheme::TEXT_PRIMARY);

    DrawLine(panelX + padding, panelY + padding + spacing * 3, panelX + panelWidth - padding, panelY + padding + spacing * 3, UITheme::BORDER);

    DrawText("INPUT RESOURCES", panelX + padding, panelY + padding + spacing * 4, 10, UITheme::TEXT_SECONDARY);

    DrawRectangle(panelX + padding, panelY + padding + spacing * 5, panelWidth - padding * 2, resourceSlotHeight, UITheme::SLOT_BACKGROUND);
    Vector2 positionTexture = {
        (float)(panelX + padding),
        (float)(panelY + padding + spacing * 5)
    };
    float scale = (float)resourceSpriteSize / texture.width; 
    DrawTextureEx(texture, positionTexture, 0.0f, scale, WHITE);
    DrawText(TextFormat("%s", getItemName(machine.processor.inputs[0].type)), panelX + padding + resourceSpriteSize, panelY + padding + spacing * 5, 12, WHITE);
    DrawText(TextFormat("%s", getItemName(machine.processor.inputs[0].type)), panelX - padding - MeasureText("DIh", 12), panelY + padding + spacing * 5, 12, WHITE);
    
    
}

void World::DrawMachineInfo(Machines selectedMachine, const playerInventory& inventory) {
    int panelWidth = 264;
    int panelHeight = 154;
    int margin = 16;
    int padding = 14;
    int accentThickness = 3;
    int spacing = 16;

    int panelX = GetScreenWidth() - panelWidth - margin;
    int panelY = margin;

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, UITheme::PANEL_BACKGROUND);
    DrawRectangle(panelX, panelY, panelWidth, accentThickness, UITheme::ACCENT);
    DrawText("SELECTED MACHINE", panelX + padding, panelY + padding, 12, UITheme::TEXT_SECONDARY);
    DrawText(TextFormat("%s", getMachineName(selectedMachine)), panelX + padding, panelY + padding + spacing, 20, UITheme::TEXT_PRIMARY);

    DrawLine(panelX + padding, panelY + padding + spacing * 3, panelX + panelWidth - padding, panelY + padding + spacing * 3, UITheme::BORDER);

    DrawText("Construction Cost", panelX + padding, panelY + padding + spacing * 4, 12, UITheme::TEXT_SECONDARY);
    const char* constructionCost = TextFormat("%i Iron", getMachineCost(selectedMachine));
    int textWidth = MeasureText(constructionCost, 12);
    DrawText(TextFormat("%s", constructionCost), panelX + panelWidth - padding - textWidth, panelY + padding + spacing * 4, 12, UITheme::TEXT_PRIMARY);
    
    DrawText("Available", panelX + padding, panelY + padding + spacing * 5, 12, UITheme::TEXT_SECONDARY);
    int availableIron = inventory.quantities[static_cast<int>(Items::IRON)];
    const char* availableItems = TextFormat("%i Iron", availableIron);
    int textWidth01 = MeasureText(availableItems, 12);
    DrawText(TextFormat("%s", availableItems), panelX + panelWidth - padding - textWidth01, panelY + padding + spacing * 5, 12, UITheme::TEXT_PRIMARY);

    bool affordable = availableIron >= getMachineCost(selectedMachine);

    Color statusBackground = affordable ? Color{38, 60, 49, 255} : Color{64, 40, 43, 255};
    Color statusColor = affordable ? UITheme::SUCCESS : UITheme::ERROR;
    DrawRectangle(panelX + padding, panelY + padding + spacing * 6, panelWidth - padding * 2, 24, statusBackground);
    const char* statusText = affordable ? "AFFORDABLE" : "CANNOT AFFORD";
    int statusTextWidth = MeasureText(statusText, 12);

    DrawText(statusText, panelX + (panelWidth - statusTextWidth) /2, panelY + padding + spacing * 6 + 6, 12, statusColor);
}