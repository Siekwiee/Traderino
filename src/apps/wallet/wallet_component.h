#ifndef WALLET_COMPONENT_H
#define WALLET_COMPONENT_H

#include "../../common.h"

typedef struct {
    float cashBalance;
    float portfolioValue;
    float totalNetWorth;
    float dayChangePercent;
} WalletData;

void Wallet_Component_Init(void *component, GameContext *ctx);
void Wallet_Component_Update(void *component, GameContext *ctx, float dt);
void Wallet_Component_Destroy(void *component);

#endif // WALLET_COMPONENT_H
