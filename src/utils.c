#include "common.h"

// UI Constants
#define UI_CORNER_RADIUS 4.0f
#define UI_PADDING 8.0f
#define UI_COLOR_TASKBAR (Color){30, 30, 30, 255}
#define UI_COLOR_WINDOW_BG (Color){45, 45, 45, 255}
#define UI_COLOR_TITLE_BAR (Color){60, 60, 60, 255}
#define UI_COLOR_TEXT (Color){220, 220, 220, 255}
#define UI_COLOR_ACCENT (Color){0, 150, 200, 255}
#define UI_COLOR_BORDER (Color){100, 100, 100, 255}

// Render a window frame with title bar
void UI_DrawWindowFrame(AppWindow *window, bool isActive) {
    Color titleBarColor = isActive ? UI_COLOR_ACCENT : UI_COLOR_TITLE_BAR;
    Color borderColor = isActive ? UI_COLOR_ACCENT : UI_COLOR_BORDER;
    
    // Window background
    DrawRectangleRec(window->bounds, UI_COLOR_WINDOW_BG);
    
    // Window border
    DrawRectangleLinesEx(window->bounds, 2.0f, borderColor);
    
    // Title bar
    Rectangle titleBar = {
        window->bounds.x,
        window->bounds.y,
        window->bounds.width,
        WINDOW_TITLE_HEIGHT
    };
    DrawRectangleRec(titleBar, titleBarColor);
    
    // Title text
    int textWidth = MeasureText(window->title, 14);
    DrawText(window->title, 
             (int)(window->bounds.x + UI_PADDING), 
             (int)(window->bounds.y + 5), 
             14, 
             UI_COLOR_TEXT);
    
    // Close button (X)
    float closeX = window->bounds.x + window->bounds.width - 20;
    float closeY = window->bounds.y + 2;
    DrawText("X", (int)closeX, (int)closeY, 14, UI_COLOR_TEXT);
}

// Render the taskbar
void UI_DrawTaskbar(GameContext *ctx, App *apps, int appCount) {
    Rectangle taskbar = {0, ctx->screenHeight - TASKBAR_HEIGHT, ctx->screenWidth, TASKBAR_HEIGHT};
    DrawRectangleRec(taskbar, UI_COLOR_TASKBAR);
    DrawRectangleLinesEx(taskbar, 1.0f, UI_COLOR_BORDER);
    
    // Draw app icons/buttons on taskbar
    float xPos = 10.0f;
    float iconWidth = 90.0f;
    float iconHeight = TASKBAR_HEIGHT - 4.0f;
    
    for (int i = 0; i < appCount; i++) {
        if (apps[i].displayName == NULL) continue;
        
        Rectangle iconRect = {xPos, ctx->screenHeight - TASKBAR_HEIGHT + 2, iconWidth, iconHeight};
        
        // Highlight if app is open
        Color bgColor = apps[i].isOpen ? UI_COLOR_ACCENT : UI_COLOR_TITLE_BAR;
        DrawRectangleRec(iconRect, bgColor);
        DrawRectangleLinesEx(iconRect, 1.0f, UI_COLOR_BORDER);
        
        // App name
        int textWidth = MeasureText(apps[i].displayName, 12);
        DrawText(apps[i].displayName,
                 (int)(xPos + (iconWidth - textWidth) / 2),
                 (int)(ctx->screenHeight - TASKBAR_HEIGHT + 10),
                 12,
                 UI_COLOR_TEXT);
        
        xPos += iconWidth + 5.0f;
    }
}

// Check if mouse is over a rectangle
bool UI_IsMouseOver(Rectangle rect) {
    return CheckCollisionPointRec(GetMousePosition(), rect);
}

// Check if window can be resized at edges
bool UI_IsWindowEdge(AppWindow *window, Vector2 mousePos, int edgeThickness) {
    Rectangle top = {window->bounds.x, window->bounds.y - edgeThickness, window->bounds.width, edgeThickness};
    Rectangle bottom = {window->bounds.x, window->bounds.y + window->bounds.height, window->bounds.width, edgeThickness};
    Rectangle left = {window->bounds.x - edgeThickness, window->bounds.y, edgeThickness, window->bounds.height};
    Rectangle right = {window->bounds.x + window->bounds.width, window->bounds.y, edgeThickness, window->bounds.height};
    
    return CheckCollisionPointRec(mousePos, top) ||
           CheckCollisionPointRec(mousePos, bottom) ||
           CheckCollisionPointRec(mousePos, left) ||
           CheckCollisionPointRec(mousePos, right);
}