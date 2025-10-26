#ifndef COMPUTER_STATE_H
#define COMPUTER_STATE_H

#include "../common.h"
#include "state_manager.h"

typedef struct ComputerState {
    App apps[MAX_APPS];
    int appCount;
    AppWindow windows[MAX_WINDOWS];
    int windowCount;
    int activeWindowIndex;
} ComputerState;

State ComputerState_GetState(void);
void ComputerState_Init(void *state, GameContext *ctx);
void ComputerState_Update(void *state, GameContext *ctx, float dt);
void ComputerState_Render(void *state, GameContext *ctx);
void ComputerState_Destroy(void *state);

// App management
void ComputerState_RegisterApp(ComputerState *state, App app);
void ComputerState_OpenApp(ComputerState *state, int appId, GameContext *ctx);
void ComputerState_CloseWindow(ComputerState *state, int windowIndex, GameContext *ctx);

#endif // COMPUTER_STATE_H

