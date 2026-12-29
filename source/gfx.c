#include "gfx.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb_truetype.h"
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STBI_NO_THREAD_LOCALS
#include "stb_image.h"
#pragma GCC diagnostic pop

static uint32_t* T;
static int cx0, cy0, cx1 = SCR_W, cy1 = SCR_H;
static float GA = 1.f;
#define MAX_FONTS 8
static stbtt_fontinfo fonts[MAX_FONTS]; static int nfonts;
typedef struct { uint32_t cp; uint16_t size; uint8_t font; bool used; int16_t w, h, ox, oy; float adv; uint8_t* bmp; } Glyph;
#define NG 4096
static Glyph cache[NG]; static int ncache;

static inline float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
static inline int imax(int a, int b) { return a > b ? a : b; }
static inline int imin(int a, int b) { return a < b ? a : b; }

void gfx_target(uint32_t* px) { T = px; }
void gfx_clip(Rect r) { cx0 = imax(0, (int)r.x); cy0 = imax(0, (int)r.y); cx1 = imin(SCR_W, (int)ceilf(r.x + r.w)); cy1 = imin(SCR_H, (int)ceilf(r.y + r.h)); }
void gfx_noclip(void) { cx0 = cy0 = 0; cx1 = SCR_W; cy1 = SCR_H; }
void gfx_alpha(float a) { GA = clampf(a, 0, 1); }
Col gfx_mix(Col a, Col b, float t) {
    t = clampf(t, 0, 1); Col o = 0;
    for (int s = 0; s < 32; s += 8) { float x = (a >> s) & 255, y = (b >> s) & 255; o |= (Col)(x + (y - x) * t + .5f) << s; }
    return o;
}
Col gfx_a(Col c, float a) { return (c & ~255u) | (Col)((c & 255) * clampf(a, 0, 1) + .5f); }

static inline void blend(uint32_t* p, uint32_t r, uint32_t g, uint32_t b, uint32_t a) { // a: 0..256
    uint32_t d = *p, i = 256 - a;
    uint32_t dr = d & 255, dg = (d >> 8) & 255, db = (d >> 16) & 255;
    *p = ((r * a + dr * i) >> 8) | (((g * a + dg * i) >> 8) << 8) | (((b * a + db * i) >> 8) << 16) | 0xFF000000u;
}
#define SPLIT(c) const uint32_t R = (c) >> 24, G = ((c) >> 16) & 255, B = ((c) >> 8) & 255; const float A = ((c) & 255) * GA * (256.f / 255.f)

void gfx_rect(Rect r, Col c) { gfx_round4(r, 0, 0, 0, 0, c); }
void gfx_round(Rect r, float rad, Col c) { gfx_round4(r, rad, rad, rad, rad, c); }
// Abstand zum Rand eines Rechtecks mit runden Ecken (negativ = innen).
static inline float sd(float px, float py, float hx, float hy, float rad) {
    float qx = fabsf(px) - hx + rad, qy = fabsf(py) - hy + rad;
    float ax = qx > 0 ? qx : 0, ay = qy > 0 ? qy : 0, m = qx > qy ? qx : qy;
    return sqrtf(ax * ax + ay * ay) + (m < 0 ? m : 0) - rad;
}
void gfx_round4(Rect r, float tl, float tr, float br, float bl, Col c) {
    SPLIT(c);
    if (A < .5f || r.w <= 0 || r.h <= 0) return;
    const float lim = (r.w < r.h ? r.w : r.h) * .5f, hx = r.w * .5f, hy = r.h * .5f, mx = r.x + hx, my = r.y + hy;
    tl = fminf(tl, lim); tr = fminf(tr, lim); br = fminf(br, lim); bl = fminf(bl, lim);
    const int y0 = imax(cy0, (int)floorf(r.y)), y1 = imin(cy1, (int)ceilf(r.y + r.h));
    const int x0 = imax(cx0, (int)floorf(r.x)), x1 = imin(cx1, (int)ceilf(r.x + r.w));
    const uint32_t full = (uint32_t)A;
    for (int y = y0; y < y1; y++) {
        const float py = y + .5f - my; const bool top = py < 0;
        const float rl = top ? tl : bl, rr = top ? tr : br;
        const float edge = hy - fabsf(py);
        const int in0 = (int)ceilf(r.x + (edge < rl ? rl : 1) + 1), in1 = (int)floorf(r.x + r.w - (edge < rr ? rr : 1) - 1);
        const bool solid = edge >= 1.f;
        uint32_t* p = T + y * SCR_W;
        for (int x = x0; x < x1; x++) {
            if (solid && x == in0 && in1 > in0) {
                const int e = imin(in1, x1);
                if (full >= 256) { const uint32_t v = R | G << 8 | B << 16 | 0xFF000000u; for (; x < e; x++) p[x] = v; }
                else for (; x < e; x++) blend(p + x, R, G, B, full);
                if (x >= x1) break;
            }
            const float px = x + .5f - mx, d = sd(px, py, hx, hy, px < 0 ? rl : rr);
            const float cov = clampf(.5f - d, 0, 1);
            if (cov > 0) blend(p + x, R, G, B, (uint32_t)(A * cov));
        }
    }
}
void gfx_ring(Rect r, float rad, float th, Col c) {
    SPLIT(c);
    const float hx = r.w * .5f, hy = r.h * .5f, mx = r.x + hx, my = r.y + hy;
    const int y0 = imax(cy0, (int)floorf(r.y)), y1 = imin(cy1, (int)ceilf(r.y + r.h));
    const int x0 = imax(cx0, (int)floorf(r.x)), x1 = imin(cx1, (int)ceilf(r.x + r.w));
    const float band = fmaxf(rad, th) + 2;
    for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) {
        const float px = x + .5f - mx, py = y + .5f - my;
        if (hy - fabsf(py) > band && hx - fabsf(px) > th + 2) { x = imax(x, imin(x1, (int)(mx + hx - th - 3))); if (x >= x1) break; }
        const float d = sd(px, py, hx, hy, rad), cov = clampf(.5f - d, 0, 1) * clampf(d + th + .5f, 0, 1);
        if (cov > 0) blend(T + y * SCR_W + x, R, G, B, (uint32_t)(A * cov));
    }
}
void gfx_shadow(Rect r, float rad, float blur, Col c) {
    SPLIT(c);
    const float hx = r.w * .5f, hy = r.h * .5f, mx = r.x + hx, my = r.y + hy;
    const int y0 = imax(cy0, (int)(r.y - blur)), y1 = imin(cy1, (int)(r.y + r.h + blur));
    const int x0 = imax(cx0, (int)(r.x - blur)), x1 = imin(cx1, (int)(r.x + r.w + blur));
    for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) {
        const float t = clampf(.5f - sd(x + .5f - mx, y + .5f - my, hx, hy, rad) / (2 * blur), 0, 1);
        const float v = t * t * (3 - 2 * t);
        if (v > .004f) blend(T + y * SCR_W + x, R, G, B, (uint32_t)(A * v));
    }
}
void gfx_circle(float x, float y, float rad, Col c) { gfx_round((Rect){ x - rad, y - rad, 2 * rad, 2 * rad }, rad, c); }
void gfx_line(float ax, float ay, float bx, float by, float th, Col c) {
    SPLIT(c);
    const float h = th * .5f, dx = bx - ax, dy = by - ay, l2 = dx * dx + dy * dy;
    const int y0 = imax(cy0, (int)(fminf(ay, by) - h - 1)), y1 = imin(cy1, (int)(fmaxf(ay, by) + h + 2));
    const int x0 = imax(cx0, (int)(fminf(ax, bx) - h - 1)), x1 = imin(cx1, (int)(fmaxf(ax, bx) + h + 2));
    for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) {
        const float px = x + .5f - ax, py = y + .5f - ay, t = l2 > 0 ? clampf((px * dx + py * dy) / l2, 0, 1) : 0;
        const float cov = clampf(h + .5f - hypotf(px - dx * t, py - dy * t), 0, 1);
        if (cov > 0) blend(T + y * SCR_W + x, R, G, B, (uint32_t)(A * cov));
    }
}
void gfx_image(const uint32_t* img, int iw, int ih, Rect r, float rad) {
    const float hx = r.w * .5f, hy = r.h * .5f, mx = r.x + hx, my = r.y + hy;
    const int y0 = imax(cy0, (int)floorf(r.y)), y1 = imin(cy1, (int)ceilf(r.y + r.h));
    const int x0 = imax(cx0, (int)floorf(r.x)), x1 = imin(cx1, (int)ceilf(r.x + r.w));
    const int sx = (int)(iw * 65536.f / r.w), sy = (int)(ih * 65536.f / r.h);
    for (int y = y0; y < y1; y++) {
        int v = (int)((y + .5f - r.y) * sy) - 32768; v = v < 0 ? 0 : v;
        const int v0 = imin(v >> 16, ih - 1), v1 = imin(v0 + 1, ih - 1); const uint32_t fy = (v >> 8) & 255;
        const uint32_t *a = img + v0 * iw, *b = img + v1 * iw;
        const float py = y + .5f - my; const bool mid = hy - fabsf(py) > rad + 1;
        for (int x = x0; x < x1; x++) {
            int u = (int)((x + .5f - r.x) * sx) - 32768; u = u < 0 ? 0 : u;
            const int u0 = imin(u >> 16, iw - 1), u1 = imin(u0 + 1, iw - 1); const uint32_t fx = (u >> 8) & 255;
            #define LERP(p, q, f) ((((p & 0xFF00FF) * (256 - f) + (q & 0xFF00FF) * f) >> 8 & 0xFF00FF) | (((p >> 8 & 0xFF) * (256 - f) + (q >> 8 & 0xFF) * f) & 0xFF00))
            const uint32_t s0 = LERP(a[u0], a[u1], fx), s1 = LERP(b[u0], b[u1], fx), s = LERP(s0, s1, fy);
            const float px = x + .5f - mx;
            float cov = 1; if (!mid || hx - fabsf(px) < 1.5f) cov = clampf(.5f - sd(px, py, hx, hy, rad), 0, 1);
            const uint32_t al = (uint32_t)(256 * GA * cov);
            if (al >= 256) T[y * SCR_W + x] = s | 0xFF000000u; else if (al) blend(T + y * SCR_W + x, s & 255, s >> 8 & 255, s >> 16 & 255, al);
        }
    }
}
void gfx_blit(const uint32_t* f) { memcpy(T, f, SCR_W * SCR_H * 4); }

// ---- Schrift ----
static bool add_font(const uint8_t* d) {
    if (!d || nfonts >= MAX_FONTS) return false;
    const int off = stbtt_GetFontOffsetForIndex(d, 0);
    if (off < 0 || !stbtt_InitFont(&fonts[nfonts], d, off)) return false;
    nfonts++; return true;
}
bool gfx_init(const uint8_t* bold, const uint8_t* black) { return add_font(bold) && add_font(black); }
void gfx_add_fallback(const uint8_t* t) { add_font(t); }
static void drop_cache(void) { for (int i = 0; i < NG; i++) free(cache[i].bmp); memset(cache, 0, sizeof(cache)); ncache = 0; }
void gfx_exit(void) { drop_cache(); nfonts = 0; }
static uint32_t next_cp(const char** s) {
    const uint8_t* p = (const uint8_t*)*s; uint32_t c = *p; int n = 1;
    if (c >= 0xF0) { c &= 7; n = 4; } else if (c >= 0xE0) { c &= 15; n = 3; } else if (c >= 0xC0) { c &= 31; n = 2; }
    else if (c >= 0x80) { *s += 1; return '?'; }
    for (int i = 1; i < n; i++) { if ((p[i] & 0xC0) != 0x80) { *s += i; return '?'; } c = c << 6 | (p[i] & 63); }
    *s += n; return c;
}
static Glyph* glyph(Font f, float size, uint32_t cp) {
    const uint16_t sz = (uint16_t)(size * 4);
    uint32_t h = (cp * 2654435761u ^ sz * 40503u ^ (uint32_t)f * 97u) % NG;
    while (cache[h].used) { if (cache[h].cp == cp && cache[h].size == sz && cache[h].font == f) return &cache[h]; h = (h + 1) % NG; }
    if (ncache > NG * 3 / 4) { drop_cache(); return glyph(f, size, cp); }
    int fi = f, gi = stbtt_FindGlyphIndex(&fonts[f], cp);
    for (int i = 2; !gi && i < nfonts; i++) if ((gi = stbtt_FindGlyphIndex(&fonts[i], cp))) fi = i;
    Glyph* g = &cache[h]; g->used = true; g->cp = cp; g->size = sz; g->font = f; ncache++;
    const float sc = stbtt_ScaleForMappingEmToPixels(&fonts[fi], size);
    int adv, lsb, w = 0, hh = 0, ox = 0, oy = 0; stbtt_GetGlyphHMetrics(&fonts[fi], gi, &adv, &lsb); g->adv = adv * sc;
    uint8_t* b = stbtt_GetGlyphBitmap(&fonts[fi], sc, sc, gi, &w, &hh, &ox, &oy);
    if (b) { g->bmp = malloc((size_t)w * hh + 1); if (g->bmp) { memcpy(g->bmp, b, (size_t)w * hh); g->w = w; g->h = hh; g->ox = ox; g->oy = oy; } stbtt_FreeBitmap(b, NULL); }
    return g;
}
float gfx_text_w(Font f, float size, const char* s) { float w = 0; while (*s) w += glyph(f, size, next_cp(&s))->adv; return w; }
void gfx_text(Font f, float size, float x, float mid, Align al, Col c, const char* s) {
    SPLIT(c);
    if (al) x -= gfx_text_w(f, size, s) * (al == AL_CENTER ? .5f : 1.f);
    const int base = (int)(mid + size * .352f + .5f); // Mitte der Grossbuchstaben
    while (*s) {
        const Glyph* g = glyph(f, size, next_cp(&s));
        if (g->bmp) {
            const int gx = (int)(x + .5f) + g->ox, gy = base + g->oy;
            for (int j = imax(0, cy0 - gy); j < g->h && gy + j < cy1; j++) {
                uint32_t* p = T + (gy + j) * SCR_W; const uint8_t* m = g->bmp + j * g->w;
                for (int i = imax(0, cx0 - gx); i < g->w && gx + i < cx1; i++) if (m[i]) blend(p + gx + i, R, G, B, (uint32_t)(A * m[i] / 255.f));
            }
        }
        x += g->adv;
    }
}
void gfx_text_fit(Font f, float size, float x, float mid, float maxw, Align al, Col c, const char* s) {
    if (gfx_text_w(f, size, s) <= maxw) { gfx_text(f, size, x, mid, al, c, s); return; }
    char b[256]; const char* p = s; float w = gfx_text_w(f, size, "\xE2\x80\xA6"); size_t n = 0;
    while (*p) { const char* q = p; const float a = glyph(f, size, next_cp(&q))->adv; if (w + a > maxw || (size_t)(q - s) > sizeof(b) - 4) break; w += a; p = q; }
    n = (size_t)(p - s); memcpy(b, s, n); while (n && b[n - 1] == ' ') n--;
    memcpy(b + n, "\xE2\x80\xA6", 4); gfx_text(f, size, x, mid, al, c, b);
}
int gfx_wrap(Font f, float size, Rect r, float lh, Align al, Col c, const char* s) {
    char line[256] = ""; int lines = 0; const float ax = al == AL_CENTER ? r.x + r.w / 2 : al == AL_RIGHT ? r.x + r.w : r.x;
    while (*s) {
        const char* e = s; while (*e && *e != ' ' && *e != '\n') e++;
        char t[256]; const size_t L = strlen(line), W = (size_t)(e - s);
        if (L + W + 2 >= sizeof(t)) break;
        memcpy(t, line, L); size_t n = L; if (L && W) t[n++] = ' '; memcpy(t + n, s, W); t[n + W] = 0;
        if (L && gfx_text_w(f, size, t) > r.w) { gfx_text(f, size, ax, r.y + lh * (lines + .5f), al, c, line); lines++; memcpy(line, s, W); line[W] = 0; }
        else memcpy(line, t, n + W + 1);
        if (*e == '\n') { gfx_text(f, size, ax, r.y + lh * (lines + .5f), al, c, line); lines++; line[0] = 0; }
        s = *e ? e + 1 : e;
    }
    if (line[0]) { gfx_text(f, size, ax, r.y + lh * (lines + .5f), al, c, line); lines++; }
    return lines;
}
uint32_t* gfx_decode(const uint8_t* d, size_t n, int* w, int* h) {
    int c; uint8_t* p = stbi_load_from_memory(d, (int)n, w, h, &c, 4);
    if (p && (*w < 8 || *h < 8 || *w > 1024 || *h > 1024)) { stbi_image_free(p); p = NULL; }
    return (uint32_t*)p; // mit free() freigeben
}
