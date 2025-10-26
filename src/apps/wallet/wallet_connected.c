#include "wallet_connected.h"

void Wallet_Connected_Render(void *component, GameContext *ctx, AppWindow *window) {
    WalletData *data = (WalletData *)component;
    
    Color textColor = {220, 220, 220, 255};
    Color headerColor = {0, 150, 200, 255};
    Color positiveColor = {0, 200, 100, 255};
    Color negativeColor = {200, 50, 50, 255};
    
    float ts = (ctx && ctx->textScale > 0.1f) ? ctx->textScale : 1.0f;
    int fs20 = (int)(20 * ts);
    int fs18 = (int)(18 * ts);
    int fs16 = (int)(16 * ts);
    int fs14 = (int)(14 * ts);
    int fs12 = (int)(12 * ts);

    // Title
    DrawText("WALLET", (int)(window->bounds.x + 10), (int)(window->bounds.y + 30), fs18, headerColor);
    
    // Cash Balance
    char cashStr[96];
    sprintf(cashStr, "Cash Balance:");
    DrawText(cashStr, (int)(window->bounds.x + 10), (int)(window->bounds.y + 70), fs14, textColor);
    
    char cashValStr[96];
    sprintf(cashValStr, "$%.2f", data->cashBalance);
    DrawText(cashValStr, (int)(window->bounds.x + 30), (int)(window->bounds.y + 95), fs16, positiveColor);
    
    // Portfolio Value
    DrawText("Portfolio Value:", (int)(window->bounds.x + 10), (int)(window->bounds.y + 130), fs14, textColor);
    
    char portfolioStr[96];
    sprintf(portfolioStr, "$%.2f", data->portfolioValue);
    Color portfolioColor = data->portfolioValue >= 0 ? positiveColor : negativeColor;
    DrawText(portfolioStr, (int)(window->bounds.x + 30), (int)(window->bounds.y + 155), fs16, portfolioColor);
    
    // Net Worth (Primary Score)
    DrawText("NET WORTH:", (int)(window->bounds.x + 10), (int)(window->bounds.y + 200), fs14, headerColor);
    
    char netWorthStr[96];
    sprintf(netWorthStr, "$%.2f", data->totalNetWorth);
    DrawText(netWorthStr, (int)(window->bounds.x + 30), (int)(window->bounds.y + 230), fs20, headerColor);
    
    // Day Change
    char dayChangeStr[96];
    sprintf(dayChangeStr, "Day Change: %+.2f%%", data->dayChangePercent);
    Color changeColor = data->dayChangePercent >= 0 ? positiveColor : negativeColor;
    DrawText(dayChangeStr, (int)(window->bounds.x + 10), (int)(window->bounds.y + 270), fs12, changeColor);
}
