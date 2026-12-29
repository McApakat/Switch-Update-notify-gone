#pragma once
typedef struct {
    const char *app, *loading, *tap;
    const char *emummc, *plane_on, *plane_off, *auto_on, *auto_off;
    const char *s_update, *s_download, *s_ok, *d_update, *d_download, *d_ok;
    const char *installed, *known, *rev, *newer_none;
    const char *hide, *all, *undo, *color, *quit, *back, *yes, *ok;
    const char *t_all, *b_all, *t_undo, *b_undo;
    const char *t_done, *b_done, *b_done_dl, *t_nothing, *b_nothing, *t_partial, *b_partial, *t_restored, *b_restored;
    const char *t_nobak, *b_nobak, *t_badbak, *b_badbak, *t_fail, *b_bakfail, *b_listfail, *b_writefail;
    const char *t_sys, *b_sys, *t_err, *b_err, *t_empty, *b_empty, *code, *online_tip, *count1, *countn, *count0;
} Lang;
static const Lang LANG_DE = {
    "Update-Hinweis weg", "Spiele werden geladen", "",
    "emuMMC", "Flugmodus an", "Flugmodus aus", "Auto-Updates an", "Auto-Updates aus",
    "Zeigt einen Update-Hinweis", "Update-Download hängt", "Startet ohne Hinweis",
    "Beim Start fragt die Konsole nach einem Update.", "Die Konsole will das Update noch herunterladen.", "Hier gibt es nichts zu tun.",
    "Installiert", "Neueste bekannte Version", "Stand %u", "keine neuere",
    "Ausblenden", "Alle ausblenden", "Rückgängig", "Farben", "Beenden", "Zurück", "Ja", "OK",
    "Hinweis bei allen Spielen ausblenden?", "Die App sichert vorher die Versionsliste und schaltet automatische Updates aus. Deine Spiele und Spielstände bleiben unverändert.",
    "Alte Versionsliste zurückspielen?", "Die Update-Hinweise erscheinen danach wieder. Automatische Updates schaltest du in den Systemeinstellungen selbst ein.",
    "Hinweis ausgeblendet", "Starte die Konsole jetzt neu. Danach öffnen sich deine Spiele ohne Nachfrage.", "Der hängende Download ist entfernt. Starte die Konsole jetzt neu.",
    "Alles schon erledigt", "Hier war kein Update-Hinweis gespeichert.",
    "Nur teilweise geklappt", "Bei einem Teil der Spiele ist der Hinweis noch gespeichert. Starte neu und versuche es noch einmal.",
    "Alte Liste ist zurück", "Starte die Konsole neu, damit die Änderung gilt.",
    "Keine Sicherung gefunden", "Die App legt sie an, sobald du zum ersten Mal einen Hinweis ausblendest.",
    "Sicherung ist beschädigt", "Es wurde nichts geändert.",
    "Das hat nicht geklappt", "Die Sicherung ließ sich nicht speichern. Prüfe den freien Platz auf der SD-Karte. Es wurde nichts geändert.",
    "Die Versionsliste ließ sich nicht lesen. Es wurde nichts geändert.", "Die Versionsliste ließ sich nicht schreiben.",
    "Du bist im Originalsystem", "Diese App arbeitet nur in der emuMMC, damit dein Originalsystem unberührt bleibt. Schalte die Konsole aus und starte CFW (emuMMC).",
    "Die App kann nicht starten", "Ein Systemdienst antwortet nicht. Starte die Konsole neu und versuche es noch einmal.",
    "Keine Spiele gefunden", "Installiere ein Spiel oder stecke ein Spielmodul ein, das du schon einmal gestartet hast.",
    "Fehlercode 0x%X", "Du bist online: Die Konsole kann die Hinweise neu laden.",
    "1 Spiel mit Hinweis", "%d Spiele mit Hinweis", "Kein Spiel mit Hinweis"
};
static const Lang LANG_EN = {
    "Update nag remover", "Loading your games", "",
    "emuMMC", "Airplane mode on", "Airplane mode off", "Auto-updates on", "Auto-updates off",
    "Shows an update prompt", "Update download is stuck", "Starts without a prompt",
    "The console asks for an update when you start it.", "The console still wants to download the update.", "Nothing to do here.",
    "Installed", "Latest known version", "Revision %u", "none newer",
    "Hide", "Hide all", "Undo", "Colours", "Quit", "Back", "Yes", "OK",
    "Hide the prompt for all games?", "The app backs up the version list first and turns automatic updates off. Your games and save data stay as they are.",
    "Restore the old version list?", "The update prompts will come back. Automatic updates can be turned on again in System Settings.",
    "Prompt hidden", "Restart the console now. After that your games open without asking.", "The stuck download is gone. Restart the console now.",
    "Already taken care of", "No update prompt was stored here.",
    "Only partly done", "Some games still have a stored prompt. Restart the console and try again.",
    "Old list restored", "Restart the console for the change to take effect.",
    "No backup found", "The app creates it the first time you hide a prompt.",
    "The backup is damaged", "Nothing was changed.",
    "That did not work", "The backup could not be saved. Check the free space on the SD card. Nothing was changed.",
    "The version list could not be read. Nothing was changed.", "The version list could not be written.",
    "You are on the original system", "This app only works on emuMMC, so your original system stays untouched. Turn the console off and start CFW (emuMMC).",
    "The app cannot start", "A system service is not responding. Restart the console and try again.",
    "No games found", "Install a game, or insert a game card you have started before.",
    "Error code 0x%X", "You are online: the console may load the prompts again.",
    "1 game with a prompt", "%d games with a prompt", "No game with a prompt"
};
