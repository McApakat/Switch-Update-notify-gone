// Alles, was mit den Systemdiensten der Konsole spricht.
#pragma once
#include "model.h"
typedef enum { SYS_OK, SYS_ORIGINAL, SYS_FAIL } SysState;
SysState sys_init(uint32_t* code);      // prueft zuerst, ob die emuMMC laeuft
void sys_exit(void);
int  sys_list(App* apps);               // installierte Spiele mit Versionen
void sys_details(App* a);               // Name, Version und Cover
void sys_refresh(App* apps, int n);
bool sys_airplane(bool* on);
bool sys_auto_update(void);
ApplyResult sys_hide(App* apps, int n, int only); // only < 0: alle
ApplyResult sys_undo(App* apps, int n);
bool sys_german(void);
int  sys_load_theme(void);
void sys_save_theme(int t);
