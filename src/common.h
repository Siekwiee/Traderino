// common.h
#ifndef COMMON_H
#define COMMON_H

#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Forward declare to avoid circular include
struct StateManager;

// Shared constants
#define CELL_SIZE 64.0f
#define MAX_APPS 16
#define MAX_WINDOWS 16
#define TASKBAR_HEIGHT 40.0f
#define WINDOW_TITLE_HEIGHT 24.0f

typedef struct InputState {
    Vector2 mouse;        // screen-space mouse
    Vector2 mouseWorld;   // world-space mouse
    Vector2 mouseDelta;   // screen-space delta
    bool leftDown;
    bool rightDown;
    bool middleDown;
    bool leftPressed;
    bool rightPressed;
    bool middlePressed;
    bool homePressed;     // H key
    float wheelDelta;
} InputState;

typedef struct GameContext {
    bool isRunning;
    int screenWidth;
    int screenHeight;
    Camera2D camera;
    InputState input;
    struct StateManager *stateManager;
    // UI scaling factors
    float uiScale;    // scales sizes like title bar/taskbar heights
    float textScale;  // scales font sizes
} GameContext;

// Window/App Management
typedef struct AppWindow {
    Rectangle bounds;
    const char *title;
    int appId;
    bool isActive;
    bool isMinimized;
    bool isDragging;
    Vector2 dragOffset;
} AppWindow;

typedef struct App {
    int id;
    const char *name;
    const char *displayName;
    bool isOpen;
    AppWindow *window;
    void *componentData;
    
    // App lifecycle
    void (*Init)(void *component, GameContext *ctx);
    void (*Update)(void *component, GameContext *ctx, float dt);
    void (*Render)(void *component, GameContext *ctx, AppWindow *window);
    void (*Destroy)(void *component);
} App;

// Add any other common includes here

#endif // COMMON_H