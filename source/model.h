// Daten, die Oberflaeche und Systemteil gemeinsam benutzen.
#pragma once
#include <stdint.h>
#include <stdbool.h>
#define APP_VERSION "2.0.0"
#define MAX_APPS 256
#define F_DOWNLOADING (1u << 5)
typedef struct {
    uint64_t id;
    uint32_t installed, known, launch, flags; // Versionen als Rohwert (Stand * 65536)
    bool requested;
    char name[128], ver[17];
    uint32_t* icon; int iw, ih;               // RGBA, oder NULL
} App;
static inline bool app_pending(const App* a) { return (a->flags & F_DOWNLOADING) || a->requested; }
static inline bool app_affected(const App* a) { return a->known > a->installed || a->launch > a->installed || app_pending(a); }
typedef enum { R_DONE, R_NOTHING, R_PARTIAL, R_RESTORED, R_NO_BACKUP, R_BAD_BACKUP, R_BACKUP_FAILED, R_LIST_FAILED, R_WRITE_FAILED } ResultKind;
typedef struct { ResultKind kind; uint32_t entries; int downloads, left; uint32_t code; } ApplyResult;
