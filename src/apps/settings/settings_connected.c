#include "settings_connected.h"
#include <math.h>

static Rectangle makeButton(float x, float y, float w, float h) {
    return (Rectangle){x, y, w, h};
}

static bool button(GameContext *ctx, Rectangle r, const char *label) {
    Color bg = (Color){60,60,60,255};
    Color border = (Color){100,100,100,255};
    Color text = (Color){220,220,220,255};
    DrawRectangleRec(r, bg);
    DrawRectangleLinesEx(r, 1.0f, border);
    int fs = (int)(12 * (ctx ? (ctx->textScale > 0.1f ? ctx->textScale : 1.0f) : 1.0f));
    int tw = MeasureText(label, fs);
    DrawText(label, (int)(r.x + (r.width - tw)/2), (int)(r.y + (r.height - fs)/2), fs, text);
    return IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), r);
}

void Settings_Connected_Render(void *component, GameContext *ctx, AppWindow *window) {
    SettingsData *data = (SettingsData *)component;

    Color header = (Color){0,150,200,255};
    Color text = (Color){220,220,220,255};

    float ts = (ctx && ctx->textScale > 0.1f) ? ctx->textScale : 1.0f;
    int hfs = (int)(18 * ts);
    int bfs = (int)(14 * ts);

    DrawText("SETTINGS", (int)(window->bounds.x + 10), (int)(window->bounds.y + 30), hfs, header);

    float y = window->bounds.y + 70;
    float x = window->bounds.x + 10;
    float labelW = 200;
    float btnW = 32;
    float rowH = 28 * ts;

    // UI Scale row
    DrawText("UI Scale", (int)x, (int)y, bfs, text);
    Rectangle minusA = makeButton(x + labelW, y - 4, btnW, rowH);
    Rectangle plusA = makeButton(x + labelW + btnW + 6, y - 4, btnW, rowH);
    Rectangle applyA = makeButton(x + labelW + 2*btnW + 12, y - 4, 60, rowH);
    char uiVal[32]; sprintf(uiVal, "%.2f", data->pendingUiScale);
    DrawText(uiVal, (int)(x + labelW + 2*btnW + 80), (int)y, bfs, text);
    if (button(ctx, minusA, "-")) { data->pendingUiScale = fmaxf(0.5f, data->pendingUiScale - 0.1f); }
    if (button(ctx, plusA, "+")) { data->pendingUiScale = fminf(2.5f, data->pendingUiScale + 0.1f); }
    if (button(ctx, applyA, "Apply")) { ctx->uiScale = data->pendingUiScale; }

    y += rowH + 12;
    // Text Scale row
    DrawText("Text Scale", (int)x, (int)y, bfs, text);
    Rectangle minusB = makeButton(x + labelW, y - 4, btnW, rowH);
    Rectangle plusB = makeButton(x + labelW + btnW + 6, y - 4, btnW, rowH);
    Rectangle applyB = makeButton(x + labelW + 2*btnW + 12, y - 4, 60, rowH);
    char txVal[32]; sprintf(txVal, "%.2f", data->pendingTextScale);
    DrawText(txVal, (int)(x + labelW + 2*btnW + 80), (int)y, bfs, text);
    if (button(ctx, minusB, "-")) { data->pendingTextScale = fmaxf(0.5f, data->pendingTextScale - 0.1f); }
    if (button(ctx, plusB, "+")) { data->pendingTextScale = fminf(2.5f, data->pendingTextScale + 0.1f); }
    if (button(ctx, applyB, "Apply")) { ctx->textScale = data->pendingTextScale; }
    
    // Fullscreen option
    y += rowH + 12;
    DrawText("Fullscreen", (int)x, (int)y, bfs, text);
    Rectangle toggleC = makeButton(x + labelW, y - 4, 80, rowH);
    Rectangle applyC = makeButton(x + labelW + 86, y - 4, 60, rowH);
    const char *fsLabel = data->pendingFullscreen ? "On" : "Off";
    if (button(ctx, toggleC, fsLabel)) {
        data->pendingFullscreen = !data->pendingFullscreen;
    }
    if (button(ctx, applyC, "Apply")) {
        bool isFs = IsWindowState(FLAG_FULLSCREEN_MODE);
        if (data->pendingFullscreen != isFs) {
            ToggleFullscreen();
        }
        // After toggling, update context dimensions
        ctx->screenWidth = GetScreenWidth();
        ctx->screenHeight = GetScreenHeight();
    }
}


