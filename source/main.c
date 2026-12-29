// Update-Hinweis weg / Update nag remover - nur fuer die emuMMC.
#include <stdlib.h>
#include <switch.h>
#include "sys.h"
#include "ui.h"
extern const u8 font_bold[], font_black[];
static App apps[MAX_APPS];
static Ui ui;

static uint32_t keys(u64 k) {
    uint32_t o = 0;
    if (k & HidNpadButton_A) o |= BT_A;
    if (k & HidNpadButton_B) o |= BT_B;
    if (k & HidNpadButton_X) o |= BT_X;
    if (k & HidNpadButton_Y) o |= BT_Y;
    if (k & HidNpadButton_AnyUp) o |= BT_UP;
    if (k & HidNpadButton_AnyDown) o |= BT_DOWN;
    if (k & HidNpadButton_AnyLeft) o |= BT_LEFT;
    if (k & HidNpadButton_AnyRight) o |= BT_RIGHT;
    if (k & HidNpadButton_Plus) o |= BT_PLUS;
    if (k & HidNpadButton_Minus) o |= BT_MINUS;
    return o;
}
static void status(void) { ui.plane_known = sys_airplane(&ui.plane); ui.autoupd = sys_auto_update(); }
static void open_modal(Modal m) { ui.modal = m; ui.modal_in = 0; }
static void result(ApplyResult r) { ui.res = r; status(); open_modal(MO_RESULT); }

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    PadState pad; padConfigureInput(1, HidNpadStyleSet_NpadStandard); padInitializeDefault(&pad); hidInitializeTouchScreen();
    Framebuffer fb; if (R_FAILED(framebufferCreate(&fb, nwindowGetDefault(), SCR_W, SCR_H, PIXEL_FORMAT_RGBA_8888, 2))) return 0;
    framebufferMakeLinear(&fb);
    gfx_init(font_bold, font_black);
    const bool pl = R_SUCCEEDED(plInitialize(PlServiceType_User)); // Systemschrift fuer Zeichen, die Nunito nicht hat
    if (pl) for (int i = 0; i < PlSharedFontType_NintendoExt; i++) { PlFontData f; if (R_SUCCEEDED(plGetSharedFontByType(&f, i))) gfx_add_fallback(f.address); }

    ui.L = sys_german() ? &LANG_DE : &LANG_EN; ui.apps = apps; ui.theme = sys_load_theme() % THEMES;
    bool run = ui_init(&ui);
    const SysState st = sys_init(&ui.err);
    if (st == SYS_OK) { ui.napps = sys_list(apps); ui.screen = SC_LOADING; status(); }
    else ui.screen = st == SYS_ORIGINAL ? SC_BLOCKED : SC_ERROR;

    u64 last = armGetSystemTick(); bool touching = false; float tx = 0, ty = 0; int idle = 0, second = 0;
    while (run && appletMainLoop()) {
        padUpdate(&pad);
        const uint32_t down = keys(padGetButtonsDown(&pad)); ui.held = keys(padGetButtons(&pad));
        Action act = ACT_NONE;
        HidTouchScreenState ts = { 0 }; hidGetTouchScreenStates(&ts, 1);
        if (ts.count > 0) { tx = ts.touches[0].x; ty = ts.touches[0].y; touching = true; }
        else if (touching) { touching = false; act = ui_tap(&ui, tx, ty); idle = 0; }
        if (down) idle = 0;

        if (ui.screen == SC_LOADING) { // ein Spiel pro Bild, damit die Anzeige lebt
            if (ui.loaded < ui.napps) sys_details(&apps[ui.loaded++]);
            else { sys_refresh(apps, ui.napps); ui.screen = SC_MAIN; for (int i = ui.napps - 1; i >= 0; i--) if (app_affected(&apps[i])) ui.sel = i; ui.pos = ui.sel; }
        }
        if (!act && ui.modal) { if (down & BT_A) act = ACT_OK; else if (down & BT_B) act = ui.modal == MO_RESULT ? ACT_OK : ACT_BACK; }
        else if (!act) {
            const bool list = ui.screen == SC_MAIN && ui.napps;
            if (down & BT_PLUS) act = ACT_QUIT;
            else if (down & BT_MINUS) act = ACT_COLOR;
            else if (list && (down & BT_A)) act = ACT_HIDE;
            else if (list && (down & BT_Y)) act = ACT_ALL;
            else if (list && (down & BT_X)) act = ACT_UNDO;
            else if (list && (down & BT_RIGHT) && ui.sel < ui.napps - 1) ui.sel++;
            else if (list && (down & BT_LEFT) && ui.sel > 0) ui.sel--;
        }
        switch (act) {
            case ACT_QUIT: if (ui.screen != SC_LOADING) run = false; break;
            case ACT_COLOR: ui.theme = (ui.theme + 1) % THEMES; sys_save_theme(ui.theme); break;
            case ACT_HIDE: result(sys_hide(apps, ui.napps, ui.sel)); break;
            case ACT_ALL: open_modal(MO_ALL); break;
            case ACT_UNDO: open_modal(MO_UNDO); break;
            case ACT_BACK: open_modal(MO_NONE); break;
            case ACT_OK:
                if (ui.modal == MO_ALL) result(sys_hide(apps, ui.napps, -1));
                else if (ui.modal == MO_UNDO) result(sys_undo(apps, ui.napps));
                else open_modal(MO_NONE);
                break;
            default: break;
        }
        const u64 now = armGetSystemTick(); float dt = armTicksToNs(now - last) / 1e9f; last = now;
        if (ui.screen == SC_MAIN && ++second >= 90) { second = 0; ui.plane_known = sys_airplane(&ui.plane); }
        ui_tick(&ui, dt > .1f ? .1f : dt);
        u32 stride = 0; u32* px = framebufferBegin(&fb, &stride);
        gfx_target(px); ui_draw(&ui); framebufferEnd(&fb);
        if (++idle > 120) svcSleepThread(25000000ULL); // spart Strom, wenn nichts passiert
    }
    for (int i = 0; i < ui.napps; i++) free(apps[i].icon);
    ui_exit(); gfx_exit(); sys_exit(); if (pl) plExit(); framebufferClose(&fb);
    return 0;
}
