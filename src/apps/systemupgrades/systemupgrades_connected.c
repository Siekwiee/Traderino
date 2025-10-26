#include "systemupgrades_connected.h"

void SystemUpgrades_Connected_Render(void *component, GameContext *ctx, AppWindow *window) {
    SystemUpgradesData *data = (SystemUpgradesData *)component;
    
    Color textColor = {220, 220, 220, 255};
    Color headerColor = {0, 150, 200, 255};
    Color tier1Color = {100, 200, 100, 255};
    Color tier2Color = {200, 150, 50, 255};
    Color purchasedColor = {100, 100, 100, 255};
    
    float ts = (ctx && ctx->textScale > 0.1f) ? ctx->textScale : 1.0f;
    int fs18 = (int)(18 * ts);
    int fs12 = (int)(12 * ts);
    int fs10 = (int)(10 * ts);

    // Title
    DrawText("SYSTEM UPGRADES", (int)(window->bounds.x + 10), (int)(window->bounds.y + 30), fs18, headerColor);
    
    // Total Spent
    char spentStr[64];
    sprintf(spentStr, "Total Spent: $%.2f", data->totalSpent);
    DrawText(spentStr, (int)(window->bounds.x + 10), (int)(window->bounds.y + 55), fs12, textColor);
    
    // Upgrade list
    float y = window->bounds.y + 85;
    int tier = 1;
    
    for (int i = 0; i < data->upgradeCount; i++) {
        Upgrade *upg = &data->upgrades[i];
        
        // Tier header
        if (upg->tier != tier) {
            tier = upg->tier;
            char tierStr[32];
            sprintf(tierStr, "--- TIER %d ---", tier);
            DrawText(tierStr, (int)(window->bounds.x + 10), (int)y, fs12, headerColor);
            y += 25 * ts;
        }
        
        Color tierColor = tier == 1 ? tier1Color : tier2Color;
        Color displayColor = upg->purchased ? purchasedColor : tierColor;
        
        // Upgrade name and cost
        char upgStr[128];
        const char *status = upg->purchased ? "[OWNED]" : "[BUY]";
        sprintf(upgStr, "%s - $%.0f %s", upg->name, upg->cost, status);
        
        DrawText(upgStr, (int)(window->bounds.x + 20), (int)y, fs12, displayColor);
        y += 18 * ts;
        
        // Description
        DrawText(upg->description, (int)(window->bounds.x + 30), (int)y, fs10, (Color){150, 150, 150, 255});
        y += 20 * ts;
    }
}
