#include "marketwatch_connected.h"

void MarketWatch_Connected_Render(void *component, GameContext *ctx, AppWindow *window) {
    MarketWatchData *data = (MarketWatchData *)component;
    
    Color textColor = {220, 220, 220, 255};
    Color positiveColor = {0, 200, 100, 255};
    Color negativeColor = {200, 50, 50, 255};
    
    float ts = (ctx && ctx->textScale > 0.1f) ? ctx->textScale : 1.0f;
    int fs20 = (int)(20 * ts);
    int fs18 = (int)(18 * ts);
    int fs14 = (int)(14 * ts);
    int fs12 = (int)(12 * ts);

    // Title
    DrawText("ZETA CORP", (int)(window->bounds.x + 10), (int)(window->bounds.y + 30), fs18, textColor);
    
    // Price
    char priceStr[32];
    sprintf(priceStr, "$%.2f", data->price);
    DrawText(priceStr, (int)(window->bounds.x + 10), (int)(window->bounds.y + 55), fs20, textColor);
    
    // Change
    Color changeColor = data->change >= 0 ? positiveColor : negativeColor;
    char changeStr[32];
    sprintf(changeStr, "%+.2f (%.2f%%)", data->change, data->changePercent);
    DrawText(changeStr, (int)(window->bounds.x + 150), (int)(window->bounds.y + 60), fs14, changeColor);
    
    // Simple chart (line graph)
    float chartX = window->bounds.x + 10;
    float chartY = window->bounds.y + 100;
    float chartWidth = window->bounds.width - 20;
    float chartHeight = window->bounds.height - 150;
    
    // Chart background
    Color chartBgColor = {30, 30, 35, 255};
    Color chartBorderColor = {100, 100, 100, 255};
    DrawRectangle((int)chartX, (int)chartY, (int)chartWidth, (int)chartHeight, chartBgColor);
    Rectangle chartRect = {chartX, chartY, chartWidth, chartHeight};
    DrawRectangleLinesEx(chartRect, 1.0f, chartBorderColor);
    
    // Draw price history
    if (data->historyCount > 1) {
        float minPrice = data->priceHistory[0];
        float maxPrice = data->priceHistory[0];
        for (int i = 0; i < data->historyCount; i++) {
            if (data->priceHistory[i] < minPrice) minPrice = data->priceHistory[i];
            if (data->priceHistory[i] > maxPrice) maxPrice = data->priceHistory[i];
        }
        float priceRange = maxPrice - minPrice;
        if (priceRange < 0.01f) priceRange = 0.01f;
        
        for (int i = 0; i < data->historyCount - 1; i++) {
            float x1 = chartX + (i / (float)data->historyCount) * chartWidth;
            float x2 = chartX + ((i + 1) / (float)data->historyCount) * chartWidth;
            float y1 = chartY + chartHeight - ((data->priceHistory[i] - minPrice) / priceRange) * chartHeight;
            float y2 = chartY + chartHeight - ((data->priceHistory[i + 1] - minPrice) / priceRange) * chartHeight;
            
            Vector2 point1 = {x1, y1};
            Vector2 point2 = {x2, y2};
            DrawLineEx(point1, point2, 2.0f, positiveColor);
        }
    }
    
    // News ticker
    Color newsColor = {100, 150, 220, 255};
    DrawText("NEWS: Markets rallying on positive economic data", (int)(window->bounds.x + 10), 
             (int)(window->bounds.y + window->bounds.height - 30), fs12, newsColor);
}
