#pragma once
#include "gfx.h"
#include "model.h"
#include "lang.h"
typedef enum { SC_LOADING, SC_MAIN, SC_BLOCKED, SC_ERROR } Screen;
typedef enum { MO_NONE, MO_ALL, MO_UNDO, MO_RESULT } Modal;
typedef enum { ACT_NONE, ACT_HIDE, ACT_ALL, ACT_UNDO, ACT_COLOR, ACT_QUIT, ACT_BACK, ACT_OK } Action;
enum { BT_A = 1, BT_B = 2, BT_X = 4, BT_Y = 8, BT_UP = 16, BT_DOWN = 32, BT_LEFT = 64, BT_RIGHT = 128, BT_PLUS = 256, BT_MINUS = 512 };
#define THEMES 4
typedef struct {
    const Lang* L; Screen screen; Modal modal; ApplyResult res; uint32_t err;
    App* apps; int napps, loaded, sel;
    bool plane_known, plane, autoupd;
    int theme; uint32_t held;            // gehaltene Tasten leuchten am Controller
    float t, pos, modal_in, bg_in, intro; int bg_for;
} Ui;
bool ui_init(Ui* u);
void ui_exit(void);
void ui_tick(Ui* u, float dt);
void ui_draw(Ui* u);
Action ui_tap(Ui* u, float x, float y);  // Antippen; waehlt auch Spiele aus
