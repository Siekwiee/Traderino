#include "raylib.h"
#include "src/common.h"
#include "src/state/state_manager.h"
#include "src/state/boot_state.h"
#include "src/state/computer_state.h"

// Unity-includes for single TU build
#include "src/state/state_manager.c"
#include "src/state/boot_state.c"
#include "src/state/computer_state.c"
#include "src/os/os_ui.c"

// App components (logic)
#include "src/apps/settings/settings_component.c"
#include "src/apps/marketwatch/marketwatch_component.c"
#include "src/apps/tradedeck/tradedeck_component.c"
#include "src/apps/wallet/wallet_component.c"
#include "src/apps/systemupgrades/systemupgrades_component.c"

// App visual components (rendering)
#include "src/apps/settings/settings_connected.c"
#include "src/apps/marketwatch/marketwatch_connected.c"
#include "src/apps/tradedeck/tradedeck_connected.c"
#include "src/apps/wallet/wallet_connected.c"
#include "src/apps/systemupgrades/systemupgrades_connected.c"

// We will reference states via headers; implementation compiled separately

int main() {
    ComputerState computerState = {0};
    BootState bootState = { .progress = 0.0f, .targetComputerState = &computerState };
    GameContext ctx = {0};
    ctx.screenWidth = 1920;
    ctx.screenHeight = 1080;
    ctx.isRunning = true;
    ctx.uiScale = 1.0f;
    ctx.textScale = 1.0f;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(ctx.screenWidth, ctx.screenHeight, "Traderino");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    // Initialize game with computer state
    StateManager stateManager = {0};
    ctx.stateManager = &stateManager;
    State bootState_def = BootState_GetState();
    StateManager_Init(&stateManager, bootState_def, &bootState, &ctx);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsWindowResized()) {
            ctx.screenWidth = GetScreenWidth();
            ctx.screenHeight = GetScreenHeight();
        }

        BeginDrawing();
        Color bgColor = {20, 20, 25, 255};
        ClearBackground(bgColor);

        StateManager_Update(&stateManager, &ctx, dt);
        StateManager_Render(&stateManager, &ctx);

        DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

