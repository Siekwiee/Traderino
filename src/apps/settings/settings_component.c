#include "settings_component.h"

void Settings_Component_Init(void *component, GameContext *ctx) {
    SettingsData *data = (SettingsData *)component;
    data->pendingUiScale = (ctx && ctx->uiScale > 0.0f) ? ctx->uiScale : 1.0f;
    data->pendingTextScale = (ctx && ctx->textScale > 0.0f) ? ctx->textScale : 1.0f;
    data->pendingFullscreen = IsWindowState(FLAG_FULLSCREEN_MODE);
}

void Settings_Component_Update(void *component, GameContext *ctx, float dt) {
    (void)dt;
    SettingsData *data = (SettingsData *)component;

    // Mouse-based simple controls inside the window will be handled in connected render.
    // Nothing to do here for logic-only for now.
    (void)data;
    (void)ctx;
}

void Settings_Component_Destroy(void *component) {
    (void)component;
}


