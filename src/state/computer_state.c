#include "../common.h"
#include "state_manager.h"
#include "computer_state.h"

// Include all app components (logic only)
#include "../apps/marketwatch/marketwatch_component.h"
#include "../apps/tradedeck/tradedeck_component.h"
#include "../apps/wallet/wallet_component.h"
#include "../apps/systemupgrades/systemupgrades_component.h"
#include "../apps/settings/settings_component.h"

// Include all app visual components
#include "../apps/marketwatch/marketwatch_connected.h"
#include "../apps/tradedeck/tradedeck_connected.h"
#include "../apps/wallet/wallet_connected.h"
#include "../apps/systemupgrades/systemupgrades_connected.h"
#include "../apps/settings/settings_connected.h"

#include "../os/os_ui.h"

// ============ WRAPPER FUNCTIONS FOR APP RENDERING ============
static void MarketWatch_Render_Wrapper(void *component, GameContext *ctx, AppWindow *window) {
    MarketWatch_Connected_Render(component, ctx, window);
}

static void TradeDeck_Render_Wrapper(void *component, GameContext *ctx, AppWindow *window) {
    TradeDeck_Connected_Render(component, ctx, window);
}

static void Wallet_Render_Wrapper(void *component, GameContext *ctx, AppWindow *window) {
    Wallet_Connected_Render(component, ctx, window);
}

static void SystemUpgrades_Render_Wrapper(void *component, GameContext *ctx, AppWindow *window) {
    SystemUpgrades_Connected_Render(component, ctx, window);
}

static void Settings_Render_Wrapper(void *component, GameContext *ctx, AppWindow *window) {
    Settings_Connected_Render(component, ctx, window);
}

// ============ COMPUTER STATE IMPLEMENTATION ============

void ComputerState_RegisterApp(ComputerState *state, App app) {
    if (state->appCount < MAX_APPS) {
        state->apps[state->appCount] = app;
        state->apps[state->appCount].id = state->appCount;
        state->appCount++;
    }
}

void ComputerState_OpenApp(ComputerState *state, int appId, GameContext *ctx) {
    if (appId < 0 || appId >= state->appCount) return;

    App *app = &state->apps[appId];

    // Check if app already has an open window
    for (int i = 0; i < state->windowCount; i++) {
        if (state->windows[i].appId == appId) {
            state->activeWindowIndex = i;
            return;
        }
    }

    // Create new window for app
    if (state->windowCount < MAX_WINDOWS) {
        AppWindow newWindow = {
            .bounds = {100 + (state->windowCount * 30.0f), 100 + (state->windowCount * 30.0f), 800, 520},
            .title = app->displayName,
            .appId = appId,
            .isActive = true,
            .isMinimized = false,
            .isDragging = false
        };

        state->windows[state->windowCount] = newWindow;
        app->window = &state->windows[state->windowCount];
        app->isOpen = true;

        if (app->Init) {
            app->Init(app->componentData, ctx);
        }

        state->activeWindowIndex = state->windowCount;
        state->windowCount++;
    }
}

void ComputerState_CloseWindow(ComputerState *state, int windowIndex, GameContext *ctx) {
    if (windowIndex < 0 || windowIndex >= state->windowCount) return;

    int appId = state->windows[windowIndex].appId;
    if (appId >= 0 && appId < state->appCount) {
        App *app = &state->apps[appId];
        if (app->Destroy) {
            app->Destroy(app->componentData);
        }
        app->isOpen = false;
        app->window = NULL;
    }

    for (int i = windowIndex; i < state->windowCount - 1; i++) {
        state->windows[i] = state->windows[i + 1];
    }
    state->windowCount--;

    if (state->activeWindowIndex >= state->windowCount && state->activeWindowIndex > 0) {
        state->activeWindowIndex--;
    }
}

State ComputerState_GetState(void) {
    return (State){
        .name = "ComputerState",
        .Init = ComputerState_Init,
        .Update = ComputerState_Update,
        .Render = ComputerState_Render,
        .Destroy = ComputerState_Destroy,
    };
}

void ComputerState_Init(void *state, GameContext *ctx) {
    ComputerState *computer = (ComputerState *)state;
    computer->appCount = 0;
    computer->windowCount = 0;
    computer->activeWindowIndex = -1;

    // Register all apps
    App marketWatchApp = {
        .id = 0,
        .name = "MarketWatch",
        .displayName = "MarketWatch.app",
        .isOpen = false,
        .window = NULL,
        .componentData = malloc(sizeof(MarketWatchData)),
        .Init = MarketWatch_Component_Init,
        .Update = MarketWatch_Component_Update,
        .Render = MarketWatch_Render_Wrapper,
        .Destroy = MarketWatch_Component_Destroy,
    };
    ComputerState_RegisterApp(computer, marketWatchApp);

    App tradeDeckApp = {
        .id = 1,
        .name = "TradeDeck",
        .displayName = "TradeDeck.app",
        .isOpen = false,
        .window = NULL,
        .componentData = malloc(sizeof(TradeDeckData)),
        .Init = TradeDeck_Component_Init,
        .Update = TradeDeck_Component_Update,
        .Render = TradeDeck_Render_Wrapper,
        .Destroy = TradeDeck_Component_Destroy,
    };
    ComputerState_RegisterApp(computer, tradeDeckApp);

    App walletApp = {
        .id = 2,
        .name = "Wallet",
        .displayName = "Wallet.app",
        .isOpen = false,
        .window = NULL,
        .componentData = malloc(sizeof(WalletData)),
        .Init = Wallet_Component_Init,
        .Update = Wallet_Component_Update,
        .Render = Wallet_Render_Wrapper,
        .Destroy = Wallet_Component_Destroy,
    };
    ComputerState_RegisterApp(computer, walletApp);

    App upgradesApp = {
        .id = 3,
        .name = "SystemUpgrades",
        .displayName = "SystemUpgrades.app",
        .isOpen = false,
        .window = NULL,
        .componentData = malloc(sizeof(SystemUpgradesData)),
        .Init = SystemUpgrades_Component_Init,
        .Update = SystemUpgrades_Component_Update,
        .Render = SystemUpgrades_Render_Wrapper,
        .Destroy = SystemUpgrades_Component_Destroy,
    };
    ComputerState_RegisterApp(computer, upgradesApp);

    App settingsApp = {
        .id = 4,
        .name = "Settings",
        .displayName = "Settings.app",
        .isOpen = false,
        .window = NULL,
        .componentData = malloc(sizeof(SettingsData)),
        .Init = Settings_Component_Init,
        .Update = Settings_Component_Update,
        .Render = Settings_Render_Wrapper,
        .Destroy = Settings_Component_Destroy,
    };
    ComputerState_RegisterApp(computer, settingsApp);
}

void ComputerState_Update(void *state, GameContext *ctx, float dt) {
    ComputerState *computer = (ComputerState *)state;

    // Handle taskbar clicks to open/close apps using responsive layout
    Vector2 mousePos = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        for (int i = 0; i < computer->appCount; i++) {
            Rectangle iconRect = OSUI_GetTaskbarItemRect(ctx, i, computer->appCount);
            if (CheckCollisionPointRec(mousePos, iconRect)) {
                if (computer->apps[i].isOpen) {
                    // Close the app's window
                    for (int w = 0; w < computer->windowCount; w++) {
                        if (computer->windows[w].appId == i) {
                            ComputerState_CloseWindow(computer, w, ctx);
                            break;
                        }
                    }
                } else {
                    ComputerState_OpenApp(computer, i, ctx);
                }
                break;
            }
        }
    }

    // Handle window interactions
    for (int i = 0; i < computer->windowCount; i++) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mousePos, computer->windows[i].bounds)) {
                computer->activeWindowIndex = i;
            }

            // Close button area
            int fontSize = (int)(14 * (ctx->textScale > 0.1f ? ctx->textScale : 1.0f));
            Rectangle closeButton = {
                computer->windows[i].bounds.x + computer->windows[i].bounds.width - 24,
                computer->windows[i].bounds.y + (OSUI_GetTitleBarHeight(ctx) - fontSize) / 2,
                18,
                (float)fontSize
            };
            if (CheckCollisionPointRec(mousePos, closeButton)) {
                ComputerState_CloseWindow(computer, i, ctx);
                break;
            }
        }

        // Window dragging from title bar
        Rectangle titleBar = {
            computer->windows[i].bounds.x,
            computer->windows[i].bounds.y,
            computer->windows[i].bounds.width,
            OSUI_GetTitleBarHeight(ctx)
        };

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, titleBar)) {
            computer->windows[i].isDragging = true;
            computer->windows[i].dragOffset = (Vector2){
                mousePos.x - computer->windows[i].bounds.x,
                mousePos.y - computer->windows[i].bounds.y
            };
        }

        if (computer->windows[i].isDragging && i == computer->activeWindowIndex) {
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                computer->windows[i].bounds.x = mousePos.x - computer->windows[i].dragOffset.x;
                computer->windows[i].bounds.y = mousePos.y - computer->windows[i].dragOffset.y;
            } else {
                computer->windows[i].isDragging = false;
            }
        }
        int appId = computer->windows[i].appId;
        if (computer->apps[appId].Update) {
            computer->apps[appId].Update(computer->apps[appId].componentData, ctx, dt);
        }
    }


    // Update only the active app
    //if (computer->activeWindowIndex >= 0 && computer->activeWindowIndex < computer->windowCount) {
    //}
}

void ComputerState_Render(void *state, GameContext *ctx) {
    ComputerState *computer = (ComputerState *)state;

    // Desktop background area (excluding taskbar)
    DrawRectangle(0, 0, ctx->screenWidth, ctx->screenHeight - (int)OSUI_GetTaskbarHeight(ctx), (Color){20, 20, 25, 255});

    // Draw all windows
    for (int i = 0; i < computer->windowCount; i++) {
        bool isActive = (i == computer->activeWindowIndex);
        OSUI_DrawWindowFrame(ctx, &computer->windows[i], isActive);

        // Render app content
        int appId = computer->windows[i].appId;
        if (computer->apps[appId].Render) {
            computer->apps[appId].Render(
                computer->apps[appId].componentData,
                ctx,
                &computer->windows[i]
            );
        }
    }

    // Draw taskbar
    int activeAppId = -1;
    if (computer->activeWindowIndex >= 0) {
        activeAppId = computer->windows[computer->activeWindowIndex].appId;
    }
    OSUI_DrawTaskbar(ctx, computer->apps, computer->appCount, activeAppId);
}

void ComputerState_Destroy(void *state) {
    ComputerState *computer = (ComputerState *)state;
    for (int i = 0; i < computer->appCount; i++) {
        if (computer->apps[i].componentData) {
            free(computer->apps[i].componentData);
        }
    }
}


