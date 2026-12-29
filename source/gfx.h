// Kleiner Software-Zeichner: Formen, Bilder, Schrift. Laeuft auf Switch und PC.
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#define SCR_W 1280
#define SCR_H 720
typedef uint32_t Col; // 0xRRGGBBAA
typedef struct { float x, y, w, h; } Rect;
typedef enum { F_BOLD, F_BLACK } Font;
typedef enum { AL_LEFT, AL_CENTER, AL_RIGHT } Align;

bool gfx_init(const uint8_t* bold, const uint8_t* black);
void gfx_add_fallback(const uint8_t* ttf);           // z. B. Systemschrift fuer Japanisch
void gfx_exit(void);
void gfx_target(uint32_t* px);
void gfx_clip(Rect r);
void gfx_noclip(void);
void gfx_alpha(float a);                             // gilt fuer alles danach
Col  gfx_mix(Col a, Col b, float t);
Col  gfx_a(Col c, float a);

void gfx_rect(Rect r, Col c);
void gfx_round(Rect r, float rad, Col c);
void gfx_round4(Rect r, float tl, float tr, float br, float bl, Col c);
void gfx_ring(Rect r, float rad, float th, Col c);
void gfx_shadow(Rect r, float rad, float blur, Col c);
void gfx_circle(float x, float y, float rad, Col c);
void gfx_line(float x0, float y0, float x1, float y1, float th, Col c);
void gfx_image(const uint32_t* img, int iw, int ih, Rect r, float rad);
void gfx_blit(const uint32_t* full);

float gfx_text_w(Font f, float size, const char* s);
void  gfx_text(Font f, float size, float x, float mid, Align al, Col c, const char* s); // mid: Mitte der Zeile
void  gfx_text_fit(Font f, float size, float x, float mid, float maxw, Align al, Col c, const char* s);
int   gfx_wrap(Font f, float size, Rect r, float lh, Align al, Col c, const char* s);    // gibt Zeilenzahl zurueck
uint32_t* gfx_decode(const uint8_t* jpg, size_t n, int* w, int* h);
