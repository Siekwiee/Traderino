#ifndef STATE_MANAGER_H
#define STATE_MANAGER_H

#include "../common.h"

typedef struct State {
    const char *name;
    void (*Init)(void *state, GameContext *ctx);
    void (*Update)(void *state, GameContext *ctx, float dt);
    void (*Render)(void *state, GameContext *ctx);
    void (*Destroy)(void *state);
} State;

typedef struct StateManager {
    State currentState;
    void *stateData;
    GameContext gameContext;
} StateManager;

void StateManager_Init(StateManager *stateManager, State initialState, void *stateData, GameContext *ctx);
void StateManager_Update(StateManager *stateManager, GameContext *ctx, float dt);
void StateManager_Render(StateManager *stateManager, GameContext *ctx);
void StateManager_Destroy(StateManager *stateManager);
void StateManager_SwitchState(StateManager *stateManager, GameContext *ctx, State targetState, void *targetStateData);

#endif // STATE_MANAGER_H