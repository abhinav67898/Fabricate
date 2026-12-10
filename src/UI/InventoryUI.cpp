#include <raylib.h>
#include "../Types.h"
#include "../World.h"
#include "UITheme.h"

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
                DrawText(quantityText, slotX + (slotSize - textWidth)/2, slotY + 29, 12, UITheme::TEXT_PRIMARY);
            }
        }
    }
}