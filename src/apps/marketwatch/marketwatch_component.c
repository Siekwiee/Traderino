#include "marketwatch_component.h"
#include <stdio.h>

void MarketWatch_Component_Init(void *component, GameContext *ctx) {
    MarketWatchData *data = (MarketWatchData *)component;
    data->price = 100.0f;
    data->change = 0.0f;
    data->changePercent = 0.0f;
    data->historyCount = 0;
    printf("MarketWatch Component Logic: Initialized\n");
}

void MarketWatch_Component_Update(void *component, GameContext *ctx, float dt) {
    MarketWatchData *data = (MarketWatchData *)component;
    
    // Simulate price movement
    float oldPrice = data->price;
    data->price += ((GetRandomValue(-100, 100) / 100.0f) - 0.4f);
    
    if (data->price < 10.0f) data->price = 10.0f;
    if (data->price > 500.0f) data->price = 500.0f;
    
    // Calculate change
    data->change = data->price - oldPrice;
    data->changePercent = (data->change / oldPrice) * 100.0f;
    
    // Record history
    if (data->historyCount < 60) {
        data->priceHistory[data->historyCount++] = data->price;
    } else {
        for (int i = 0; i < 59; i++) {
            data->priceHistory[i] = data->priceHistory[i + 1];
        }
        data->priceHistory[59] = data->price;
    }
}

void MarketWatch_Component_Destroy(void *component) {
    printf("MarketWatch Component Logic: Destroyed\n");
}
