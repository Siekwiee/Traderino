#ifndef BOOT_STATE_H
#define BOOT_STATE_H

#include "../common.h"
#include "state_manager.h"

// Forward decl of ComputerState
struct ComputerState;

typedef struct BootState {
    float progress;
    struct ComputerState *targetComputerState;
} BootState;

State BootState_GetState(void);
void BootState_Init(void *state, GameContext *ctx);
void BootState_Update(void *state, GameContext *ctx, float dt);
void BootState_Render(void *state, GameContext *ctx);
void BootState_Destroy(void *state);

#endif // BOOT_STATE_H

