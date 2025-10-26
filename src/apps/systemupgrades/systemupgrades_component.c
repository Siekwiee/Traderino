#include "systemupgrades_component.h"
#include <stdio.h>

void SystemUpgrades_Component_Init(void *component, GameContext *ctx) {
    SystemUpgradesData *data = (SystemUpgradesData *)component;
    data->upgradeCount = 0;
    data->totalSpent = 0.0f;
    
    // Initialize tier 1 upgrades
    data->upgrades[data->upgradeCount++] = (Upgrade){
        .name = "Lower Trading Fees",
        .description = "Reduce fees by 50%",
        .cost = 500.0f,
        .purchased = false,
        .tier = 1
    };
    
    data->upgrades[data->upgradeCount++] = (Upgrade){
        .name = "Faster Orders",
        .description = "Execute orders faster",
        .cost = 750.0f,
        .purchased = false,
        .tier = 1
    };
    
    // Initialize tier 2 upgrades
    data->upgrades[data->upgradeCount++] = (Upgrade){
        .name = "New Exchange",
        .description = "Access more volatile stocks",
        .cost = 2000.0f,
        .purchased = false,
        .tier = 2
    };
    
    data->upgrades[data->upgradeCount++] = (Upgrade){
        .name = "Technical Analysis",
        .description = "Add moving average indicator",
        .cost = 1500.0f,
        .purchased = false,
        .tier = 2
    };
    
    printf("SystemUpgrades Component Logic: Initialized\n");
}

void SystemUpgrades_Component_Update(void *component, GameContext *ctx, float dt) {
    SystemUpgradesData *data = (SystemUpgradesData *)component;
    // Logic for checking if player can afford upgrades
}

void SystemUpgrades_Component_Destroy(void *component) {
    printf("SystemUpgrades Component Logic: Destroyed\n");
}
