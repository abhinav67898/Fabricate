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