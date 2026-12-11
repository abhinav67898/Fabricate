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
    if(!isProcessor(machine.type)) {
        return;
    }
    Recipe recipe = getRecipe(machine.type);
    
    int panelWidth = 300;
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

    int activeInputs = 0;
    for(int j = 0; j < 2; j++) {
        if(machine.processor.inputs[j].type != Items::NONE) {
            activeInputs++;
        }
    }
    int panelHeight = 265 + (activeInputs - 1)*(36 + 6);
    
    int rowX = panelX + padding;
    int rowY = panelY + padding + spacing*5;
    int rowWidth = panelWidth - padding*2;
    
    
    DrawRectangle(panelX, panelY, panelWidth, panelHeight, UITheme::PANEL_BACKGROUND);
    DrawRectangle(panelX, panelY, panelWidth, accentThickness, UITheme::ACCENT);
    
    //TopText - Manufacturing Machine
    DrawText("MANUFACTURING MACHINE", panelX + padding, panelY + padding, 12, UITheme::TEXT_SECONDARY);
    
    //Machine Name
    DrawText(TextFormat("%s", getMachineName(machine.type)), panelX + padding, panelY + padding + spacing, 20, UITheme::TEXT_PRIMARY);
    
    //Draw Line
    DrawLine(panelX + padding, panelY + padding + spacing * 3, panelX + panelWidth - padding, panelY + padding + spacing * 3, UITheme::BORDER);
    
    //Input Resources - text
    DrawText("INPUT RESOURCES", panelX + padding, panelY + padding + spacing * 4, 10, UITheme::TEXT_SECONDARY);
    
    for(int i = 0; i < 2; i++) {
        const ResourceSlot& input = machine.processor.inputs[i];
        
        if(input.type == Items::NONE) {
            continue;
        }
        //Slot Inputs
        DrawRectangle(rowX, rowY, rowWidth, resourceSlotHeight, UITheme::SLOT_BACKGROUND); //Draw Slot
        Texture2D textureInput = itemTextures[static_cast<int>(input.type)]; //Load Texture
        float scaleInput = (float)resourceSpriteSize / textureInput.width; // Define Scale
        Vector2 positionInputTexture = {(float)(rowX + 6), (float)(rowY + 6)}; // Define Position
        DrawTextureEx(textureInput, positionInputTexture, 0.0f, scaleInput, WHITE); //Draw Texture
        DrawText(TextFormat("%s", getItemName(input.type)), rowX + 38, rowY + 11, 12, WHITE); // Display Item Name
        const char* inputText = TextFormat("%i / %i", input.amount, input.capacity); // Progress?
        DrawText(inputText, panelX - MeasureText(inputText, 12) + panelWidth - padding*2 - margin - 6, rowY + 12, 12, WHITE); // Draw Progress ig
        
        rowY+= resourceSlotHeight + slotGap;
    }
    
    const ResourceSlot& output = machine.processor.output;
    //Slot Output
    DrawText("OUTPUT RESOURCES", panelX + padding, rowY + 6, 10, UITheme::TEXT_SECONDARY);
    rowY += 22;
    DrawRectangle(rowX, rowY, rowWidth, resourceSlotHeight, UITheme::SLOT_BACKGROUND);
    Texture2D textureOutput = itemTextures[static_cast<int>(machine.processor.output.type)];
    float scaleOutput = (float)resourceSpriteSize / textureOutput.width; 
    Vector2 positionOutputTexture = {(float)(rowX + 6), (float)(rowY + 6)};
    DrawTextureEx(textureOutput, positionOutputTexture, 0.0f, scaleOutput, WHITE);
    DrawText(TextFormat("%s", getItemName(machine.processor.output.type)), rowX + 38 , rowY + 11, 12, WHITE);
    const char* outputText = TextFormat("%i / %i", output.amount, output.capacity); // Progress?
    DrawText(outputText, panelX - MeasureText(outputText, 12) + panelWidth - padding*2 - margin - 6, rowY + 12, 12, WHITE);
    rowY+= resourceSlotHeight + slotGap;
    
    DrawLine(panelX + padding, rowY + 8, panelX + panelWidth - padding, rowY + 8, UITheme::BORDER);
    
    DrawText("Production Process", panelX + padding, rowY + 16, 10, UITheme::TEXT_SECONDARY);
    int barWidth = panelWidth - padding * 2;
    float progress = (float) machine.timer / recipe.processingTime;
    DrawRectangle(panelX + padding, rowY + 32, barWidth, progressBarHeight, UITheme::SLOT_BACKGROUND);
    DrawRectangle(panelX + padding, rowY + 32, barWidth * progress, progressBarHeight, UITheme::ACCENT);
    bool isProcessing = machine.processor.inputs[0].amount > 0 && machine.processor.output.amount + 1 < machine.processor.output.capacity;
    DrawText(isProcessing ? "PROCESSING" : "IDLE", panelX + padding, rowY + 44, 10, isProcessing ? UITheme::SUCCESS : UITheme::ERROR);
    const char* timerDisplayText = TextFormat("%.1fs / %.1fs", machine.timer, recipe.processingTime);
    DrawText(timerDisplayText, panelX + panelWidth - MeasureText(timerDisplayText, 10) - padding, rowY + 44, 10, UITheme::TEXT_SECONDARY);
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

void World::DrawInventoryUI(const playerInventory& inventory) {
    int columns = 10;
    int rows = 2;
    int slotSize = 44;
    int padding = 20;
    int slotGap = 4;
    int innerPanelPadding = 6;
    int itemSpriteSize = 24;

    int panelWidth = columns * slotSize + (columns - 1) * slotGap + innerPanelPadding*2;
    int panelHeight = rows * slotSize + (rows - 1) * slotGap + innerPanelPadding*2;
    int panelX = GetScreenWidth()/2 - panelWidth/2;
    int panelY = GetScreenHeight() - panelHeight - padding;

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, UITheme::PANEL_BACKGROUND);
    Vector2 mousePosition = GetMousePosition();

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < columns; j++) {
            int slotX = panelX + j * slotSize + j * slotGap + innerPanelPadding;
            int slotY = panelY + i * slotSize + i * slotGap + innerPanelPadding;
            
            Rectangle slotRec = {(float)slotX, (float)slotY, (float)slotSize, (float)slotSize};
            bool isHovered = CheckCollisionPointRec(mousePosition, slotRec);
            
            DrawRectangle(slotX, slotY, slotSize, slotSize, isHovered ? UITheme::HOVER : UITheme::SLOT_BACKGROUND);
            DrawRectangleLines(slotX, slotY, slotSize, slotSize, isHovered ? UITheme::ACCENT : UITheme::BORDER);
            
            int itemIndex = i * columns + j + 1;
            if(itemIndex > 0 && itemIndex < static_cast<int>(Items::COUNT)) {
                Texture2D texture = itemTextures[itemIndex];
                if(texture.id > 0 && texture.width > 0) {
                    int itemQuantity = inventory.quantities[itemIndex];
                    int horizontalOffset = (slotSize - itemSpriteSize) / 2;
                    int verticalOffset = (slotSize - itemSpriteSize) / 4;
                    float scale = (float)itemSpriteSize / texture.width;
                    Vector2 position = {(float)(slotX + horizontalOffset), (float)(slotY + verticalOffset)};
                    DrawTextureEx(texture, position, 0.0f, scale, WHITE);
                    const char* quantityText = TextFormat("%i", itemQuantity);
                    int textWidth = MeasureText(quantityText, 12);
                    DrawText(quantityText, slotX + (slotSize - textWidth)/2, slotY + 29, 12, UITheme::TEXT_PRIMARY);
                }
            }
        }
    }
}