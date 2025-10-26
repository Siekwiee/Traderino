#include "state_manager.h"
#include <stdio.h>

void StateManager_Init(StateManager *stateManager, State initialState, void *stateData, GameContext *ctx){
    stateManager->currentState = initialState;
    stateManager->stateData = stateData;
    stateManager->currentState.Init(stateManager->stateData, ctx);
    stateManager->gameContext = *ctx;
}

void StateManager_SwitchState(StateManager *stateManager, GameContext *ctx, State targetState, void *targetStateData){
    if (targetState.Init == NULL){
        printf("init function is not found, cant switch\n");
        return;
    }
    stateManager->currentState.Destroy(stateManager->stateData);
    stateManager->currentState = targetState;
    stateManager->stateData = targetStateData;
    stateManager->currentState.Init(stateManager->stateData, ctx);
    printf("switched to state: %s\n", stateManager->currentState.name);
}

void StateManager_Update(StateManager *stateManager, GameContext *ctx, float dt){
    stateManager->currentState.Update(stateManager->stateData, ctx, dt);
}

void StateManager_Render(StateManager *stateManager, GameContext *ctx){
    stateManager->currentState.Render(stateManager->stateData, ctx);
}

void StateManager_Destroy(StateManager *stateManager){
    stateManager->currentState.Destroy(stateManager->stateData);
    printf("destroyed state: %s\n", stateManager->currentState.name);
    stateManager->currentState = (State){0};
    stateManager->stateData = NULL;
    stateManager->gameContext = (GameContext){0};
    printf("state manager destroyed\n");
    printf("app closing...\n");
    exit(0);
}