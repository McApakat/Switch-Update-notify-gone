#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <switch.h>
#include "core.h"
#include "gfx.h"
#include "sys.h"
_Static_assert(sizeof(VerEntry) == sizeof(AvmVersionListEntry), "Listenformat");
#define DIR_  "sdmc:/switch/UpdateHinweisWeg"
#define BAK   DIR_ "/versionsliste.bak"
#define TMP   DIR_ "/versionsliste.tmp"
#define THEME_FILE DIR_ "/farbe.txt"
#define MAGIC 0x314B4256u
#define MAX_LIST 0x10000
static VerEntry* list; static u32 nlist;
static bool have_ns, have_avm, have_nifm;

static Result read_list(void) {
    u32 n = 0; const Result rc = avmListVersionList((AvmVersionListEntry*)list, MAX_LIST, &n);
    nlist = R_SUCCEEDED(rc) ? n : 0; return rc;
}
SysState sys_init(uint32_t* code) {
    u64 emu = 0; Result rc = splInitialize();
    if (R_SUCCEEDED(rc)) { rc = splGetConfig((SplConfigItem)65007, &emu); splExit(); } // Atmosphere: Typ der emuMMC, 0 = Original
    if (R_FAILED(rc)) { *code = rc; return SYS_FAIL; }
    if (!emu) return SYS_ORIGINAL;
    if (R_FAILED(rc = nsInitialize())) { *code = rc; return SYS_FAIL; } have_ns = true;
    if (R_FAILED(rc = avmInitialize())) { *code = rc; return SYS_FAIL; } have_avm = true;
    have_nifm = R_SUCCEEDED(nifmInitialize(NifmServiceType_User));
    list = malloc(sizeof(*list) * MAX_LIST);
    if (!list) { *code = MAKERESULT(Module_Libnx, LibnxError_OutOfMemory); return SYS_FAIL; }
    if (R_FAILED(rc = read_list())) { *code = rc; return SYS_FAIL; }
    return SYS_OK;
}
void sys_exit(void) { free(list); list = NULL; if (have_nifm) nifmExit(); if (have_avm) avmExit(); if (have_ns) nsExit(); }

int sys_list(App* apps) {
    static NsApplicationRecord rec[MAX_APPS]; s32 n = 0; int out = 0;
    if (R_FAILED(nsListApplicationRecord(rec, MAX_APPS, 0, &n))) return 0;
    for (int i = 0; i < n && i < MAX_APPS; i++) {
        s32 cnt = 0, got = 0; const u64 id = rec[i].application_id;
        if (R_FAILED(nsCountApplicationContentMeta(id, &cnt)) || cnt <= 0) continue;
        NsApplicationContentMetaStatus* m = calloc(cnt, sizeof(*m)); if (!m) continue;
        bool have = false; u32 v = 0;
        if (R_SUCCEEDED(nsListApplicationContentMetaStatus(id, 0, m, cnt, &got)))
            for (int k = 0; k < got && k < cnt; k++)
                if (m[k].meta_type == NcmContentMetaType_Application || m[k].meta_type == NcmContentMetaType_Patch) { have = true; if (m[k].version > v) v = m[k].version; }
        free(m);
        if (!have) continue;
        App* a = &apps[out++]; memset(a, 0, sizeof(*a)); a->id = id; a->installed = v;
        snprintf(a->name, sizeof(a->name), "%016lX", id);
    }
    return out;
}
void sys_details(App* a) {
    NsApplicationControlData* cd = malloc(sizeof(*cd)); if (!cd) return;
    u64 sz = 0; NacpLanguageEntry* le = NULL;
    if (R_SUCCEEDED(nsGetApplicationControlData(NsApplicationControlSource_Storage, a->id, cd, sizeof(*cd), &sz)) && sz >= sizeof(cd->nacp)) {
        if (R_SUCCEEDED(nacpGetLanguageEntry(&cd->nacp, &le)) && le && le->name[0]) {
            size_t n = strnlen(le->name, sizeof(le->name)); if (n > sizeof(a->name) - 1) n = sizeof(a->name) - 1;
            while (n && n < sizeof(le->name) && ((unsigned char)le->name[n] & 0xC0) == 0x80) n--; // kein halbes Zeichen
            memcpy(a->name, le->name, n); a->name[n] = 0;
            for (char* p = a->name; *p; p++) if ((unsigned char)*p < 32) *p = ' ';
        }
        memcpy(a->ver, cd->nacp.display_version, 16); a->ver[16] = 0;
        if (sz > sizeof(cd->nacp)) a->icon = gfx_decode(cd->icon, sz - sizeof(cd->nacp), &a->iw, &a->ih);
    }
    free(cd);
}
void sys_refresh(App* apps, int n) {
    for (int i = 0; i < n; i++) {
        App* a = &apps[i]; a->known = known_version(list, nlist, a->id);
        a->launch = 0; avmGetLaunchRequiredVersion(a->id, &a->launch);
        NsApplicationView v; memset(&v, 0, sizeof(v)); a->flags = R_SUCCEEDED(nsGetApplicationView(&v, &a->id, 1)) ? v.flags : 0;
        bool q = false; u32 qv = 0; a->requested = R_SUCCEEDED(nsIsApplicationUpdateRequested(a->id, &q, &qv)) && q;
    }
}
bool sys_airplane(bool* on) { bool w = false; if (!have_nifm || R_FAILED(nifmIsWirelessCommunicationEnabled(&w))) return false; *on = !w; return true; }
bool sys_auto_update(void) {
    bool on = false;
    if (R_SUCCEEDED(setsysInitialize())) { if (R_FAILED(setsysGetAutoUpdateEnableFlag(&on))) on = false; setsysExit(); }
    return on;
}
static Result auto_update_off(void) { Result rc = setsysInitialize(); if (R_SUCCEEDED(rc)) { rc = setsysSetAutoUpdateEnableFlag(false); setsysExit(); } return rc; }

static bool write_backup(void) { // die erste Sicherung bleibt das Original
    struct stat st; if (stat(BAK, &st) == 0 && st.st_size >= 8) return true;
    mkdir("sdmc:/switch", 0777); mkdir(DIR_, 0777);
    FILE* f = fopen(TMP, "wb"); if (!f) return false;
    const u32 h[2] = { MAGIC, nlist };
    bool ok = fwrite(h, sizeof(h), 1, f) == 1 && (!nlist || fwrite(list, sizeof(*list), nlist, f) == nlist);
    ok = fclose(f) == 0 && ok;
    if (ok) { remove(BAK); ok = rename(TMP, BAK) == 0; }
    if (!ok) remove(TMP);
    return ok;
}
static Result import_list(const VerEntry* l, u32 n) {
    AvmVersionListImporter imp; Result rc = avmGetVersionListImporter(&imp); if (R_FAILED(rc)) return rc;
    rc = avmVersionListImporterSetTimestamp(&imp, (u64)time(NULL));
    if (R_SUCCEEDED(rc)) rc = avmVersionListImporterSetData(&imp, (const AvmVersionListEntry*)l, n);
    if (R_SUCCEEDED(rc)) rc = avmVersionListImporterFlush(&imp);
    avmVersionListImporterClose(&imp); return rc;
}
ApplyResult sys_hide(App* apps, int n, int only) {
    ApplyResult r = { .kind = R_DONE }; Result rc = read_list();
    if (R_FAILED(rc) || nlist >= MAX_LIST) { r.kind = R_LIST_FAILED; r.code = rc; return r; }
    sys_refresh(apps, n);
    int todo = 0; for (int i = 0; i < n; i++) if ((only < 0 || only == i) && app_affected(&apps[i])) todo++;
    if (!todo) { r.kind = R_NOTHING; return r; }
    if (!write_backup()) { r.kind = R_BACKUP_FAILED; return r; }
    Result last = auto_update_off(); // sonst fordert die Konsole das Update gleich wieder an
    for (int i = 0; i < n; i++) {
        const App* a = &apps[i]; if ((only >= 0 && only != i) || !app_pending(a)) continue;
        Result x = 0; if (a->flags & F_DOWNLOADING) x = nsCancelApplicationDownload(a->id);
        if (a->requested) { const Result y = nsWithdrawApplicationUpdateRequest(a->id); if (R_FAILED(y)) x = y; }
        if (R_FAILED(x)) last = x; else r.downloads++;
    }
    for (int i = 0; i < n; i++) if (only < 0 || only == i) r.entries += clamp_version(list, nlist, apps[i].id, apps[i].installed);
    if (r.entries) rc = import_list(list, nlist);
    if (R_SUCCEEDED(rc)) for (int i = 0; i < n; i++) if ((only < 0 || only == i) && apps[i].launch > apps[i].installed) {
        const Result x = avmPushLaunchVersion(apps[i].id, apps[i].installed); if (R_FAILED(x)) last = x;
    }
    const Result check = read_list(); sys_refresh(apps, n);
    for (int i = 0; i < n; i++) if ((only < 0 || only == i) && app_affected(&apps[i])) r.left++;
    if (R_FAILED(rc)) { r.kind = R_WRITE_FAILED; r.code = rc; }
    else if (R_FAILED(check)) { r.kind = R_LIST_FAILED; r.code = check; }
    else if (r.left) { r.kind = R_PARTIAL; r.code = last; }
    return r;
}
ApplyResult sys_undo(App* apps, int n) {
    ApplyResult r = { .kind = R_RESTORED }; FILE* f = fopen(BAK, "rb"); if (!f) { r.kind = R_NO_BACKUP; return r; }
    u32 h[2] = { 0 }; bool ok = fread(h, sizeof(h), 1, f) == 1 && h[0] == MAGIC && h[1] < MAX_LIST;
    if (ok) ok = !h[1] || fread(list, sizeof(*list), h[1], f) == h[1];
    fclose(f);
    const Result rc = ok ? import_list(list, h[1]) : 0; read_list(); sys_refresh(apps, n);
    if (!ok) r.kind = R_BAD_BACKUP; else if (R_FAILED(rc)) { r.kind = R_WRITE_FAILED; r.code = rc; }
    return r;
}
bool sys_german(void) {
    u64 c = 0; bool de = false;
    if (R_SUCCEEDED(setInitialize())) { if (R_SUCCEEDED(setGetSystemLanguage(&c))) de = !memcmp(&c, "de", 2); setExit(); }
    return de;
}
int sys_load_theme(void) { int t = 0; FILE* f = fopen(THEME_FILE, "r"); if (f) { t = fgetc(f) - '0'; fclose(f); } return t >= 0 && t < 10 ? t : 0; }
void sys_save_theme(int t) { mkdir("sdmc:/switch", 0777); mkdir(DIR_, 0777); FILE* f = fopen(THEME_FILE, "w"); if (f) { fputc('0' + t, f); fclose(f); } }
