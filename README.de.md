<p align="center"><img src="docs/icon.jpg" width="128" alt="Glocke mit rotem Strich zwischen zwei Controllern"></p>
<h1 align="center">Update-Hinweis weg</h1>
<p align="center">Spiele auf der Switch offline starten, ohne dass jedes Mal nach einem Update gefragt wird.</p>
<p align="center"><a href="README.md">English</a> · <b>Deutsch</b></p>

![Spieleliste mit Covern, ein Spiel zeigt einen Update-Hinweis](docs/main_de.png)

## Welches Problem löst die App?

Du spielst ohne WLAN, und trotzdem kommt bei jedem Start:

> Ein neues Update ist verfügbar. Die Daten werden jetzt heruntergeladen.

Du musst dann jedes Mal „Software starten“ wählen. Das passiert, weil sich die Konsole gemerkt hat, dass es eine neuere Version gibt, auch wenn sie gar nicht mehr online ist.

Diese App ändert diesen gemerkten Eintrag. Danach startet das Spiel direkt.

## Voraussetzungen

- Nintendo Switch mit [Atmosphère](https://github.com/Atmosphere-NX/Atmosphere) und **eingeschalteter emuMMC**
- Das Homebrew-Menü (ist bei Atmosphère dabei)
- Du spielst offline, am besten im Flugmodus

Auf dem Originalsystem (sysMMC) ändert die App absichtlich nichts.

## Installation

1. `UpdateHinweisWeg.nro` unter **Releases** herunterladen.
2. Die Datei auf der SD-Karte in den Ordner `switch/` kopieren.
3. Auf der Switch das **Album** öffnen und **Update-Hinweis weg** starten.

## Benutzung

1. Spielstände sichern, zum Beispiel mit JKSV.
2. Flugmodus einschalten und alle Spiele schließen.
3. Mit dem Steuerkreuz ein Spiel auswählen und **A** drücken, oder **Y** für alle Spiele.
4. Die Konsole neu starten.

| Taste | Funktion |
|---|---|
| Links / Rechts | Spiel auswählen |
| A | Hinweis beim gewählten Spiel ausblenden |
| Y | Hinweis bei allen Spielen ausblenden |
| X | Rückgängig: gesicherte Versionsliste zurückspielen |
| − | Farbe der Controller wechseln |
| + | Beenden |

Der Touchscreen funktioniert auch.

| Symbol | Bedeutung |
|---|---|
| Rotes Ausrufezeichen | Beim Start kommt ein Update-Hinweis |
| Roter Pfeil | Zusätzlich hängt ein Update-Download |
| Grüner Haken | Startet ohne Hinweis |

## Was die App genau macht

Die Switch führt eine Versionsliste mit der neuesten bekannten Version jedes Spiels. Ist diese höher als die installierte, erscheint der Hinweis.

Beim Ausblenden macht die App Folgendes:

1. Sie sichert die komplette Versionsliste nach `switch/UpdateHinweisWeg/versionsliste.bak`. Die erste Sicherung wird nie überschrieben.
2. Sie schaltet automatische Software-Updates aus.
3. Sie bricht hängende Update-Downloads der gewählten Spiele ab.
4. Sie setzt den Eintrag der gewählten Spiele auf die **installierte** Version. Alle anderen Einträge bleiben gleich.
5. Sie liest die Liste noch einmal und prüft das Ergebnis.

**Nicht verändert werden:** Spieldateien, installierte Updates, Spielstände, Lizenzen und die Firmware.

## Grenzen

- **Online kommt der Hinweis zurück.** Sobald die Konsole Nintendo erreicht, kann sie die Liste neu laden. Dann startest du die App einfach noch einmal.
- Verlangt ein Spiel eine neuere **Firmware**, hilft die App nicht.
- **Rückgängig** stellt die Versionsliste wieder her, aber keine abgebrochenen Downloads. Automatische Updates schaltest du in den Systemeinstellungen selbst wieder ein.
- Die App umgeht keinen Kopierschutz und macht keine Spiele ohne Lizenz startbar.

## Getestet

| Version | Konsole | Firmware | Atmosphère | Ergebnis |
|---|---|---|---|---|
| 1.1 | Switch OLED | 22.5.0 (emuMMC) | 1.12.3 | Hinweis verschwindet |
| 2.0 | nur Simulator | – | – | Neue Oberfläche, noch nicht auf einer Konsole bestätigt |

Läuft die App bei dir? Dann melde Konsole, Firmware und Atmosphère-Version gern als Issue.

## Häufige Fragen

**Kann mein Spielstand kaputtgehen?**
Die App greift nicht auf Spielstände zu. Eine Sicherung vorher ist trotzdem immer eine gute Idee.

**Werde ich dafür gebannt?**
Custom Firmware ist immer ein Risiko, sobald die Konsole online geht. Bleib mit der emuMMC offline.

**Es steht „Du bist im Originalsystem“.**
Schalte die Konsole aus und starte in hekate den Eintrag für die emuMMC.

**Der Hinweis ist nach dem Neustart wieder da.**
Die Konsole war vermutlich online. Flugmodus einschalten und die App noch einmal starten.

## Selbst bauen

Du brauchst [devkitPro](https://devkitpro.org/wiki/Getting_Started) mit dem Paket `switch-dev`.

```sh
make          # baut UpdateHinweisWeg.nro
make test     # prüft die Listenlogik am PC
make -C tests preview   # zeichnet die Oberfläche am PC (Bilder in tests/out)
```

| Ordner | Inhalt |
|---|---|
| `source/core.h` | Änderung der Versionsliste, ohne Switch-Funktionen |
| `source/sys.c` | Systemdienste, Sicherung, Rückgängig |
| `source/ui.c`, `source/gfx.c` | Oberfläche und Zeichenfunktionen |
| `source/lang.h` | Texte auf Deutsch und Englisch |
| `tests/` | Tests und Vorschau |

Eine weitere Sprache? In `source/lang.h` einen Block kopieren, übersetzen und in `main.c` auswählen.

## Lizenz und Dank

Der Code steht unter der [MIT-Lizenz](LICENSE). Verwendete Bibliotheken und Schriften stehen in [THIRD_PARTY.md](THIRD_PARTY.md).

Code, Oberfläche und Anleitung sind mit Hilfe von Claude (KI) entstanden. Die Spiele und Cover auf den Bildern sind erfunden.

Dieses Projekt gehört nicht zu Nintendo und wird nicht von Nintendo unterstützt. „Nintendo Switch“ ist eine Marke von Nintendo. Benutzung auf eigene Gefahr.
