#include "wallet_component.h"
#include <stdio.h>

void Wallet_Component_Init(void *component, GameContext *ctx) {
    WalletData *data = (WalletData *)component;
    data->cashBalance = 10000.0f;
    data->portfolioValue = 0.0f;
    data->totalNetWorth = 10000.0f;
    data->dayChangePercent = 0.0f;
    printf("Wallet Component Logic: Initialized\n");
}

void Wallet_Component_Update(void *component, GameContext *ctx, float dt) {
    WalletData *data = (WalletData *)component;
    // Update will be called from TradeDeck to sync values
    // For now just calculate net worth
    data->totalNetWorth = data->cashBalance + data->portfolioValue;
}

void Wallet_Component_Destroy(void *component) {
    printf("Wallet Component Logic: Destroyed\n");
}
