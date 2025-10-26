#include "tradedeck_connected.h"

void TradeDeck_Connected_Render(void *component, GameContext *ctx, AppWindow *window) {
    TradeDeckData *data = (TradeDeckData *)component;
    
    Color textColor = {220, 220, 220, 255};
    Color headerColor = {0, 150, 200, 255};
    Color positiveColor = {0, 200, 100, 255};
    Color negativeColor = {200, 50, 50, 255};
    
    float ts = (ctx && ctx->textScale > 0.1f) ? ctx->textScale : 1.0f;
    int fs18 = (int)(18 * ts);
    int fs16 = (int)(16 * ts);
    int fs14 = (int)(14 * ts);
    int fs12 = (int)(12 * ts);

    // Title
    DrawText("TRADE DECK", (int)(window->bounds.x + 10), (int)(window->bounds.y + 30), fs18, headerColor);
    
    // Cash display
    char cashStr[64];
    sprintf(cashStr, "Cash: $%.2f", data->cash);
    DrawText(cashStr, (int)(window->bounds.x + 10), (int)(window->bounds.y + 55), fs14, textColor);
    
    // Portfolio value
    char portfolioStr[64];
    sprintf(portfolioStr, "Portfolio: $%.2f", data->totalPortfolioValue);
    DrawText(portfolioStr, (int)(window->bounds.x + 250), (int)(window->bounds.y + 55), fs14, textColor);
    
    // Order buttons
    DrawText("[ BUY ]", (int)(window->bounds.x + 10), (int)(window->bounds.y + 90), fs14, positiveColor);
    DrawText("[ SELL ]", (int)(window->bounds.x + 100), (int)(window->bounds.y + 90), fs14, negativeColor);
    
    // Positions header
    DrawText("OPEN POSITIONS", (int)(window->bounds.x + 10), (int)(window->bounds.y + 130), fs14, headerColor);
    
    // Positions list
    float y = window->bounds.y + 155;
    if (data->positionCount == 0) {
        DrawText("No open positions", (int)(window->bounds.x + 10), (int)y, fs12, (Color){150, 150, 150, 255});
    } else {
        for (int i = 0; i < data->positionCount; i++) {
            Position *pos = &data->positions[i];
            float pnl = (pos->currentPrice - pos->entryPrice) * pos->quantity;
            if (!pos->isLong) pnl = -pnl;
            
            Color pnlColor = pnl >= 0 ? positiveColor : negativeColor;
            
            char posStr[128];
            sprintf(posStr, "%s %.2f @ $%.2f | P&L: $%.2f",
                   pos->isLong ? "LONG" : "SHORT",
                   pos->quantity,
                   pos->entryPrice,
                   pnl);
            
            DrawText(posStr, (int)(window->bounds.x + 10), (int)y, fs12, pnlColor);
            y += 20 * ts;
        }
    }
}
