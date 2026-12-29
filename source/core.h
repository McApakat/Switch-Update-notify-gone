// Reine Listenlogik, ohne Switch-Funktionen (auch am PC testbar).
#pragma once
#include <stdint.h>
#include <stdbool.h>
#define PATCH_BIT 0x800ULL
typedef struct { uint64_t id; uint32_t version; uint32_t required; } VerEntry;
static inline bool matches(uint64_t entry_id, uint64_t app_id) {
    return entry_id == app_id || entry_id == (app_id | PATCH_BIT);
}
// Hoechste bekannte Version zu einem Spiel.
static inline uint32_t known_version(const VerEntry* l, uint32_t n, uint64_t app) {
    uint32_t v = 0;
    for (uint32_t i = 0; i < n; i++)
        if (matches(l[i].id, app) && l[i].version > v) v = l[i].version;
    return v;
}
// Senkt nur die Eintraege dieses Spiels auf die installierte Version. Gibt die Anzahl der Aenderungen zurueck.
static inline uint32_t clamp_version(VerEntry* l, uint32_t n, uint64_t app, uint32_t installed) {
    uint32_t c = 0;
    for (uint32_t i = 0; i < n; i++) {
        if (!matches(l[i].id, app)) continue;
        bool ch = false;
        if (l[i].version > installed) { l[i].version = installed; ch = true; }
        if (l[i].required > installed) { l[i].required = installed; ch = true; }
        c += ch;
    }
    return c;
}
