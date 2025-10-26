#ifndef MARKETWATCH_COMPONENT_H
#define MARKETWATCH_COMPONENT_H

#include "../../common.h"

typedef struct {
    float price;
    float priceHistory[60];
    int historyCount;
    float change;
    float changePercent;
} MarketWatchData;

void MarketWatch_Component_Init(void *component, GameContext *ctx);
void MarketWatch_Component_Update(void *component, GameContext *ctx, float dt);
void MarketWatch_Component_Destroy(void *component);

#endif // MARKETWATCH_COMPONENT_H
