#include "os_ui.h"
#include <string.h>

// UI Constants
#define UI_CORNER_RADIUS 4.0f
#define UI_PADDING 8.0f
#define UI_COLOR_TASKBAR (Color){30, 30, 30, 255}
#define UI_COLOR_WINDOW_BG (Color){45, 45, 45, 255}
#define UI_COLOR_TITLE_BAR (Color){60, 60, 60, 255}
#define UI_COLOR_TEXT (Color){220, 220, 220, 255}
#define UI_COLOR_ACCENT (Color){0, 150, 200, 255}
#define UI_COLOR_BORDER (Color){100, 100, 100, 255}

static void OSUI_DrawTruncatedText(const char *text, int x, int y, int fontSize, int maxWidth, Color color) {
    int textWidth = MeasureText(text, fontSize);
    if (textWidth <= maxWidth) {
        DrawText(text, x, y, fontSize, color);
        return;
    }
    // Truncate and add ellipsis
    char buffer[128];
    int len = 0;
    for (const char *p = text; *p && len < (int)sizeof(buffer) - 4; ++p) {
        buffer[len++] = *p;
        buffer[len] = '\0';
        int w = MeasureText(buffer, fontSize);
        if (w > maxWidth - MeasureText("...", fontSize)) {
            if (len > 0) len--;
            break;
        }
    }
    buffer[len] = '\0';
    strncat(buffer, "...", sizeof(buffer) - strlen(buffer) - 1);
    DrawText(buffer, x, y, fontSize, color);
}

void OSUI_DrawWindowFrame(GameContext *ctx, AppWindow *window, bool isActive) {
    Color titleBarColor = isActive ? UI_COLOR_ACCENT : UI_COLOR_TITLE_BAR;
    Color borderColor = isActive ? UI_COLOR_ACCENT : UI_COLOR_BORDER;

    DrawRectangleRec(window->bounds, UI_COLOR_WINDOW_BG);
    DrawRectangleLinesEx(window->bounds, 2.0f, borderColor);

    float titleBarH = OSUI_GetTitleBarHeight(ctx);
    if (titleBarH <= 0) titleBarH = WINDOW_TITLE_HEIGHT;
    Rectangle titleBar = {
        window->bounds.x,
        window->bounds.y,
        window->bounds.width,
        titleBarH
    };
    DrawRectangleRec(titleBar, titleBarColor);

    int fontSize = (int)(14 * (ctx ? (ctx->textScale > 0.1f ? ctx->textScale : 1.0f) : 1.0f));
    int maxTextWidth = (int)(window->bounds.width - 40);
    int textX = (int)(window->bounds.x + UI_PADDING);
    int textY = (int)(window->bounds.y + (titleBarH - fontSize) / 2);
    OSUI_DrawTruncatedText(window->title, textX, textY, fontSize, maxTextWidth, UI_COLOR_TEXT);

    // Close button (X)
    float closeX = window->bounds.x + window->bounds.width - 20;
    float closeY = window->bounds.y + (titleBarH - fontSize) / 2;
    DrawText("X", (int)closeX, (int)closeY, fontSize, UI_COLOR_TEXT);
}

Rectangle OSUI_GetTaskbarItemRect(GameContext *ctx, int index, int appCount) {
    float barH = OSUI_GetTaskbarHeight(ctx);
    Rectangle taskbar = {0, (float)(ctx->screenHeight - barH), (float)ctx->screenWidth, barH};
    float marginX = 10.0f;
    float spacing = 6.0f;
    float availableWidth = taskbar.width - 2.0f * marginX - (appCount > 0 ? (appCount - 1) * spacing : 0.0f);
    if (availableWidth < 0) availableWidth = 0;
    float minW = 80.0f;
    float maxW = 180.0f;
    float perItem = (appCount > 0) ? (availableWidth / appCount) : maxW;
    if (perItem < minW) perItem = minW;
    if (perItem > maxW) perItem = maxW;
    float x = marginX + index * (perItem + spacing);
    float y = taskbar.y + 2.0f;
    float h = barH - 4.0f;
    return (Rectangle){x, y, perItem, h};
}

void OSUI_DrawTaskbar(GameContext *ctx, App *apps, int appCount, int activeAppId) {
    float barH = OSUI_GetTaskbarHeight(ctx);
    Rectangle taskbar = {0, (float)(ctx->screenHeight - barH), (float)ctx->screenWidth, barH};
    DrawRectangleRec(taskbar, UI_COLOR_TASKBAR);
    DrawRectangleLinesEx(taskbar, 1.0f, UI_COLOR_BORDER);

    int fontSize = (int)(12 * (ctx ? (ctx->textScale > 0.1f ? ctx->textScale : 1.0f) : 1.0f));
    for (int i = 0; i < appCount; i++) {
        if (apps[i].displayName == NULL) continue;
        Rectangle iconRect = OSUI_GetTaskbarItemRect(ctx, i, appCount);

        bool isActiveApp = (i == activeAppId);
        Color bgColor = apps[i].isOpen ? UI_COLOR_TITLE_BAR : (Color){50, 50, 50, 255};
        DrawRectangleRec(iconRect, bgColor);
        DrawRectangleLinesEx(iconRect, isActiveApp ? 2.0f : 1.0f, isActiveApp ? UI_COLOR_ACCENT : UI_COLOR_BORDER);

        int textWidth = MeasureText(apps[i].displayName, fontSize);
        int maxTextWidth = (int)iconRect.width - 2 * (int)UI_PADDING;
        int textX = (int)(iconRect.x + (iconRect.width - (float)maxTextWidth) / 2.0f);
        if (textWidth < maxTextWidth) {
            textX = (int)(iconRect.x + (iconRect.width - textWidth) / 2.0f);
        }
        int textY = (int)(iconRect.y + (iconRect.height - fontSize) / 2);
        OSUI_DrawTruncatedText(apps[i].displayName, textX, textY, fontSize, maxTextWidth, UI_COLOR_TEXT);
    }
}

bool OSUI_IsMouseOver(Rectangle rect) {
    return CheckCollisionPointRec(GetMousePosition(), rect);
}

bool OSUI_IsWindowEdge(AppWindow *window, Vector2 mousePos, int edgeThickness) {
    Rectangle top = {window->bounds.x, window->bounds.y - edgeThickness, window->bounds.width, (float)edgeThickness};
    Rectangle bottom = {window->bounds.x, window->bounds.y + window->bounds.height, window->bounds.width, (float)edgeThickness};
    Rectangle left = {window->bounds.x - edgeThickness, window->bounds.y, (float)edgeThickness, window->bounds.height};
    Rectangle right = {window->bounds.x + window->bounds.width, window->bounds.y, (float)edgeThickness, window->bounds.height};

    return CheckCollisionPointRec(mousePos, top) ||
           CheckCollisionPointRec(mousePos, bottom) ||
           CheckCollisionPointRec(mousePos, left) ||
           CheckCollisionPointRec(mousePos, right);
}

// ========== Scaled UI helpers ==========
float OSUI_GetTitleBarHeight(GameContext *ctx) {
    float scale = 1.0f;
    if (ctx) scale = (ctx->uiScale > 0.1f) ? ctx->uiScale : 1.0f;
    return WINDOW_TITLE_HEIGHT * scale;
}

float OSUI_GetTaskbarHeight(GameContext *ctx) {
    float scale = 1.0f;
    if (ctx) scale = (ctx->uiScale > 0.1f) ? ctx->uiScale : 1.0f;
    return TASKBAR_HEIGHT * scale;
}


