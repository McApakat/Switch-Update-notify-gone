// Zeichnet die echte Oberflaeche am PC mit erfundenen Beispielspielen und speichert PPM-Bilder.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
static uint32_t px[SCR_W * SCR_H];
static uint8_t* rd(const char* p, size_t* n) { FILE* f = fopen(p, "rb"); if (!f) { perror(p); exit(1); } fseek(f, 0, 2); *n = ftell(f); rewind(f); uint8_t* b = malloc(*n); if (fread(b, 1, *n, f) != *n) exit(1); fclose(f); return b; }
static void save(const char* n) { FILE* f = fopen(n, "wb"); fprintf(f, "P6 %d %d 255\n", SCR_W, SCR_H); for (int i = 0; i < SCR_W * SCR_H; i++) fwrite(&px[i], 1, 3, f); fclose(f); }
static void shot(Ui* u, const char* dir, const char* n) { char b[256]; for (int i = 0; i < 90; i++) { ui_tick(u, 1 / 30.f); ui_draw(u); } snprintf(b, sizeof(b), "%s/%s.ppm", dir, n); save(b); }
int main(int c, char** v) {
    const char* dir = c > 1 ? v[1] : "."; size_t n;
    gfx_init(rd("assets/font_bold.ttf", &n), rd("assets/font_black.ttf", &n)); gfx_target(px);
    static App a[6] = {
        { .id = 1, .installed = 3 << 16, .known = 4 << 16, .name = "Kometenpost", .ver = "1.0.3" }, { .id = 2, .installed = 1 << 16, .name = "Pilzgarten", .ver = "1.1.0" },
        { .id = 3, .installed = 2 << 16, .known = 5 << 16, .flags = F_DOWNLOADING, .name = "Tiefseefunk: Signale aus der Dämmerung", .ver = "2.0.1" }, { .id = 4, .installed = 0, .name = "Kartonstadt", .ver = "1.0.0" },
        { .id = 5, .installed = 6 << 16, .known = 7 << 16, .name = "Nachtzug 9", .ver = "3.2.0" }, { .id = 6, .installed = 0, .name = "Eisbäcker", .ver = "1.0.0" } };
    const char* f[6] = { "kometenpost", "pilzgarten", "tiefseefunk", "kartonstadt", "nachtzug", "eisbaecker" };
    for (int i = 0; i < 6; i++) { char p[64]; snprintf(p, sizeof(p), "tests/covers/%s.jpg", f[i]); uint8_t* d = rd(p, &n); a[i].icon = gfx_decode(d, n, &a[i].iw, &a[i].ih); }
    static Ui u; u.L = &LANG_DE; u.apps = a; u.napps = 6; u.plane_known = u.plane = true; u.autoupd = true; ui_init(&u);
    u.screen = SC_LOADING; u.loaded = 4; shot(&u, dir, "loading");
    u.screen = SC_MAIN; shot(&u, dir, "main_de");
    u.modal = MO_ALL; shot(&u, dir, "confirm_de"); u.modal = MO_NONE;
    u.sel = 2; u.theme = 1; shot(&u, dir, "download_de"); u.sel = 4; u.theme = 2; u.plane = false; u.L = &LANG_EN; shot(&u, dir, "main_en"); u.plane = true;
    a[0].known = a[0].installed; u.sel = 0; u.theme = 0; u.L = &LANG_DE; u.autoupd = false; u.modal = MO_RESULT; u.res = (ApplyResult){ .kind = R_DONE }; u.held = BT_A; shot(&u, dir, "done_de"); u.held = 0;
    u.modal = MO_NONE; shot(&u, dir, "ok_de");
    u.screen = SC_BLOCKED; shot(&u, dir, "blocked_de"); u.screen = SC_ERROR; u.err = 0x1234; u.L = &LANG_EN; shot(&u, dir, "error_en");
    u.L = &LANG_DE; u.screen = SC_MAIN; u.napps = 0; shot(&u, dir, "empty_de");
    ui_exit(); gfx_exit(); return 0;
}
