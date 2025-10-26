#include "tradedeck_component.h"
#include <stdio.h>

void TradeDeck_Component_Init(void *component, GameContext *ctx) {
    TradeDeckData *data = (TradeDeckData *)component;
    data->positionCount = 0;
    data->cash = 10000.0f;
    data->totalPortfolioValue = 10000.0f;
    printf("TradeDeck Component Logic: Initialized\n");
}

void TradeDeck_Component_Update(void *component, GameContext *ctx, float dt) {
    TradeDeckData *data = (TradeDeckData *)component;
    
    // Update position prices (simplified - in real game would sync with market data)
    data->totalPortfolioValue = data->cash;
    for (int i = 0; i < data->positionCount; i++) {
        // Simulate price movement
        float movement = ((GetRandomValue(-100, 100) / 100.0f) - 0.4f);
        data->positions[i].currentPrice += movement;
        
        float positionValue = data->positions[i].currentPrice * data->positions[i].quantity;
        if (!data->positions[i].isLong) {
            positionValue = -positionValue;
        }
        data->totalPortfolioValue += positionValue;
    }
}

void TradeDeck_Component_Destroy(void *component) {
    printf("TradeDeck Component Logic: Destroyed\n");
}
