#include "ui.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PX0 92.f                 // Bildschirm zwischen den beiden Controllern
#define PX1 1188.f
#define LX 148.f
#define RX 1132.f
#define TILE 236.f
#define SMALL 176.f
#define GAP 28.f
#define ROW_Y 318.f
#define INK 0xF7F8FAFFu
#define DIM 0xB4BAC6FFu
#define CYAN 0x3FD4FFFFu
#define RED 0xFF4B3EFFu
#define GREEN 0x3ED598FFu
#define PANEL 0x1B1D24FFu

static const struct { Col l, r; } THEME[THEMES] = {
    { 0x0AB9E6FF, 0xFF3C28FF }, { 0x1EDC5AFF, 0xFF3C8CFF }, { 0xEDEDF0FF, 0xEDEDF0FF }, { 0x6A6F7AFF, 0x6A6F7AFF } };
static uint32_t *bg_a, *bg_b;

bool ui_init(Ui* u) {
    bg_a = malloc(SCR_W * SCR_H * 4); bg_b = malloc(SCR_W * SCR_H * 4);
    u->bg_for = -2; u->bg_in = 1;
    return bg_a && bg_b;
}
void ui_exit(void) { free(bg_a); free(bg_b); bg_a = bg_b = NULL; }

static float ease(float t) { t = t < 0 ? 0 : t > 1 ? 1 : t; return 1 - (1 - t) * (1 - t) * (1 - t); }
void ui_tick(Ui* u, float dt) {
    u->t += dt;
    if (u->screen == SC_MAIN && u->intro < 1) u->intro = fminf(1, u->intro + dt * 2.2f);
    const float d = u->sel - u->pos;
    u->pos = fabsf(d) < .002f ? u->sel : u->pos + d * (1 - expf(-dt * 15));
    if (u->modal) u->modal_in = fminf(1, u->modal_in + dt * 5); else u->modal_in = 0;
    if (u->bg_in < 1) u->bg_in = fminf(1, u->bg_in + dt * 3.5f);
}

// ---- Hintergrund: stark weichgezeichnetes Cover des gewaehlten Spiels ----
#define BW 32
#define BH 21
static void make_bg(uint32_t* out, const App* a, uint32_t* back) {
    static float c[BH][BW][3], t[BH][BW][3];
    for (int y = 0; y < BH; y++) for (int x = 0; x < BW; x++) {
        float s[3] = { 54, 60, 78 };
        if (a && a->icon) {
            s[0] = s[1] = s[2] = 0; int n = 0;
            const int x0 = x * a->iw / BW, x1 = (x + 1) * a->iw / BW, oy = a->ih / 6, hh = a->ih * 2 / 3, y0 = oy + y * hh / BH, y1 = oy + (y + 1) * hh / BH;
            for (int j = y0; j <= y1 && j < a->ih; j += 2) for (int i = x0; i <= x1 && i < a->iw; i += 2) {
                const uint32_t p = a->icon[j * a->iw + i]; s[0] += p & 255; s[1] += p >> 8 & 255; s[2] += p >> 16 & 255; n++;
            }
            if (n) for (int k = 0; k < 3; k++) s[k] /= n;
        }
        memcpy(c[y][x], s, sizeof(s));
    }
    for (int it = 0; it < 5; it++) {
        for (int y = 0; y < BH; y++) for (int x = 0; x < BW; x++) for (int k = 0; k < 3; k++) {
            const int l = x ? x - 1 : 0, r = x < BW - 1 ? x + 1 : x; t[y][x][k] = (c[y][l][k] + 2 * c[y][x][k] + c[y][r][k]) / 4; }
        for (int y = 0; y < BH; y++) for (int x = 0; x < BW; x++) for (int k = 0; k < 3; k++) {
            const int l = y ? y - 1 : 0, r = y < BH - 1 ? y + 1 : y; c[y][x][k] = (t[l][x][k] + 2 * t[y][x][k] + t[r][x][k]) / 4; }
    }
    static int fxi[SCR_W]; static float fxf[SCR_W];
    for (int x = 0; x < SCR_W; x++) { const float u = fmaxf(0, (x - PX0) / (PX1 - PX0) * (BW - 1)); const int i = u >= BW - 1 ? BW - 2 : (int)u; fxi[x] = i; fxf[x] = fminf(1, u - i); }
    static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } }; // gegen Farbstufen
    for (int y = 0; y < SCR_H; y++) {
        const float v = (float)y / (SCR_H - 1) * (BH - 1); const int j = v >= BH - 1 ? BH - 2 : (int)v; const float f = v - j;
        const float keep = .46f - .30f * y / SCR_H; float line[BW][3]; // unten dunkler, damit Text gut lesbar ist
        for (int x = 0; x < BW; x++) for (int k = 0; k < 3; k++) line[x][k] = (c[j][x][k] * (1 - f) + c[j + 1][x][k] * f) * keep;
        const float base[3] = { 22 * (1 - keep), 23 * (1 - keep), 29 * (1 - keep) };
        uint32_t* p = out + y * SCR_W;
        for (int x = (int)PX0; x < (int)PX1; x++) {
            const int i = fxi[x]; const float g = fxf[x], d = bayer[y & 3][x & 3] / 16.f;
            const int r = (int)(line[i][0] + (line[i + 1][0] - line[i][0]) * g + base[0] + d);
            const int q = (int)(line[i][1] + (line[i + 1][1] - line[i][1]) * g + base[1] + d);
            const int b = (int)(line[i][2] + (line[i + 1][2] - line[i][2]) * g + base[2] + d);
            p[x] = (uint32_t)r | (uint32_t)q << 8 | (uint32_t)b << 16 | 0xFF000000u;
        }
        for (int x = 0; x < (int)PX0; x++) p[x] = 0xFF0C0A0Au;
        for (int x = (int)PX1; x < SCR_W; x++) p[x] = 0xFF0C0A0Au;
    }
    (void)back;
}
static void draw_bg(Ui* u) {
    const int want = u->screen == SC_MAIN && u->napps ? u->sel : -1;
    if (want != u->bg_for) {
        uint32_t* s = bg_a; bg_a = bg_b; bg_b = s;
        make_bg(bg_b, want >= 0 ? &u->apps[want] : NULL, NULL);
        u->bg_in = u->bg_for == -2 ? 1 : 0; u->bg_for = want;
    }
    gfx_noclip(); gfx_alpha(1); gfx_blit(bg_b);
    if (u->bg_in < 1) { gfx_alpha(1 - u->bg_in); gfx_image(bg_a, SCR_W, SCR_H, (Rect){ 0, 0, SCR_W, SCR_H }, 0); gfx_alpha(1); }
}

// ---- Controller links und rechts ----
static bool light(Col c) { return (c >> 24) * 3 + (c >> 16 & 255) * 6 + (c >> 8 & 255) > 1900; }
static void cbtn(Ui* u, float x, float y, float r, uint32_t bit, const char* s) {
    const bool on = u->held & bit;
    gfx_circle(x, y + 2, r + 1, 0x00000038);
    gfx_circle(x, y, r, on ? 0xFFFFFFFF : 0x23252BFF);
    if (s) gfx_text(F_BLACK, 17, x, y, AL_CENTER, on ? 0x23252BFF : INK, s);
}
static void arrow(float x, float y, int dir, float s, Col c) {
    static const float D[4][2] = { { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 } };
    const float dx = D[dir][0], dy = D[dir][1];
    gfx_line(x + dx * s, y + dy * s, x - dx * s * .5f + dy * s, y - dy * s * .5f + dx * s, 2.6f, c);
    gfx_line(x + dx * s, y + dy * s, x - dx * s * .5f - dy * s, y - dy * s * .5f - dx * s, 2.6f, c);
}
static void stick(float x, float y, float dx, float dy) {
    gfx_circle(x, y, 31, 0x00000030); gfx_circle(x, y, 28, 0x17181CFF);
    gfx_circle(x + dx, y + dy + 1, 22, 0x0D0E11FF); gfx_circle(x + dx, y + dy, 21, 0x2C2E36FF); gfx_ring((Rect){ x + dx - 15, y + dy - 15, 30, 30 }, 15, 2, 0x3B3E48FF);
}
static void draw_pads(Ui* u) {
    const Col l = THEME[u->theme].l, r = THEME[u->theme].r;
    gfx_round4((Rect){ 0, 0, PX0 - 6, SCR_H }, 58, 6, 6, 58, l);
    gfx_round4((Rect){ PX1 + 6, 0, SCR_W - PX1 - 6, SCR_H }, 6, 58, 58, 6, r);
    gfx_rect((Rect){ PX0 - 14, 0, 8, SCR_H }, 0x00000022); gfx_rect((Rect){ PX1 + 6, 0, 8, SCR_H }, 0x00000022);
    gfx_rect((Rect){ PX0 - 6, 0, 6, SCR_H }, 0x0A0A0CFF); gfx_rect((Rect){ PX1, 0, 6, SCR_H }, 0x0A0A0CFF);
    const float cx = 40, dx = SCR_W - 40;
    const uint32_t h = u->held;
    stick(cx, 196, ((h & BT_RIGHT) ? 5 : 0) - ((h & BT_LEFT) ? 5 : 0), ((h & BT_DOWN) ? 5 : 0) - ((h & BT_UP) ? 5 : 0));
    static const uint32_t DB[4] = { BT_UP, BT_DOWN, BT_LEFT, BT_RIGHT }; static const float DP[4][2] = { { 0, -21 }, { 0, 21 }, { -21, 0 }, { 21, 0 } };
    for (int i = 0; i < 4; i++) { cbtn(u, cx + DP[i][0], 372 + DP[i][1], 11, DB[i], NULL); arrow(cx + DP[i][0], 372 + DP[i][1], i, 4, (h & DB[i]) ? 0x23252BFF : INK); }
    static const uint32_t AB[4] = { BT_X, BT_B, BT_Y, BT_A }; static const char* AN[4] = { "X", "B", "Y", "A" };
    for (int i = 0; i < 4; i++) cbtn(u, dx + DP[i][0], 196 + DP[i][1], 12, AB[i], AN[i]);
    stick(dx, 372, 0, 0);
    const Col ml = light(l) ? 0x23252BFF : 0x1A1B20FF, mr = light(r) ? 0x23252BFF : 0x1A1B20FF;
    gfx_line(cx + 6, 96, cx + 22, 96, 6, (h & BT_MINUS) ? 0xFFFFFFFF : ml);
    gfx_line(dx - 22, 96, dx - 6, 96, 6, (h & BT_PLUS) ? 0xFFFFFFFF : mr); gfx_line(dx - 14, 88, dx - 14, 104, 6, (h & BT_PLUS) ? 0xFFFFFFFF : mr);
    gfx_round((Rect){ cx + 2, 478, 22, 22 }, 5, 0x00000048); gfx_circle(dx - 13, 489, 12, 0x00000048);
}

// ---- Bausteine ----
static void key(float x, float y, const char* s) {
    if (s[0] == '+' || s[0] == '-') {
        gfx_circle(x, y, 15, INK); gfx_line(x - 6, y, x + 6, y, 3.4f, PANEL);
        if (s[0] == '+') gfx_line(x, y - 6, x, y + 6, 3.4f, PANEL);
    } else { gfx_circle(x, y, 15, INK); gfx_text(F_BLACK, 20, x, y, AL_CENTER, PANEL, s); }
}
static void check(float x, float y, float s, float th, Col c) { gfx_line(x - s * .55f, y + s * .02f, x - s * .12f, y + s * .42f, th, c); gfx_line(x - s * .12f, y + s * .42f, x + s * .6f, y - s * .42f, th, c); }
static void down(float x, float y, float s, float th, Col c) { gfx_line(x, y - s * .6f, x, y + s * .3f, th, c); gfx_line(x - s * .42f, y - s * .08f, x, y + s * .34f, th, c); gfx_line(x + s * .42f, y - s * .08f, x, y + s * .34f, th, c); gfx_line(x - s * .5f, y + s * .68f, x + s * .5f, y + s * .68f, th, c); }
static void bang(float x, float y, float s, Col c) { gfx_line(x, y - s * .55f, x, y + s * .1f, s * .28f, c); gfx_circle(x, y + s * .55f, s * .17f, c); }
static Col state_col(const App* a) { return app_affected(a) ? RED : GREEN; }
static void badge(const App* a, float x, float y, float r) {
    gfx_circle(x, y, r + 4, 0x15161BFF); gfx_circle(x, y, r, state_col(a));
    if (app_pending(a)) down(x, y, r * .8f, r * .2f, 0xFFFFFFFF); else if (app_affected(a)) bang(x, y, r, 0xFFFFFFFF); else check(x, y, r * .9f, r * .24f, 0x10261DFF);
}
static float chip(float right, const char* s, Col dot) {
    const float w = gfx_text_w(F_BOLD, 19, s) + 48;
    gfx_round((Rect){ right - w, 26, w, 36 }, 18, 0x0000004D); gfx_circle(right - w + 21, 44, 5.5f, dot);
    gfx_text(F_BOLD, 19, right - w + 34, 44, AL_LEFT, INK, s);
    return right - w - 10;
}
static void cover(const App* a, Rect r, float rad) {
    if (a->icon) { gfx_image(a->icon, a->iw, a->ih, r, rad); return; }
    gfx_round(r, rad, 0x343844FF);
    char c[5] = "?"; const unsigned char* p = (const unsigned char*)a->name; int n = p[0] >= 0xF0 ? 4 : p[0] >= 0xE0 ? 3 : p[0] >= 0xC0 ? 2 : 1;
    if (p[0]) { memcpy(c, p, n); c[n] = 0; }
    gfx_text(F_BLACK, r.w * .42f, r.x + r.w / 2, r.y + r.h / 2, AL_CENTER, DIM, c);
}
// Kacheln: Die Auswahl wandert erst nach rechts, dann rollt die Reihe.
static Rect tile_rect(const Ui* u, int i) {
    const float step = SMALL + GAP, d = i - u->pos, k = fminf(fabsf(d), 1), s = TILE + (SMALL - TILE) * k;
    const float ax = LX + fminf(u->pos, 2) * step;
    const float x = d <= 0 ? ax + d * step : d < 1 ? ax + d * (TILE + GAP) : ax + TILE + GAP + (d - 1) * step;
    return (Rect){ x, ROW_Y - s / 2, s, s };
}
static void header(Ui* u) {
    gfx_text(F_BLACK, 28, LX, 44, AL_LEFT, INK, u->L->app);
    if (u->screen != SC_MAIN) return;
    float x = RX;
    if (u->plane_known) x = chip(x, u->plane ? u->L->plane_on : u->L->plane_off, u->plane ? GREEN : 0xFFB02EFF);
    x = chip(x, u->autoupd ? u->L->auto_on : u->L->auto_off, u->autoupd ? 0xFFB02EFF : GREEN);
    chip(x, u->L->emummc, GREEN);
}
typedef struct { const char* k; const char* s; Action a; } Hint;
static int hints(const Ui* u, Hint* h) {
    int n = 0;
    if (u->screen == SC_MAIN && u->napps) { h[n++] = (Hint){ "Y", u->L->all, ACT_ALL }; h[n++] = (Hint){ "X", u->L->undo, ACT_UNDO }; }
    if (u->screen != SC_LOADING) { h[n++] = (Hint){ "-", u->L->color, ACT_COLOR }; h[n++] = (Hint){ "+", u->L->quit, ACT_QUIT }; }
    return n;
}
static Rect hint_rect(const Ui* u, int i) { // rechtsbuendig, der letzte ganz rechts
    Hint h[4]; const int n = hints(u, h); float x = RX;
    for (int k = n - 1; k >= 0; k--) { const float w = 40 + gfx_text_w(F_BOLD, 22, h[k].s); x -= w; if (k == i) return (Rect){ x, 652, w, 48 }; x -= 34; }
    return (Rect){ 0, 0, 0, 0 };
}
static void footer(Ui* u) {
    gfx_rect((Rect){ LX - 24, 640, RX - LX + 48, 2 }, 0xFFFFFF38);
    Hint h[4]; const int n = hints(u, h);
    for (int i = 0; i < n; i++) { const Rect r = hint_rect(u, i); key(r.x + 15, 676, h[i].k); gfx_text(F_BOLD, 22, r.x + 40, 676, AL_LEFT, INK, h[i].s); }
    if (u->screen == SC_MAIN && u->napps) {
        int c = 0; for (int i = 0; i < u->napps; i++) c += app_affected(&u->apps[i]);
        char b[64]; if (c > 1) snprintf(b, sizeof(b), u->L->countn, c); else snprintf(b, sizeof(b), "%s", c ? u->L->count1 : u->L->count0);
        gfx_text(F_BOLD, 22, LX, 676, AL_LEFT, DIM, b);
    }
}
static Rect cta_rect(const Ui* u) { const float w = 84 + gfx_text_w(F_BLACK, 26, u->L->hide); return (Rect){ RX - w, 518, w, 64 }; }

static void version_text(const Ui* u, const App* a, char* b, size_t n, uint32_t v, bool installed) {
    char r[32]; snprintf(r, sizeof(r), u->L->rev, v >> 16);
    if (installed && a->ver[0]) snprintf(b, n, "%s  (%s)", a->ver, r); else snprintf(b, n, "%s", r);
}
static void draw_main(Ui* u) {
    const float in = ease(u->intro);
    if (!u->napps) {
        gfx_text(F_BLACK, 40, (PX0 + PX1) / 2, 300, AL_CENTER, INK, u->L->t_empty);
        gfx_wrap(F_BOLD, 24, (Rect){ 330, 340, 620, 0 }, 34, AL_CENTER, DIM, u->L->b_empty); return;
    }
    gfx_clip((Rect){ PX0, 0, PX1 - PX0, SCR_H });
    for (int pass = 0; pass < 2; pass++) for (int i = 0; i < u->napps; i++) {
        if ((i == u->sel) != (pass == 1)) continue;
        Rect r = tile_rect(u, i); r.x += (1 - in) * (90 + 50 * i); 
        if (r.x > PX1 + 20 || r.x + r.w < PX0 - 20) continue;
        gfx_alpha(in);
        const float f = 1 - fminf(fabsf(i - u->pos), 1);
        gfx_shadow((Rect){ r.x, r.y + 10, r.w, r.h }, 14, 22, 0x00000070);
        if (f > .01f) {
            const float p = .5f + .5f * sinf(u->t * 3.4f), o = 9 * f;
            gfx_ring((Rect){ r.x - o, r.y - o, r.w + 2 * o, r.h + 2 * o }, 17, 5, gfx_a(gfx_mix(0x18B4F0FF, 0x8FF0FFFF, p), f));
        }
        cover(&u->apps[i], r, 10);
        badge(&u->apps[i], r.x + r.w - 6, r.y + 6, 15 + 4 * f);
    }
    gfx_noclip(); gfx_alpha(in);
    const App* a = &u->apps[u->sel]; const Rect r = tile_rect(u, u->sel);
    const float tw = fminf(gfx_text_w(F_BLACK, 30, a->name), 700), tx = fmaxf(LX, fminf(r.x - 4, RX - tw));
    gfx_text_fit(F_BLACK, 30, tx, 142, 700, AL_LEFT, CYAN, a->name);
    // Zustand des gewaehlten Spiels
    const bool aff = app_affected(a), pend = app_pending(a); const Lang* L = u->L;
    const float maxw = aff ? cta_rect(u).x - LX - 30 : RX - LX;
    gfx_text_fit(F_BLACK, 34, LX, 500, maxw, AL_LEFT, INK, pend ? L->s_download : aff ? L->s_update : L->s_ok);
    gfx_text_fit(F_BOLD, 23, LX, 538, maxw, AL_LEFT, DIM, pend ? L->d_download : aff ? L->d_update : L->d_ok);
    char b[96]; version_text(u, a, b, sizeof(b), a->installed, true);
    float x = LX; const float y = 588;
    gfx_text(F_BOLD, 21, x, y, AL_LEFT, DIM, L->installed); x += gfx_text_w(F_BOLD, 21, L->installed) + 12;
    gfx_text(F_BLACK, 21, x, y, AL_LEFT, INK, b); x += gfx_text_w(F_BLACK, 21, b) + 36;
    const uint32_t k = a->known > a->launch ? a->known : a->launch;
    if (k > a->installed) version_text(u, a, b, sizeof(b), k, false); else snprintf(b, sizeof(b), "%s", L->newer_none);
    gfx_text(F_BOLD, 21, x, y, AL_LEFT, DIM, L->known); x += gfx_text_w(F_BOLD, 21, L->known) + 12;
    gfx_text(F_BLACK, 21, x, y, AL_LEFT, k > a->installed ? 0xFF8A80FF : INK, b);
    if (aff) {
        const Rect c = cta_rect(u); gfx_shadow((Rect){ c.x, c.y + 6, c.w, c.h }, 32, 14, 0x00000060); gfx_round(c, 32, RED);
        key(c.x + 34, c.y + 32, "A"); gfx_text(F_BLACK, 26, c.x + 58, c.y + 32, AL_LEFT, 0xFFFFFFFF, L->hide);
    }
    gfx_alpha(1);
}
static void draw_loading(Ui* u) {
    const float cx = (PX0 + PX1) / 2, w = 420, f = u->napps ? (float)u->loaded / u->napps : 0;
    for (int i = 0; i < 3; i++) { // drei Kacheln huepfen nacheinander
        const float p = fmaxf(0, sinf(u->t * 5 - i * .7f)), y = 292 - 26 * p; const Col c = i == 0 ? THEME[u->theme].l : i == 2 ? THEME[u->theme].r : INK;
        gfx_round((Rect){ cx - 100 + i * 70, y, 60, 60 }, 12, c);
    }
    gfx_text(F_BLACK, 32, cx, 414, AL_CENTER, INK, u->L->loading);
    gfx_round((Rect){ cx - w / 2, 452, w, 10 }, 5, 0xFFFFFF2E); if (f > 0) gfx_round((Rect){ cx - w / 2, 452, fmaxf(10, w * f), 10 }, 5, CYAN);
}
static void draw_stop(Ui* u, const char* t, const char* b, uint32_t code) {
    const float cx = (PX0 + PX1) / 2;
    gfx_circle(cx, 226, 52, 0xFFB02EFF); bang(cx, 226, 44, 0x2B1C00FF);
    gfx_text(F_BLACK, 40, cx, 332, AL_CENTER, INK, t);
    const int n = gfx_wrap(F_BOLD, 25, (Rect){ cx - 360, 370, 720, 0 }, 36, AL_CENTER, DIM, b);
    if (code) { char s[48]; snprintf(s, sizeof(s), u->L->code, code); gfx_text(F_BOLD, 22, cx, 370 + 36 * n + 30, AL_CENTER, INK, s); }
}
static const Rect MBOX = { 300, 178, 680, 364 };
static Rect mbtn(int i, bool two) { return two ? (Rect){ 640 - 300 + i * 306, 452, 294, 62 } : (Rect){ 640 - 147, 452, 294, 62 }; }
static void draw_modal(Ui* u) {
    if (!u->modal) return;
    const Lang* L = u->L; const float e = ease(u->modal_in), dy = (1 - e) * 26; const bool two = u->modal != MO_RESULT;
    const char *t = L->t_all, *b = L->b_all; int icon = 0; char extra[64] = "";
    if (u->modal == MO_UNDO) { t = L->t_undo; b = L->b_undo; }
    if (u->modal == MO_RESULT) switch (u->res.kind) {
        case R_DONE: t = L->t_done; b = u->res.downloads ? L->b_done_dl : L->b_done; icon = 1; break;
        case R_NOTHING: t = L->t_nothing; b = L->b_nothing; icon = 1; break;
        case R_PARTIAL: t = L->t_partial; b = L->b_partial; icon = 2; break;
        case R_RESTORED: t = L->t_restored; b = L->b_restored; icon = 1; break;
        case R_NO_BACKUP: t = L->t_nobak; b = L->b_nobak; icon = 2; break;
        case R_BAD_BACKUP: t = L->t_badbak; b = L->b_badbak; icon = 2; break;
        case R_BACKUP_FAILED: t = L->t_fail; b = L->b_bakfail; icon = 2; break;
        case R_LIST_FAILED: t = L->t_fail; b = L->b_listfail; icon = 2; break;
        case R_WRITE_FAILED: t = L->t_fail; b = L->b_writefail; icon = 2; break;
    }
    if (u->modal == MO_RESULT && u->res.code) snprintf(extra, sizeof(extra), L->code, u->res.code);
    gfx_alpha(e); gfx_rect((Rect){ PX0, 0, PX1 - PX0, SCR_H }, 0x08090CB8);
    gfx_shadow((Rect){ MBOX.x, MBOX.y + dy + 14, MBOX.w, MBOX.h }, 24, 40, 0x000000A0);
    gfx_round((Rect){ MBOX.x, MBOX.y + dy, MBOX.w, MBOX.h }, 22, 0x2A2D37FF);
    float y = MBOX.y + dy + (icon ? 62 : 74);
    if (icon) { gfx_circle(640, y, 32, icon == 1 ? GREEN : 0xFFB02EFF); if (icon == 1) check(640, y, 28, 7, 0x10261DFF); else bang(640, y, 28, 0x2B1C00FF); y += 64; }
    gfx_text_fit(F_BLACK, 33, 640, y, 620, AL_CENTER, INK, t);
    const int n = gfx_wrap(F_BOLD, 23, (Rect){ 350, y + 30, 580, 0 }, 32, AL_CENTER, 0xCDD2DCFF, b);
    if (extra[0]) gfx_text(F_BOLD, 20, 640, y + 30 + 32 * n + 16, AL_CENTER, DIM, extra);
    for (int i = 0; i < (two ? 2 : 1); i++) {
        Rect r = mbtn(i, two); r.y += dy; const bool main = !two || i == 1; const char* s = !two ? L->ok : i ? L->yes : L->back;
        gfx_round(r, 31, main ? 0x18B4F0FF : 0x434856FF);
        const float w = gfx_text_w(F_BLACK, 24, s) + 42, x = r.x + (r.w - w) / 2; const Col c = main ? 0x04202CFF : INK;
        key(x + 15, r.y + 31, main ? "A" : "B"); gfx_text(F_BLACK, 24, x + 42, r.y + 31, AL_LEFT, c, s);
    }
    gfx_alpha(1);
}
void ui_draw(Ui* u) {
    draw_bg(u); header(u);
    switch (u->screen) {
        case SC_LOADING: draw_loading(u); break;
        case SC_MAIN: draw_main(u); break;
        case SC_BLOCKED: draw_stop(u, u->L->t_sys, u->L->b_sys, 0); break;
        case SC_ERROR: draw_stop(u, u->L->t_err, u->L->b_err, u->err); break;
    }
    footer(u); draw_modal(u); draw_pads(u);
}
static bool hit(Rect r, float x, float y, float m) { return x >= r.x - m && x < r.x + r.w + m && y >= r.y - m && y < r.y + r.h + m; }
Action ui_tap(Ui* u, float x, float y) {
    if (u->modal) {
        const bool two = u->modal != MO_RESULT;
        if (hit(mbtn(two ? 1 : 0, two), x, y, 6)) return ACT_OK;
        return two && hit(mbtn(0, true), x, y, 6) ? ACT_BACK : ACT_NONE;
    }
    Hint h[4]; const int n = hints(u, h);
    for (int i = 0; i < n; i++) if (hit(hint_rect(u, i), x, y, 8)) return h[i].a;
    if (u->screen != SC_MAIN || !u->napps) return ACT_NONE;
    if (app_affected(&u->apps[u->sel]) && hit(cta_rect(u), x, y, 6)) return ACT_HIDE;
    for (int i = 0; i < u->napps; i++) if (x > PX0 && x < PX1 && hit(tile_rect(u, i), x, y, 6)) { u->sel = i; break; }
    return ACT_NONE;
}
