#include "boot_state.h"
#include "state_manager.h"
#include "computer_state.h"

State BootState_GetState(void) {
    return (State){
        .name = "BootState",
        .Init = BootState_Init,
        .Update = BootState_Update,
        .Render = BootState_Render,
        .Destroy = BootState_Destroy,
    };
}

void BootState_Init(void *state, GameContext *ctx) {
    BootState *boot = (BootState *)state;
    boot->progress = 0.0f;
}

void BootState_Update(void *state, GameContext *ctx, float dt) {
    BootState *boot = (BootState *)state;
    boot->progress += dt * 0.5f;
    if (boot->progress >= 1.0f) {
        // Switch to computer state
        State comp = ComputerState_GetState();
        StateManager_SwitchState(ctx->stateManager, ctx, comp, boot->targetComputerState);
    }
}

void BootState_Render(void *state, GameContext *ctx) {
    BootState *boot = (BootState *)state;
    const char *title = "BOOTING TRADERINO OS...";
    int fontSize = 20;
    int w = MeasureText(title, fontSize);
    float centerX = ((float)ctx->screenWidth - (float)w) / 2.0f;
    float centerY = ((float)ctx->screenHeight) / 2.0f - 50.0f;
    DrawText(title, (int)centerX, (int)centerY, fontSize, (Color){0, 150, 200, 255});

    Rectangle progressBar = {(float)ctx->screenWidth * 0.5f - 150.0f, (float)ctx->screenHeight * 0.5f + 20.0f, 300.0f, 20.0f};
    DrawRectangleRec(progressBar, (Color){60, 60, 60, 255});
    Rectangle progress = {progressBar.x, progressBar.y, progressBar.width * (boot->progress < 1.0f ? boot->progress : 1.0f), progressBar.height};
    DrawRectangleRec(progress, (Color){0, 150, 200, 255});
}

void BootState_Destroy(void *state) {
    // Nothing to free in boot state
}


