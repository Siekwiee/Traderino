#ifndef SETTINGS_COMPONENT_H
#define SETTINGS_COMPONENT_H

#include "../../common.h"

typedef struct {
    float pendingUiScale;
    float pendingTextScale;
    bool pendingFullscreen;
} SettingsData;

void Settings_Component_Init(void *component, GameContext *ctx);
void Settings_Component_Update(void *component, GameContext *ctx, float dt);
void Settings_Component_Destroy(void *component);

#endif // SETTINGS_COMPONENT_H


