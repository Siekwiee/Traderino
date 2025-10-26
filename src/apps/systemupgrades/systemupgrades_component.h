#ifndef SYSTEMUPGRADES_COMPONENT_H
#define SYSTEMUPGRADES_COMPONENT_H

#include "../../common.h"

typedef struct {
    const char *name;
    const char *description;
    float cost;
    bool purchased;
    int tier;
} Upgrade;

typedef struct {
    Upgrade upgrades[16];
    int upgradeCount;
    float totalSpent;
} SystemUpgradesData;

void SystemUpgrades_Component_Init(void *component, GameContext *ctx);
void SystemUpgrades_Component_Update(void *component, GameContext *ctx, float dt);
void SystemUpgrades_Component_Destroy(void *component);

#endif // SYSTEMUPGRADES_COMPONENT_H
