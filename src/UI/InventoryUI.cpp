#include <raylib.h>
#include "../Types.h"
#include "../World.h"

void World::DrawInventoryUI(const playerInventory& inventory) {
    int columns = 10;
    int rows = 2;
    int slotSize = 44;
    int padding = 20;
    int slotGap = 4;
    int innerPanelPadding = 6;
    int itemSpriteSize = 24;
    int borderThickness = 1;

    int panelWidth = columns * slotSize + (columns - 1) * slotGap + innerPanelPadding*2;
    int panelHeight = rows * slotSize + (rows - 1) * slotGap + innerPanelPadding*2;
    int panelX = GetScreenWidth()/2 - panelWidth/2;
    int panelY = GetScreenHeight() - panelHeight - padding;

    Color panelColor = {28, 32, 37, 255};
    Color slotBackground = {42, 48, 56, 255};
    Color slotBorder = {65, 74, 85, 255};
    Color textColor = {228, 231, 235, 255};
    Color hoveredBackground = {57 , 67, 79, 255};
    Color hoveredBorder = {230, 162, 60, 255};

    DrawRectangle(panelX, panelY, panelWidth, panelHeight, panelColor);
    Vector2 mousePosition = GetMousePosition();

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < columns; j++) {
            int slotX = panelX + j * slotSize + j * slotGap + innerPanelPadding;
            int slotY = panelY + i * slotSize + i * slotGap + innerPanelPadding;
            
            Rectangle slotRec = {(float)slotX, (float)slotY, (float)slotSize, (float)slotSize};
            bool isHovered = CheckCollisionPointRec(mousePosition, slotRec);
            
            DrawRectangle(slotX, slotY, slotSize, slotSize, isHovered ? hoveredBackground : slotBackground);
            DrawRectangleLines(slotX, slotY, slotSize, slotSize, isHovered ? hoveredBorder : slotBorder);
            
            int itemIndex = i * columns + j + 1;
            Texture2D texture = itemTextures[itemIndex];
            if(itemIndex > 0 && itemIndex < static_cast<int>(Items::COUNT) && texture.id > 0 && texture.width > 0) {
                int itemQuantity = inventory.quantities[itemIndex];
                int horizontalOffset = (slotSize - itemSpriteSize) / 2;
                int verticalOffset = (slotSize - itemSpriteSize) / 4;
                float scale = (float)itemSpriteSize / texture.width;
                Vector2 position = {(float)(slotX + horizontalOffset), (float)(slotY + verticalOffset)};
                DrawTextureEx(texture, position, 0.0f, scale, WHITE);
                const char* quantityText = TextFormat("%i", itemQuantity);
                int textWidth = MeasureText(quantityText, 12);
                DrawText(quantityText, slotX + (slotSize - textWidth)/2, slotY + 29, 12, textColor);
            }
        }
    }
}