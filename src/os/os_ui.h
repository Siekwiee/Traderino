#ifndef OS_UI_H
#define OS_UI_H

#include "../common.h"

// Draws a window frame including title bar and close button
void OSUI_DrawWindowFrame(GameContext *ctx, AppWindow *window, bool isActive);

// Draws the taskbar with responsive app buttons; highlights active appId
void OSUI_DrawTaskbar(GameContext *ctx, App *apps, int appCount, int activeAppId);

// Returns the rectangle for the Nth taskbar item using the current responsive layout
Rectangle OSUI_GetTaskbarItemRect(GameContext *ctx, int index, int appCount);

// Hit test helpers
bool OSUI_IsMouseOver(Rectangle rect);
bool OSUI_IsWindowEdge(AppWindow *window, Vector2 mousePos, int edgeThickness);

// Scaled UI helpers
float OSUI_GetTitleBarHeight(GameContext *ctx);
float OSUI_GetTaskbarHeight(GameContext *ctx);

#endif // OS_UI_H

