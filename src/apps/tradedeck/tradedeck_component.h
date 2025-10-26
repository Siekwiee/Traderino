#ifndef TRADEDECK_COMPONENT_H
#define TRADEDECK_COMPONENT_H

#include "../../common.h"

typedef struct {
    float entryPrice;
    float currentPrice;
    float quantity;
    bool isLong;
    float stopLoss;
    float takeProfit;
} Position;

typedef struct {
    Position positions[32];
    int positionCount;
    float cash;
    float totalPortfolioValue;
} TradeDeckData;

void TradeDeck_Component_Init(void *component, GameContext *ctx);
void TradeDeck_Component_Update(void *component, GameContext *ctx, float dt);
void TradeDeck_Component_Destroy(void *component);

#endif // TRADEDECK_COMPONENT_H
