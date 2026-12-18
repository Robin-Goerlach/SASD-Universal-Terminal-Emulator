# SASD Universal Terminal Emulator – Pflichtenheft

[English](FUNCTIONAL-SPECIFICATION.md) | Deutsch · [Lastenheft](REQUIREMENTS.de.md)

**Version:** 0.3 · **Stand:** 18.12.2026 · **Status:** Entwurf zur Freigabe

## 1. Zweck, Status und Nachverfolgbarkeit

Dieses Pflichtenheft überführt das [Lastenheft](REQUIREMENTS.de.md) in eine vorgeschlagene Umsetzungs- und Verifikationsbasis. Es ist keine Abhängigkeitsfreigabe und kein Programmierauftrag. Jede UTE-S-XX setzt UTE-R-XX um und besitzt den zugehörigen Verifikationsfall UTE-T-XX. Alle Vorschläge stehen unter Evaluations- und Auftraggebervorbehalt; keine Prototypen, Builds oder Benchmarks werden als durchgeführt behauptet.

Repository-README und Recherche vom 18.12.2026 bilden den Planungskontext. Prüfbare Funktionen, verständlicher Code und klare Schnittstellen haben Vorrang vor früher Optimierung oder Funktionsanzahl.

## 2. Architekturentwurf

**Revision 0.2:** Verbindlich eigener gemeinsamer Terminalkern und separate VT-/xterm-Bibliotheken; dünne GUI delegiert an Headless-Anwendungsdienste. Die detaillierte Zielstruktur und Abhängigkeitsregeln in [ARCHITECTURE.de.md](ARCHITECTURE.de.md) präzisieren den folgenden konzeptionellen Entwurf. Keine Fremdengineintegration oder implizite Toolkitfreigabe. Siehe [Abhängigkeitsevaluation](DEPENDENCY-EVALUATION.de.md).

```text
Dashboard / Profileditor / Arbeitsbereich (freigegebene GUI)
           | typisierte Nutzeraktionen, lesender View-Zustand
        SessionManager  ---- ProfileRepository / CredentialService
           | explizite Sitzungs-ID, Generation, Policy-Entscheidungen
     CharacterSessionController             GraphicalSessionController (später)
       |          |          |                  |        |
 InputEncoder  EngineAdapter |              X11Provider PolicyService
       |          |          |                  |        |
       |       ScreenModel   |              Forwarding / ServerSupervisor
       |          |          |                  |
       |       Renderer      |                  OS-Display-/Isolationsadapter
       +--- TX/RX TransportAdapter
              Serial | RawTCP | Telnet | SSH | POSIX PTY
                           |
                   Plattformdienste / Diagnose
```

Abhängigkeitsrichtung: UI darf Anwendungskontrakte nutzen; Controller hängen von Engine-, Transport- und Plattformdienstschnittstellen ab; Adapter implementieren sie. Engine und Bildschirmzustand besitzen keine Sockets, Zugangsdatenbanken oder GUI-Widgets. Transport parst keine VT-Sequenzen. Von der Engine erzeugte Protokollantworten durchlaufen den Controller; lokale Nebenwirkungsanforderungen gehen durch die Policy, niemals direkt vom Parser zum OS. X11-Kanäle sind keine Zeichenstromtransporte. Kein X11-Providerpaket als Kernvoraussetzung.

### 2.1 Konzeptionelle Verantwortungsbereiche (Zielpfade siehe ARCHITECTURE.de.md) (in 0.1 freizugeben)

| Bereich | Verantwortung |
|---|---|
| src/core/emulation | Engine-Kontrakt, Profilfähigkeiten, Bildschirm-/Modussnapshots und Eingabezuordnung |
| src/core/session | Sitzungsidentität, Lebenszyklus, Generation, Abbruch, begrenzte Warteschlangen und Ereignisse |
| src/core/security | Vertrauens-, Credential-Schnittstellen, Nebenwirkungspolicy und Logbereinigung |
| src/core/config | Versioniertes Profil-/Workspace-Modell, Validierungs- und Migrationskontrakte |
| src/infra/transports | Speicher-/Test-, Serial-, Raw-TCP-, Telnet-, SSH- und PTY-Implementierungen |
| src/infra/platform | OS-spezifische Geräte-, Prozess-, Credential- und Dateisystemimplementierung |
| src/ui | GUI-Dashboard, Standard-/Expert-Editor, Tabs, View-Bindung, Zellrenderer, Barrierefreiheit |
| src/graphics (später) | X11-Provider und Serverüberwachung; optional gebaut/paketiert |
| tests | Unit-, Integration-, Fixture-, Fuzz-, manuelle und Hardware-Nachweise |
| docs | Zweisprachige Anforderungen, Architektur/ADRs, Kompatibilität und Release Notes |

C++20/CMake/CTest vorgeschlagen; native OS-APIs bevorzugen, GUI-Toolkit ausschließlich nach Freigabe, Headless-Build ohne GUI. Komposition, RAII, expliziter Besitz und typisierte Fehler; kein dynamisches Plugin-ABI in 1.0; portable Schnittstellen ohne Widget-/OS-Typen. Öffentliche Kontrakte, Lebensdauer und Invarianten dokumentieren; Kommentare erklären Entscheidungen.

### 2.2 Schnittstellen und Besitzverhältnisse (konzeptionell, keine fixierten Signaturen)

| Kontrakt | Ein-/Ausgabe und Regeln |
|---|---|
| ITransport | open(validierter Endpunkt, Abbruch) → Verbindungszustand; write(bytes) → eingereiht/blockiert/Fehler; Callbacks Bytes/Fehler/geschlossen; resize/break nur bei Fähigkeit; idempotentes close; keine direkten UI-Callbacks |
| IEmulationEngine | feed(bytes) → geänderte Zellen, Modussnapshot, begrenzte Antwortbytes und typisierte Nebenwirkungsanforderungen; resize/reset; Snapshot; inkrementellen Parser über Chunk-Grenzen erhalten |
| IInputEncoder | Tasten-/Maus-/Paste-Ereignis + Profil/Modi → exakte Bytes oder nicht unterstützt; keine Netzwerk-Schreibzugriffe |
| IScreenModel | Unveränderlicher beobachtbarer Snapshot aus Zeilen/Spalten, Cursor, Attributen, geänderten Bereichen und Scrollback; sichere Limits; Renderer verändert Parserzustand nie |
| IPolicyService | decide(Aktion, Sitzungsidentität, Vertrauensnachweis, Ressourcenkontext) → verweigern / fragen / begrenzt erlauben; eine Freigabe darf nicht einer neuen Sitzungsgeneration folgen |
| ICredentialService | Abruf mit expliziter Einwilligung/OS-Speicher, sitzungsbegrenztes Secret-Handle; nie an Diagnose oder persistentes Profil zurückgeben |
| IProfileRepository | list/load/save/import/export mit Validierung und Schemaversion; atomarer Schreibvorgang; Fehler erhält vorherigen gültigen Datensatz |
| IX11Provider (später) | Fähigkeiten erkennen; Autorisierung prüfen; Display/Forwarding vorbereiten, Bereitschaft melden; eigene Ressourcen stoppen; niemals VT-Parser verwenden |

Je Zeichensitzung besitzt ein Anwendungscontroller genau einen Transport und eine Terminalengine. I/O asynchron; serialisierte Ereigniswarteschlange pro Sitzung, unveränderliche View-Updates im GUI-Thread und Renderbenachrichtigungen bündeln statt eingehende Bytes zu verwerfen. Warteschlangen begrenzen und soweit möglich Backpressure anwenden; kann Integrität nicht gewahrt werden, sichtbar trennen. Verspätete Callbacks tragen Sitzungs-ID + Generation und werden nach Schließung ignoriert. Worker-Handles, Deskriptoren und Subprozesse sind RAII-verwaltet; beim Schließen stoppen/abbrechen und aufräumen.

### 2.3 Lebenszyklus

```text
Disconnected -> Resolving/Opening -> Verifying (SSH) -> Authenticating (SSH)
                   |                     |                  |
                   +---------------------+------------------+--> Failed
Opening/Authenticating -> Connected -> Closing -> Disconnected
       ausstehende Operation -> Canceling -> Disconnected/Failed
       Connected -> Failed (I/O-Verlust) -> Disconnected oder manuelle Wiederverbindung
```

Nicht-SSH überspringt irrelevante Zustände. Terminaleingabe nur bei Connected außer dediziertem typisiertem Auth-Dialog getrennt von Shell-Eingabe. Keine stillen Wiederholungen mit anderem Protokoll, kein Replay ausstehender Schreibvorgänge. Neue Verbindung erhöht Generation und löscht ausstehende Daten/temporäre Freigaben. Schließbestätigung benennt Ziel und betrifft ausschließlich eigene lokale Ressourcen; Remote-Prozesse können abhängig vom Host überleben. Explizit dokumentieren, dass Trennung keine Rücknahme von Remote-Arbeit garantiert.

### 2.4 Datenmodell und Speicherung

| Entität | Felder / Invarianten |
|---|---|
| Profile | UUID, schemaVersion, Name/Gruppe/Tags, Transportart, Endpunkt, Transportoptionen, Emulationsprofil-ID, Style-ID, optionale opake credentialRef, optionale Logeinstellungen; keine tatsächlichen Geheimnisse oder ausführbaren Anweisungen aus unvertrautem Import |
| Endpoint | Stabiler serieller Gerätehinweis oder SSH-/TCP-Host+Port oder lokale ausführbare Datei+Argumentvektor; typspezifische Prüfung, keine Shell-Expansion importierter Strings |
| WorkspaceLayout | Layoutversion, geordnete Profil-/Sitzungsreferenzen, Anordnung und Präferenzen; Wiederherstellung getrennt, nie still verbinden |
| Session | Laufzeit-UUID, Generation, validierter aufgelöster Einstellungssnapshot, Zustand, fokussierte Ansicht, Engine-/Transporthandles, Vertrauensstatus, temporäre Freigaben |
| TrustRecord | Hostidentität/Port, Fingerabdruck, Algorithmus, Nachweis-/Entscheidungszeitpunkt, Geltungsbereich, optionaler Ablauf, Widerrufsstatus; Backendspeicher maßgeblich, keine inkonsistente Duplikation |
| CapabilityManifest | Profil-ID/Version, Spezifikationsreferenzen, Sequenz-/Modus-/Codierungs-/Geometriemengen, TERM und terminfo-Version, Nachweis-IDs, bekannte Lücken |
| DiagnosticEvent | Zeitstempel, Sitzungs-ID, Schweregrad, Code, bereinigter Kontext; standardmäßig kein Bytefluss oder Geheimnisse |
| Transcript | Explizit aktivierte separate sensible Datei, Format/Version, Start/Ende, Aufnahmestatus, Grenzen; kann vom Remote-System ausgegebene Geheimnisse enthalten; Nutzer gewarnt |

Vorgeschlagene Linux-Pfade: Konfiguration unter `$XDG_CONFIG_HOME/sasd/ute` (Fallback `~/.config/sasd/ute`); Zustand unter `$XDG_STATE_HOME/sasd/ute` (Fallback `~/.local/state/sasd/ute`); Cache unter `$XDG_CACHE_HOME/sasd/ute`; nutzerbeschränkte Dateien soweit unterstützt. Kein Remote-Sync. Konfiguration über temporäre Datei im selben Verzeichnis, Flush/atomaren Ersatz und bisherige gültige Kopie sichern; wiederherstellen ohne ungültige Daten zu überschreiben. Importe auf Version, Typen, Größen, gefährliche lokale Ausführungseinstellungen und Kollisionen prüfen; Vorschau, niemals etwas starten. Exporte schließen nichtportable Credential-Referenzen sowie standardmäßig alle Geheimnisse/Vertrauensfreigaben aus. Vertrauensdatensätze werden durch normalen Profilimport nicht als vertrauenswürdige Nachweise übernommen.

## 3. Technologie-Entscheidungsplan

| Evaluation | Kandidaten und Verfahren | Ergebnis / Stop-Gate |
|---|---|---|
| E-01 | Toolchain, OS, GUI-/Prozessausnahmen versionsgenau prüfen | Register, Lizenz/SBOM, Freigabe; keine ungenehmigte Abhängigkeit |
| E-02 | Eigener gemeinsamer Terminalkern + VT-Bibliothek mit Speichertransport | Reproduzierbarer Headless-Build, eigener Byte-/Zell-/Antwortnachweis und Limits |
| E-03 | Black-Box-Vergleich eigener Szenarien mit Referenzprogrammen | Verhaltensmatrix und gemessene Leistung; keine Engineintegration |
| E-04 | DEC-Handbücher, xterm, Tera Term und Kermit plus vttest | Freigegebenes VT100-Manifest; Referenzvergleiche bei Widerspruch zur Spezifikation nicht normativ |
| E-05 | Native Serial-APIs und realer Loopback; externe Optionen nur Ausnahmevergleich | Reale RS-232-/USB-Seriell-Nachweise und elektrische Einschränkungen |
| E-06 | Gepflegte System-SSH-Fähigkeit über eigenen Prozessadapter | Identitätsprüfung/Auth/PTY/Abbruch; sonst zurückstellen, keine eigene Kryptografie |
| E-07 | Native/eigene GUI-Grundlage oder Qt als Ausnahmekandidat | Freigabe, Bedienbarkeit/Barrierefreiheit, Headless-Grenze |
| E-08 | Optionale CRT-Effekte; CPU/GPU-Aufwand, Lesbarkeit, DPI | Standard/Opt-in entscheiden, keine Protokolländerung sicherstellen |
| E-09 | Parser-Ressourcengrenzen, Sanitizer und Fuzz-Harness | Grenzen greifen; ungelöster Absturz oder Policy-Bypass blockiert Release |
| E-10 | Vorhandener X-Server + SSH-Forwarding, Xephyr, Xwayland/X.Org soweit passend | Providerfähigkeiten, Authentifizierung, Prozessbesitz und Vertrauensbereichsnachweise; späteres Gate |
| E-11 | tmux/Screen, Xpra | Persistenzsemantik und Sicherheit; kein neuer Multiplexer im MVP |
| E-12 | Debian x86-64 zuerst, Ubuntu/Rocky/ARM64 später; Windows ConPTY/macOS XQuartz später | Plattformmatrix, Paketierung und reale Hardware; keine Supportzusage allein aus Cross-Compile |

Auftraggeberentscheidung: eigene SASD-Engine-Bibliotheken; libvterm, Contour, QTermWidget, VTE, xterm.js und weitere nur Verhaltens-/Konzeptreferenzen. Kein Kopieren, Fork, Übersetzen oder struktureller Nachbau. Unabhängige Spezifikation und Fixtures; zulässiges Quellstudium protokollieren. Siehe [Abhängigkeitsevaluation](DEPENDENCY-EVALUATION.de.md).

## 4. Sicherheits- und Fehlermodell

Bedrohungen: feindselige Remote-Byteflüsse, bösartige Profile, Host-Imitation, versehentliche sitzungsübergreifende Eingabe, fremde serielle Geräte, Klartextbeobachtung, Geheimnisse in Diagnose, Prozess-/Warteschlangenerschöpfung, verwundbare Abhängigkeiten und später X11-Clients mit Zugriff auf fremde Domäne. Nichtziele: kompromittiertes lokales OS vor sich selbst schützen oder Remote-Autorisierung, vollständige Mitschnittredaktion oder physische Terminalgenauigkeit garantieren. Keine eigene Kryptografie.

- Separate Vertrauenszustände für Transportverschlüsselung, verifizierte Hostidentität, lokale Autorisierung und temporäre Nebenwirkungsfreigaben; grünes UI-Symbol allein kein Nachweis. Erstzugriff-Fingerabdruck mit unabhängiger Evidenz abgleichen oder entsprechend freigegebener Policy ausdrücklich als unverifiziert/TOFU akzeptieren. Schlüsseländerung blockiert bis gesonderter Überprüfung, niemals automatisch überschreiben. Ablauf und Widerruf entwerten begrenzte Freigaben; keine automatische Wiederverbindung nach Vertrauensfehler. Verhalten beim Widerruf aktiver Sitzung vor SSH-Release per ADR festlegen (Vorschlag: weitere Eingabe blockieren, mit Hinweis trennen).
- Raw TCP/Telnet benötigen explizite Risikoakzeptanz je Verbindung; kein automatischer Downgrade. Serial ist nicht allein durch physische Verbindung authentifiziert. Normale Nutzerrechte für Geräte verwenden; OS-Rechte dokumentieren statt ändern.
- Remote-ausgelöste Zwischenablage Lese-/Schreibzugriffe, Datei-/Befehlsausführung und Fenstersteuerung standardmäßig verweigern. Sicheres Linköffnen benötigt Nutzeraktion und erlaubtes Schema. Profilimport löst weder lokale Prozesse noch Netzverbindungen aus.
- Vorgeschlagene konservative Ressourcendefaults für Evaluation: maximal 16 KiB OSC-/DCS-String, maximal 512×256 Bildschirmzellen nach Dimension, 100.000 Scrollback-Zeilen **und** 64 MiB Historienspeicher pro Sitzung (erste erreichte Grenze), RX- und TX-Warteschlange je 4 MiB pro Sitzung, bis zu 16 parallele Sitzungen mit konfigurierbarem Gesamtbudget; angeforderte Geometrie begrenzen und geprüfte Multiplikation verwenden. Limits vorläufig und mit Engine-Verhalten/Qualitätsbudgets abgleichen. Bei überlangem Steuerstring bis gültigem Abschluss konsumieren/verwerfen oder Reset/Trennung mit explizitem Status; verbleibende Steuerdaten niemals als sichtbare Befehle uminterpretieren. Normale Datenbytes nicht still verlieren.
- Vorgeschlagene Fristen: Verbindungs- und Auth-Vorgänge abbrechbar, Connect-Timeout 15 s konfigurierbar, Prozess-Stopp 3 s vor begrenzter Eskalation ausschließlich gegenüber eigenem Kindprozess, keine Privilegieneskalation. Diagnoseereignisse rate-limitieren; Mitschnitt standardmäßig aus, Kandidatenrotationsgrenze 64 MiB/Datei und drei Segmente, opt-in und sichtbar. Logs garantieren keine Redaktion entfernter Geheimnisse.
- Später X11: Displays authentifizieren, soweit möglich nur lokal binden, kein umfassendes xhost, Sharing minimieren, Domänen durch bewertete OS-Kontrollen trennen. Trusted Forwarding nur mit expliziter Risikoakzeptanz und dokumentiertem Restrisiko; wenn nötige Isolation nicht verifiziert werden kann, Funktion nicht veröffentlichen.

## 5. Oberflächen- und Ablaufentwurf

Dashboard: lokale Shell/neue Verbindung, Favoriten/zuletzt/Suche und aktive Sitzungen. Neue Verbindung wählt zunächst Transport, prüft Endpunkt und Emulation getrennt, zeigt nur relevante Felder; Grundparameter in Standardansicht, aufklappbare Expertengruppen. Pflicht-Verbindungsübersicht zeigt Host/Gerät, Transport, Emulation und Vertrauensstatus mit Text und Symbolen, nie nur Farbe. Fehler fokussiert relevantes Feld und erhält sichere Eingaben; Geheimnisse nicht im Formular persistiert.

Sitzungsansicht: Kopf mit unverwechselbarem aktivem Ziel, Verifikation und Lebenszyklus, Terminalviewport, Status und Schließaktionen. Tab-/Split-/Fensteraktionen erhalten Sitzungsbesitz und genau einen expliziten Tastaturfokus. Markieren, Suchen und Kopieren lokal; Paste-Bestätigung benennt Ziel und exakten Inhalt. Optionales historisches Vollbild erhält zugängliche Ziel-/Verlassen-Aktion. Lesbare moderne Palette, grüne/bernsteinfarbene CRT-Darstellung und Effekte-Aus anbieten; eigene oder rechtlich freigegebene Schriften/Assets nutzen. Barrierefreiheits- und UI-Review gemäß E-07/E-08; keine Behauptung vollständiger Screenreader-Unterstützung ohne Nachweis.

Vorgeschlagene Abläufe: UC-01 Serial → Gerät/Parameter → öffnen → Konsole → trennen; UC-02 SSH-Favorit → Vertrauensprüfung → Auth → aktive Kennzeichnung → trennen; UC-03 Dashboard Lokale Shell → PTY → Resize → Exit; UC-04 Legacy-Transport → Klartextbestätigung → Verbindung; UC-05 VT100 und Theme getrennt wählen → Fixtures vergleichen; UC-06 Tabs → mehrzeiliges Einfügen mit sichtbarem Ziel bestätigen; UC-07 verifiziertes Profil/TERM wählen → Anwendung ausführen, Kompatibilität dokumentieren; UC-08 X11 aktivieren → Host-/Displayautorisierung prüfen → grafische Anwendung starten → nur eigenes Display stoppen.

## 6. Umsetzungs- und Testkatalog

### UTE-S-01

**Anforderung:** [UTE-R-01](REQUIREMENTS.de.md#ute-r-01) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Typisierte Profilfähigkeiten und Transportfabrik; kein Protokollcode im Renderer; Konfiguration vor Ressourcenallokation validieren.

**UTE-T-01 – Verifikation:** Testtransporte injizieren, Bildschirm und Antworten vergleichen; ungültiges Profil-Transport-Paar ablehnen.

**Soll-Ergebnis:** Gleiches VT-Profil mit Speicher- und Serial-Testtransport; unzulässige Kombination verständlich gemeldet.

**Status:** NOT TESTED

### UTE-S-02

**Anforderung:** [UTE-R-02](REQUIREMENTS.de.md#ute-r-02) · **Priorität / Meilenstein:** M / 0.3

**Umsetzung:** Adapter mit zustandsbehaftetem inkrementellem Parser und Zellraster; DEC-Modi einzeln gegen Handbuch abgleichen, Reset-Defaults pflegen.

**UTE-T-02 – Verifikation:** Referenzbilder des Zellzustands und vttest-Fälle für Grenzen, Umbruch, Scrollbereich, Reset, Sichern/Wiederherstellen.

**Soll-Ergebnis:** Alle Pflichtfälle der freigegebenen DEC-Profilmatrix bestehen; Abweichungen sind ausdrücklich dokumentiert.

**Status:** NOT TESTED

### UTE-S-03

**Anforderung:** [UTE-R-03](REQUIREMENTS.de.md#ute-r-03) · **Priorität / Meilenstein:** M / 0.3

**Umsetzung:** Codierung, Zeichensatzwahl und Anwendungsmodi je Sitzung in Engine halten; Encoder liest aktive Modi, Antworten über denselben Transport.

**UTE-T-03 – Verifikation:** Referenzbytes für Tasten, SO/SI, Grafik, DA/DSR, Moduswechsel; mit DEC-Dokumentation vergleichen.

**Soll-Ergebnis:** Freigegebene Byte-Tests stimmen mit spezifizierten Tasten- und Geräteantworten überein; keine modernen Erweiterungen im VT100-Modus deklariert.

**Status:** NOT TESTED

### UTE-S-04

**Anforderung:** [UTE-R-04](REQUIREMENTS.de.md#ute-r-04) · **Priorität / Meilenstein:** S / 0.3

**Umsetzung:** Rastergröße von Ansichtsfläche trennen; DECCOLM und Zeilenattribute nur bei verifizierter Engine-Fähigkeit.

**UTE-T-04 – Verifikation:** Spaltenmodus und Zeilendarstellung prüfen; Abschneiden und Reset testen.

**Soll-Ergebnis:** Unterstützte Geometrie und Zeilenattribute bestehen Tests; fehlendes Verhalten dokumentiert ohne falsche Zusagen.

**Status:** NOT TESTED

### UTE-S-05

**Anforderung:** [UTE-R-05](REQUIREMENTS.de.md#ute-r-05) · **Priorität / Meilenstein:** M / 0.7

**Umsetzung:** Getrennte Fähigkeitstabellen und profilspezifisches Reset-/Antwortverhalten; getesteten terminfo-Eintrag und TERM fixieren; explizite Größenereignisse.

**UTE-T-05 – Verifikation:** Sequenzkorpus, vttest und interaktive vim-/ncurses-Szenarien; TERM und terminfo prüfen.

**Soll-Ergebnis:** Deklarierte Pflichtsequenzen bestehen; vim und ncurses zeigen korrekte Darstellung und Tasteneingabe.

**Status:** NOT TESTED

### UTE-S-06

**Anforderung:** [UTE-R-06](REQUIREMENTS.de.md#ute-r-06) · **Priorität / Meilenstein:** M / 0.8

**Umsetzung:** Inkrementeller Decoder in Engine, dokumentierte Unicode-Breitenregeln; Zellattribute und getrennte Haupt-/Alternativpuffer; begrenzter Verlauf.

**UTE-T-06 – Verifikation:** Fragmentiertes/ungültiges UTF-8, kombinierende/breite Zeichen am rechten Rand, SGR-Palette und Pufferwechsel testen.

**Soll-Ergebnis:** Mehrsprachiger Text, Farbpalette und Wiederherstellung des alternativen Puffers bestehen; kein Fehler bei fragmentiertem UTF-8.

**Status:** NOT TESTED

### UTE-S-07

**Anforderung:** [UTE-R-07](REQUIREMENTS.de.md#ute-r-07) · **Priorität / Meilenstein:** S / 0.8

**Umsetzung:** True Color und Moduserweiterungen über Profilmanifest freigeben, nicht über visuelles Theme.

**UTE-T-07 – Verifikation:** Exakte Farbwerte und Behandlung unbekannter Sequenzen testen.

**Soll-Ergebnis:** Jede deklarierte Erweiterung hat einen bestandenen Test und dokumentierte Profilzuordnung.

**Status:** NOT TESTED

### UTE-S-08

**Anforderung:** [UTE-R-08](REQUIREMENTS.de.md#ute-r-08) · **Priorität / Meilenstein:** M / 0.8

**Umsetzung:** Eingabeschicht liest Moduszustand; UI erzeugt typisierte Ereignisse; Controller informiert PTY/SSH/Telnet soweit ausgehandelt.

**UTE-T-08 – Verifikation:** Bytes für Tasten, Maus und Einfügen erfassen; Größenweitergabe und Moduswechsel prüfen.

**Soll-Ergebnis:** Host erhält definierte Bytes nur im aktivierten Modus; Größenänderung erhält dokumentierten Zustand und meldet Geometrie.

**Status:** NOT TESTED

### UTE-S-09

**Anforderung:** [UTE-R-09](REQUIREMENTS.de.md#ute-r-09) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** Renderer-Themes und optionale Effekte (Scanlines, Leuchten, Krümmung) nutzen lesende Snapshots; reduzierte Effekte verfügbar.

**UTE-T-09 – Verifikation:** Engine-Zustand und Verkehr vor/nach Themewechsel vergleichen; Kontrast und Bildzeiten prüfen.

**Soll-Ergebnis:** Themewechsel lässt Zellen, Hostbytes und TERM unverändert; Effekte abschaltbar.

**Status:** NOT TESTED

### UTE-S-10

**Anforderung:** [UTE-R-10](REQUIREMENTS.de.md#ute-r-10) · **Priorität / Meilenstein:** M / 0.2

**Umsetzung:** Native OS-APIs, eigener asynchroner Adapter, validierte Einstellungen und begrenzte Warteschlangen; Rechte über OS, niemals sudo.

**UTE-T-10 – Verifikation:** PTY-Paar und Hardware-Loopback; Baudrate/Parität/Fluss, Break-Fähigkeit und rohe/angepasste Zeilenenden prüfen.

**Soll-Ergebnis:** Loopback und mindestens ein realer Adapter/Gerät tauschen erwartete Bytes aus; nicht unterstützte Einstellungen/Fehler explizit.

**Status:** NOT TESTED

### UTE-S-11

**Anforderung:** [UTE-R-11](REQUIREMENTS.de.md#ute-r-11) · **Priorität / Meilenstein:** M / 0.2

**Umsetzung:** Ports soweit möglich über stabile OS-Metadaten identifizieren; bei Fehler schließen, Sendewarteschlange löschen, Ersatzgerät nie erraten.

**UTE-T-11 – Verifikation:** Unter Last abziehen, Zugriff verweigern, Gerät belegen, anderen Adapter anschließen; kein Replay.

**Soll-Ergebnis:** Abziehen/belegt/fehlende Rechte zeigen verständlichen Status; Wiederverbindung erfordert Auswahl und spielt keine Befehle ab.

**Status:** NOT TESTED

### UTE-S-12

**Anforderung:** [UTE-R-12](REQUIREMENTS.de.md#ute-r-12) · **Priorität / Meilenstein:** M / 0.4

**Umsetzung:** POSIX-PTY-Adapter startet ausgewählte ausführbare Datei mit Argumentvektor und kontrollierendem Terminal, behandelt Fenstergröße, Kindprozessende und Abbruch; keine implizite Shell-Interpolation.

**UTE-T-12 – Verifikation:** Interaktive Shell/vim, stty size, Ctrl-C, Exitcode, wiederholtes Schließen und fehlgeschlagenes exec.

**Soll-Ergebnis:** Shell, Vollbildanwendung und Exit/Interrupt funktionieren als normaler Nutzer; kein verwaister Kindprozess beim Schließen.

**Status:** NOT TESTED

### UTE-S-13

**Anforderung:** [UTE-R-13](REQUIREMENTS.de.md#ute-r-13) · **Priorität / Meilenstein:** M / 0.5

**Umsetzung:** Asynchroner Socketadapter, DNS-/Connect-Timeouts, begrenzte Schreibpuffer; kein impliziter Listener oder Protokollfallback.

**UTE-T-13 – Verifikation:** Loopback-Bytekorpus, Timeout, Half-Close, abgelehnte Verbindung und abgebrochene Warnung.

**Soll-Ergebnis:** Lokaler Testserver spiegelt beliebige Bytes einschließlich 0xff; Klartextwarnung und Abbruch verfügbar.

**Status:** NOT TESTED

### UTE-S-14

**Anforderung:** [UTE-R-14](REQUIREMENTS.de.md#ute-r-14) · **Priorität / Meilenstein:** M / 0.5

**Umsetzung:** Separate Telnet-Zustandsmaschine mit begrenzter Subnegotiation, Options-Allowlist, NVT/Binärbehandlung und NAWS/TTYPE bei Zustimmung.

**UTE-T-14 – Verifikation:** IAC-Sequenzen fragmentieren, unbekannte Optionen, doppeltes IAC und Verhandlungsfluten; Nutzdaten und Warnung prüfen.

**Soll-Ergebnis:** Telnet-Steuerbytes erscheinen nicht als Text; unterstützte Verhandlung endet ohne Schleifen; Warnung nicht still umgehbar.

**Status:** NOT TESTED

### UTE-S-15

**Anforderung:** [UTE-R-15](REQUIREMENTS.de.md#ute-r-15) · **Priorität / Meilenstein:** M / 0.6

**Umsetzung:** Separat installierte gepflegte System-SSH-Fähigkeit (OpenSSH-Prozess als Kandidat) nach Freigabe orchestrieren; Identität/Auth/Abbruch belegen, keine unsicheren Overrides oder eigene Kryptografie.

**UTE-T-15 – Verifikation:** Kontrollierter SSH-Server: Erstzugriff, Schlüsselübereinstimmung, Konflikt, falsches Passwort, Schlüsselanmeldung, Resize, Netzverlust und Abbruch.

**Soll-Ergebnis:** Bekannter Host funktioniert; unbekannte/geänderte Schlüssel durchlaufen expliziten Vertrauensprozess; fehlgeschlagene/abgebrochene Anmeldung sendet keine Shell-Eingabe.

**Status:** NOT TESTED

### UTE-S-16

**Anforderung:** [UTE-R-16](REQUIREMENTS.de.md#ute-r-16) · **Priorität / Meilenstein:** S / 1.x

**Umsetzung:** Dokumentierte Jump-Fähigkeit des Backends verwenden; externes tmux/Screen nur nach expliziter Nutzereinrichtung; kein eigener Remote-Daemon ohne ADR.

**UTE-T-16 – Verifikation:** Zwei-Hop-Test mit abweichendem Zwischenschlüssel; Trennen und explizites Fortsetzen eines Remote-Multiplexers.

**Soll-Ergebnis:** Jeder Hop identitätsgeprüft; dokumentiertes tmux-/Screen-Verhalten von UTE-Reconnect unterschieden.

**Status:** NOT TESTED

### UTE-S-17

**Anforderung:** [UTE-R-17](REQUIREMENTS.de.md#ute-r-17) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** Versioniertes validiertes JSON in XDG-Konfiguration, UUIDs, atomare Schreibvorgänge, sichere Migration und explizite Importkonfliktlösung; Geheimnisse nur als Referenzen.

**UTE-T-17 – Verifikation:** Roundtrip, doppelte UUID, beschädigte Datei, Schreibfehler, Migration und Neustart; Export inspizieren.

**Soll-Ergebnis:** Neustart erhält Profile; Export/Import ohne Geheimnisse; ungültiger Import überschreibt keine Daten.

**Status:** NOT TESTED

### UTE-S-18

**Anforderung:** [UTE-R-18](REQUIREMENTS.de.md#ute-r-18) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** SessionManager besitzt getrennte Controller und Transport-/Engine-Instanzen; Eingabe über unveränderliche Sitzungs-ID und aktuellen Fokus routen.

**UTE-T-18 – Verifikation:** Parallele lokale/SSH-/Serial-Tests; schnellen Wechsel unter Ausgabe prüfen; eine schließen, andere unbeeinflusst.

**Soll-Ergebnis:** Zwei parallele Sitzungen vermischen weder Ausgabe, Eingabe, Geheimnisse noch Vertrauen; aktives Ziel auch bei Fehler sichtbar.

**Status:** NOT TESTED

### UTE-S-19

**Anforderung:** [UTE-R-19](REQUIREMENTS.de.md#ute-r-19) · **Priorität / Meilenstein:** S / 0.9

**Umsetzung:** View-Layout referenziert Sitzungs-IDs; Abtrennen bindet Ansicht neu, nicht Transport; Fokus zentral verfolgen; kein verborgenes Broadcast.

**UTE-T-19 – Verifikation:** Teilen/Abtrennen/Andocken bei Ausgabe, Monitorwechsel und Vollbild verlassen; Routing prüfen.

**Soll-Ergebnis:** Unterstützte Layoutoperationen erhalten ein eindeutiges Eingabeziel, dieselbe aktive Sitzung und lesbaren Status; fehlende Layouts dokumentiert.

**Status:** NOT TESTED

### UTE-S-20

**Anforderung:** [UTE-R-20](REQUIREMENTS.de.md#ute-r-20) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** Freigegebener GUI-Arbeitsrahmen, gemeinsames Profilformular, Protokollpanels und Expertenbereiche; Eingaben an Anwendung delegieren, Validierung dort.

**UTE-T-20 – Verifikation:** Aufgaben nur per Tastatur; Standard/Expert wechseln ohne Eingabeverlust; Navigation nach Verbindungsfehler prüfen.

**Soll-Ergebnis:** Nutzer erledigt lokale, SSH- und Serial-Aufgaben ohne irrelevante Einstellungen; alle Einstellungen bleiben zugänglich.

**Status:** NOT TESTED

### UTE-S-21

**Anforderung:** [UTE-R-21](REQUIREMENTS.de.md#ute-r-21) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** Accessibility-APIs der freigegebenen GUI und Text-/Rasterrepräsentation evaluieren; sichtbarer Fokus, skalierbare Schrift, lokale Suche/Auswahl.

**UTE-T-21 – Verifikation:** Tastaturablauf, Screenreader-Grundbedienung, 100/200% DPI, Kontrastprüfung, Suche ohne Transportausgabe.

**Soll-Ergebnis:** Dashboard, Profilformular und Sitzungswechsel ohne Maus; lesbarer hoher Kontrast und 200% Skalierung; Verlaufssuche sendet keine Bytes.

**Status:** NOT TESTED

### UTE-S-22

**Anforderung:** [UTE-R-22](REQUIREMENTS.de.md#ute-r-22) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** Explizite Zustandsmaschine mit Abbruch und Generationsmarken; bei Trennung Warteschlangen leeren; Ressourcen einmalig schließen; begrenzte Fristen.

**UTE-T-22 – Verifikation:** Fehlerinjektion bei jedem Übergang, konkurrierendes Schließen/Verbinden, Wiederverbindung und Ressourcenlecktest.

**Soll-Ergebnis:** Fehler blockieren UI nicht; fehlgeschlagene Sitzung schließbar; Wiederverbindung schafft neuen Eingabekontext und sendet keine alten Befehle.

**Status:** NOT TESTED

### UTE-S-23

**Anforderung:** [UTE-R-23](REQUIREMENTS.de.md#ute-r-23) · **Priorität / Meilenstein:** M / 0.6

**Umsetzung:** Trust-Store nach SSH-Hostidentität/Port und Fingerabdruck; Policy blockiert ausstehende/geänderte Schlüssel, zeigt Fingerabdruck, speichert explizite Entscheidungen und Ablauf temporärer Ausnahmen.

**UTE-T-23 – Verifikation:** Erstzugriff, Schlüsselwechsel, Entzug, Ablauf mit Testuhr, getrennte Ports und Profile.

**Soll-Ergebnis:** Abweichender Schlüssel blockiert Zugriff; Entzug blockiert nächsten Aufbau und entwertet betroffene temporäre Rechte; andere Hosts unverändert.

**Status:** NOT TESTED

### UTE-S-24

**Anforderung:** [UTE-R-24](REQUIREMENTS.de.md#ute-r-24) · **Priorität / Meilenstein:** M / 0.6

**Umsetzung:** Credential-Provider liefert kurzlebige, begrenzte Handles; OS-Schlüsselbund falls verfügbar, sonst keine Persistenz; Fehler bereinigen, Authentifizierungsdialog ausschließen.

**UTE-T-24 – Verifikation:** Testpasswort/Schlüsselmaterial einsetzen; Exporte, Logs, Argumente und Fehler prüfen; fehlenden Schlüsselbund testen.

**Soll-Ergebnis:** Dateien, Prozessargumente und Diagnose nach Anmeldung inspiziert; kein Testgeheimnis aufgefunden.

**Status:** NOT TESTED

### UTE-S-25

**Anforderung:** [UTE-R-25](REQUIREMENTS.de.md#ute-r-25) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Parser erzeugt typisierte Absichten für standardmäßig verweigernden PolicyService; OSC 52 Lesen/Schreiben zunächst deaktiviert; Links bereinigt, Nutzerklick nötig; kein beliebiger Prozessstart.

**UTE-T-25 – Verifikation:** Bösartige OSC/DCS, Link-Schemata, überlange Nutzdaten, ungültiges Profil und Fensteranforderungen zuführen; OS-APIs überwachen.

**Soll-Ergebnis:** Blockierte Nebenwirkungen lassen OS-Zustand unverändert; erlaubte Benutzeraktion ist explizit, begrenzt und nachvollziehbar.

**Status:** NOT TESTED

### UTE-S-26

**Anforderung:** [UTE-R-26](REQUIREMENTS.de.md#ute-r-26) · **Priorität / Meilenstein:** M / 0.8

**Umsetzung:** Paste-Controller bindet Freigabe an Sitzungs-ID, Generation und Inhalt; Bracketed-Paste-Semantik bei Aktivierung beibehalten, nicht als Autorisierung behandeln.

**UTE-T-26 – Verifikation:** Mehrzeilige Daten/Steuerzeichen, Zielwechsel bei Bestätigung, Trennung und Abbruch; Schreibzugriffe prüfen.

**Soll-Ergebnis:** Abbruch sendet null Bytes; Bestätigung sendet nur geprüften Inhalt an gewählte Sitzung; Fokuswechsel entwertet offene Freigabe.

**Status:** NOT TESTED

### UTE-S-27

**Anforderung:** [UTE-R-27](REQUIREMENTS.de.md#ute-r-27) · **Priorität / Meilenstein:** M / 0.9

**Umsetzung:** Metadaten-Allowlist mit restriktiven Dateirechten und Rotation; Mitschnitte opt-in und separat, keine Zusage vollständiger Ausgaberedaktion; Aufnahme während lokaler Anmeldedialoge aussetzen.

**UTE-T-27 – Verifikation:** Standardabwesenheit, Rechte, Limit, voller Datenträger, Abbruch, Testgeheimnis in Diagnose und Mitschnittwarnung.

**Soll-Ergebnis:** Standardmäßig kein Mitschnitt; Aktivieren/Deaktivieren funktioniert; Logfehler sichtbar; Authentifizierungsdaten aus Diagnose ausgeschlossen.

**Status:** NOT TESTED

### UTE-S-28

**Anforderung:** [UTE-R-28](REQUIREMENTS.de.md#ute-r-28) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Inkrementelles begrenztes Parsing, geprüfte Arithmetik, begrenzte TX/RX und Historie, Backpressure oder explizite Trennung; Bytes nie still verwerfen und gültigen Zustand vortäuschen.

**UTE-T-28 – Verifikation:** Fragmentierungen, überlange OSC/DCS, riesige Geometrie, ungültiges UTF-8 und Fuzzkorpus; Snapshots und Speicher vergleichen.

**Soll-Ergebnis:** Freigegebene Limits greifen; beliebige Fragmentierung liefert gleiche gültige Ergebnisse; Fuzzing/Sanitizer ohne ungelösten Release-Blocker.

**Status:** NOT TESTED

### UTE-S-29

**Anforderung:** [UTE-R-29](REQUIREMENTS.de.md#ute-r-29) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Plattformrechte und Prozesslebensdauer explizit verwalten; Netzwerkclients nur ausgehend, sofern später nichts separat freigegeben wird; keine sudo-Helfer.

**UTE-T-29 – Verifikation:** Prozessbaum und Sockets prüfen; unprivilegierter Nutzer, verweigertes Gerät und parallele Sitzungen.

**Soll-Ergebnis:** Installation und Betrieb benötigen keine erhöhten Laufzeitrechte; keine unaufgeforderten Prozesse/Listener; Sitzungen können nicht gegenseitig schreiben.

**Status:** NOT TESTED

### UTE-S-30

**Anforderung:** [UTE-R-30](REQUIREMENTS.de.md#ute-r-30) · **Priorität / Meilenstein:** M / 1.0

**Umsetzung:** Eingehende Updates bündeln, geänderte Bereiche rendern, Paints statt Bytes zusammenfassen, asynchrone I/O und Messinstrumente; nur gemessene Engpässe optimieren.

**UTE-T-30 – Verifikation:** Kaltstart, Idle, Dauerausgabe, 4 Sitzungen, Speicherlimits und Eingabelatenz; Hardware/Konfiguration und Perzentile erfassen.

**Soll-Ergebnis:** Freigegebene Benchmark-Budgets mit reproduzierbaren Ergebnissen erreicht; keine Vergleichsbehauptungen ohne Nachweis.

**Status:** NOT TESTED

### UTE-S-31

**Anforderung:** [UTE-R-31](REQUIREMENTS.de.md#ute-r-31) · **Priorität / Meilenstein:** M / 1.0

**Umsetzung:** C++20/CMake/CTest vorgeschlagen, genehmigte GUI-Grundlage, Paket für verifizierte Debian-Ziele, Desktop-Eintrag/XDG; keine Cloud-Checks beim Start.

**UTE-T-31 – Verifikation:** Frische VM installieren, lokale/Serial-Tests offline, Upgrade, De-/Neuinstallation; Paketabhängigkeiten erfassen.

**Soll-Ergebnis:** Frische unterstützte Debian-Installation startet ohne Netzkonto/X11-Subsystem; Deinstallation erhält Profile außer bei ausdrücklichem Entfernen.

**Status:** NOT TESTED

### UTE-S-32

**Anforderung:** [UTE-R-32](REQUIREMENTS.de.md#ute-r-32) · **Priorität / Meilenstein:** S / 1.x

**Umsetzung:** OS-spezifische PTY-/Serial-/Credential-/Displayadapter, native CI soweit verfügbar; ConPTY und macOS-Provider später.

**UTE-T-32 – Verifikation:** Build/Paket/Laufzeit auf jeder deklarierten Plattform und realem Serial-Gerät; Matrix je Funktion.

**Soll-Ergebnis:** Plattformmatrix verzeichnet native Testergebnisse und Einschränkungen; keine ungetestete Zusage.

**Status:** NOT TESTED

### UTE-S-33

**Anforderung:** [UTE-R-33](REQUIREMENTS.de.md#ute-r-33) · **Priorität / Meilenstein:** S / 1.x

**Umsetzung:** Profilregistry und Adapter erweitern; gemeinsame Logik nutzen ohne anzunehmen, DEC-Generationen seien bloße Teilmengen.

**UTE-T-33 – Verifikation:** Separate Fixtures und vttest-/Referenzprüfungen je Generation; VT100 und xterm regressionsprüfen.

**Soll-Ergebnis:** Neues Profil hat explizite Fähigkeitsmatrix, TERM-Regel und unabhängig reproduzierte Testergebnisse.

**Status:** NOT TESTED

### UTE-S-34

**Anforderung:** [UTE-R-34](REQUIREMENTS.de.md#ute-r-34) · **Priorität / Meilenstein:** S / 1.x

**Umsetzung:** X11Provider mit Fähigkeitserkennung und eigenem Forwardingkanal; untrusted Forwarding bevorzugen soweit unterstützt, trusted nur nach ausdrücklicher Risikoakzeptanz; Display authentifizieren.

**UTE-T-34 – Verifikation:** Fehlender X-Server, deaktiviertes/aktiviertes Forwarding, Authfehler und expliziter trusted-Wunsch; keine pauschale xhost-Freigabe.

**Soll-Ergebnis:** Text funktioniert ohne X11; freigegebenes Forwarding zeigt Testanwendung; Ablehnung/fehlendes Display transparent.

**Status:** NOT TESTED

### UTE-S-35

**Anforderung:** [UTE-R-35](REQUIREMENTS.de.md#ute-r-35) · **Priorität / Meilenstein:** M2 / 2.0

**Umsetzung:** Separat überwachter Prozess mit evaluiertem X.Org/Xephyr/Xwayland oder Plattformprovider; Eigentümerschaft, Bereitschaft und Aufräumen verfolgen; rootless/verschachtelt soweit machbar.

**UTE-T-35 – Verifikation:** Test-X-Client starten, Providerabsturz, Arbeitsbereich/Vollbild, verwaiste Prozesse und Kerninstallation ohne X prüfen.

**Soll-Ergebnis:** Start/Stopp/Absturzbehandlung und Fokus funktionieren; Textkernpaket ohne verpflichtende Managed-Server-Abhängigkeit.

**Status:** NOT TESTED

### UTE-S-36

**Anforderung:** [UTE-R-36](REQUIREMENTS.de.md#ute-r-36) · **Priorität / Meilenstein:** M2 / 2.0

**Umsetzung:** Providerinstanzen pro Domäne, getrennte Zugangsdaten, lokale Sockets, OS-Isolationsbewertung; verschachtelten Server nicht mit Sandbox gleichsetzen; Freigaben beim Schließen entziehen.

**UTE-T-36 – Verifikation:** Domänenübergreifenden Zugriff versuchen, Listeneradressen/Cookie-Zugriff, Zwischenablage-/Eingabepolicy und Aufräumen prüfen; Restrisiken dokumentieren.

**Soll-Ergebnis:** Unberechtigte zweite Domäne greift im definierten Bedrohungsmodell nicht auf erstes Display zu; bei unbelegter Isolation Funktion gesperrt.

**Status:** NOT TESTED

### UTE-S-37

**Anforderung:** [UTE-R-37](REQUIREMENTS.de.md#ute-r-37) · **Priorität / Meilenstein:** C / 2.x

**Umsetzung:** Separate ADRs und Provider; keine eigene X11-Neuimplementierung; XDMCP bis Freigabe deaktiviert/nicht ausgeliefert.

**UTE-T-37 – Verifikation:** Reale historische Anwendung soweit vorhanden, Persistenznachweis, negative Netztests; nicht unterstützte Kandidaten zurückstellen.

**Soll-Ergebnis:** Keine Release-Zusage ohne Testumgebung, Sicherheitsbewertung und freigegebenen Umfang.

**Status:** NOT TESTED

### UTE-S-38

**Anforderung:** [UTE-R-38](REQUIREMENTS.de.md#ute-r-38) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** SBOM, SPDX-IDs, Copyright/Notices, transitive Abhängigkeiten, Link-/Prozessmodell und fixierte Quelle dokumentieren; permissive Kandidaten bevorzugen; Qt-Bedingungen separat prüfen.

**UTE-T-38 – Verifikation:** Manifest gegen verlinkte/verteilte Dateien und Paket prüfen; Lizenz-/Notice-Artefakte und fehlende unfreigegebene Abhängigkeiten bestätigen.

**Soll-Ergebnis:** Inventar enthält Versionen, Quellen, Lizenz, Pflichten und Entscheidung; ungeklärte Rechte verhindern Release.

**Status:** NOT TESTED

### UTE-S-39

**Anforderung:** [UTE-R-39](REQUIREMENTS.de.md#ute-r-39) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** CMake/CTest, Lint- und Sanitizer-Presets, CI, Architekturentscheidungen, Fixtures; kein spekulatives Pluginsystem; Buildartefakte ausschließen.

**UTE-T-39 – Verifikation:** Frischen Build und CI-Nachweis, Code-Review und Fehlerinjektion prüfen; Anforderungs-IDs in Änderungen verfolgen.

**Soll-Ergebnis:** Frischer Checkout baut/testet mit dokumentierter Umgebung; Review bestätigt sinnvolle Kommentare und explizite Entscheidungen.

**Status:** NOT TESTED

### UTE-S-40

**Anforderung:** [UTE-R-40](REQUIREMENTS.de.md#ute-r-40) · **Priorität / Meilenstein:** M / 1.0

**Umsetzung:** Englische technische IDs, .de.md-Partnerdokumente; versionierte Hilfe, Testberichte und Changelog; automatisierte Link-/ID-Prüfung sowie menschliches Übersetzungsreview.

**UTE-T-40 – Verifikation:** IDs/Links und Übersetzungsparität prüfen; Installationsanleitung auf frischem System ausführen; Nachweismatrix inspizieren.

**Soll-Ergebnis:** Beide Fassungen konsistent und verlinkt; jede unterstützte Fähigkeit auf Test und Releaseartefakt zurückführbar.

**Status:** NOT TESTED

### UTE-S-41

**Anforderung:** [UTE-R-41](REQUIREMENTS.de.md#ute-r-41) · **Priorität / Meilenstein:** M / 1.0

**Umsetzung:** Fixtures plus kontrollierte VM-/manuelle App-Matrix mit fixierten Versionen; TERM, Transport, Locale, Maße und Modus erfassen.

**UTE-T-41 – Verifikation:** Szenarioskripte mit interaktiver Checkliste, bereinigte Mitschnitte/Screenshots und Sollresultate; Regressionen mit IDs verknüpfen.

**Soll-Ergebnis:** Repräsentative Szenarien unterstützter Anwendungen bestehen mit korrektem Fokus, Layout, Tasten und Resize; nicht verfügbare als ungetestet markieren.

**Status:** NOT TESTED

### UTE-S-42

**Anforderung:** [UTE-R-42](REQUIREMENTS.de.md#ute-r-42) · **Priorität / Meilenstein:** M / 1.0

**Umsetzung:** Versioniertes Schema und atomarer Ersatz, letzte gültige Sicherung, lesender Recovery-Modus bei ungültigen Versionen; Layout getrennt wiederherstellen.

**UTE-T-42 – Verifikation:** Unterbrochenes Speichern, voller Datenträger, unbekanntes Schema, Downgrade und erneutes Öffnen simulieren; keinen Remote-Verbindungsaufbau bestätigen.

**Soll-Ergebnis:** Unterbrochener Schreibvorgang hinterlässt ursprüngliches oder vollständiges neues Profil; ungültige Konfiguration zerstört keine Daten und verbindet nicht automatisch.

**Status:** NOT TESTED


### UTE-S-43

**Anforderung:** [UTE-R-43](REQUIREMENTS.de.md#ute-r-43) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Unabhängige Spezifikationen und eigene Fixtures; zulässiges Quellstudium dokumentieren; Clean-Room-inspirierte Trennung soweit möglich. Zweifelhafte Änderungen isolieren; Abhängigkeitspolitik beachten.

**UTE-T-43 – Verifikation:** Herkunftsnachweise, Abhängigkeitsgraph, Build-/Paketinhalt auditieren; Beiträge auf ungenehmigten Fremdcode prüfen.

**Soll-Ergebnis:** Herkunft, Build-/Abhängigkeitsinventar und Beitragshistorie prüfen; keine integrierte fremde Terminalimplementierung oder nicht genehmigte Abhängigkeit; Referenzbeobachtungen getrennt vom Code.

**Status:** NOT TESTED

### UTE-S-44

**Anforderung:** [UTE-R-44](REQUIREMENTS.de.md#ute-r-44) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Unabhängige CMake-Targets im Monorepo; öffentliche Kontrakte/private Implementierung; gemeinsames Verhalten nach Tests extrahieren; kein vorzeitiges dynamisches ABI/Repo-Split.

**UTE-T-44 – Verifikation:** Bibliotheks-/Beispieltargets ohne GUI bauen; öffentliche Kontrakte, Graph und VT-/xterm-Regressionen soweit eingeführt testen.

**Soll-Ergebnis:** Jede implementierte Bibliothek ohne GUI separat build-/testbar, mit öffentlicher dokumentierter Schnittstelle, Lizenz, Abhängigkeiten und Beispielnutzer; keine Zyklen oder doppelte gemeinsame Parserlogik.

**Status:** NOT TESTED

### UTE-S-45

**Anforderung:** [UTE-R-45](REQUIREMENTS.de.md#ute-r-45) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Anwendungsfall-API mit typisierten Ergebnissen/offenen Entscheidungen; Fakes injizieren; UI delegiert; bei Nutzung erneut prüfen; Renderer ändert Modell nicht.

**UTE-T-45 – Verifikation:** Headless ungültiges/gültiges Profil, Rechte/Sitzungsübergänge; Dispatch-Spy für Button/Menü/Shortcut; keine verbotenen Include-/Link-Kanten prüfen.

**Soll-Ergebnis:** Gleiche Aktion per Button, Shortcut oder Headless-Harness liefert identisches validiertes Ergebnis; Anwendungstests ohne Display; kein Widget ruft Transport, Persistenz oder Policy direkt auf.

**Status:** NOT TESTED

### UTE-S-46

**Anforderung:** [UTE-R-46](REQUIREMENTS.de.md#ute-r-46) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Native Serial-/PTY-/Socketadapter; OS-/Distributionspakete als versionsfixierte Fähigkeiten bewerten, nie als automatische Erlaubnis; freigegebene Paketfähigkeit vor Vendoring/Laufzeitdownload. GUI-Grundlage, Credential-Speicher und SSH-/X11-Prozesse separat bewerten. SSH-Adapter startet/überwacht eine freigegebene gepflegte Systemimplementierung; UTE implementiert keine SSH-Kryptoprimitiven.

**UTE-T-46 – Verifikation:** Build, tatsächliche Links/Prozesse, Paket/SBOM mit genehmigtem Register vergleichen; SSH-Sicherheit nachweisen oder blockiert markieren.

**Soll-Ergebnis:** Genehmigtes Abhängigkeitsregister dokumentiert Zweck, Version, Lizenz, Notwendigkeit, Distribution/Link-/Prozessmodell und Alternativen; keine neue Abhängigkeit ohne Gate.

**Status:** NOT TESTED

### UTE-S-47

**Anforderung:** [UTE-R-47](REQUIREMENTS.de.md#ute-r-47) · **Priorität / Meilenstein:** M / 0.1

**Umsetzung:** Eine `IPresentationAdapter`-Grenze über Anwendungsbefehlen und lesendem View-State definieren. Ein fixiertes SASD-UI-Toolkit-Target zuerst evaluieren; in `app/presentation/sasd-ui` (oder gleichwertig) isolieren, keine Toolkit-Typen in Anwendung/Domänenbibliotheken. Qt/anderer Adapter nur nach dokumentierter Fallbackfreigabe.

**UTE-T-47 – Verifikation:** Kern/Anwendung mit deaktivierter GUI bauen/testen; soweit verfügbar Minimal-SASD-UI-Adapter und Spy-Dispatch der Controls kompilieren; Abhängigkeitsgraph, Plattform-/Paket-/Lizenz-/Sicherheits-/Barrierefreiheitsnachweise prüfen. Fallbackentscheidung bei fehlender Pflichtfähigkeit durchspielen.

**Soll-Ergebnis:** Exakter bevorzugter Kandidat und Nachweise erfasst; alle Controls delegieren benannte Anwendungsmethoden; Headless-Targets unabhängig; unzureichender Toolkit-Status offen statt durch kopierte Fachlogik verdeckt.

**Status:** NOT TESTED

### UTE-S-48

**Anforderung:** [UTE-R-48](REQUIREMENTS.de.md#ute-r-48) · **Priorität / Meilenstein:** C / 3.0

**Umsetzung:** Separates SASD-eigenes Blockterminalpaket (Arbeitsname `sasd-terminal-3270`) mit Record-Framing, 3270-Datenstromparser, abgebildetem Puffer/Feldern, AID-Eingabe und explizitem EBCDIC-/Codepage-Dienst. TN3270/TN3270E-Codec besitzt Telnet-Verhandlung, EOR-Records, Geräte-/LU-/Funktionsverhandlung und TN3270E-Header. Darf übergeordneten Sitzungs-/Präsentationsvertrag erfüllen, aber keine `ITerminalEngine`-Annahmen mit VT-Bytestromzwang. 1052/2260 separat erforschen; 5250 nicht in diesen Umfang ziehen.

**UTE-T-48 – Verifikation:** Unabhängig abgeleitete Fixtures für fragmentierte Records, EOR, Befehle/Orders/Adressen, geschützte Felder, AID-Tasten, Codepage-Roundtrips, fehlerhafte/überlange Records, TN3270E-Verhandlungs-/Headerfehler, Abbruch und Reconnect. Architekturtests verweigern Abhängigkeiten des 3270-Parsers auf VT/xterm-Parser. Nur gegen autorisierte Referenzhosts/-emulatoren und gerätespezifische Manifeste prüfen.

**Soll-Ergebnis:** Genehmigter V3-ADR und Prototypnachweise zeigen korrekte Blocksemantik, begrenzte feindselige Eingaben und ehrliche Geräte-/Protokollmatrix; VT/xterm-Regressionen unverändert.

**Status:** NOT TESTED

## 7. Testdurchführung und Release-Nachweise

Jeder UTE-T-XX-Nachweis ist geplant, nicht ausgeführt. Deterministische Byte-Fixtures enthalten exakte Eingabe, Fragmentierungsgrenzen, Sollraster/Cursor/Modi/Antworten und erwartete Nebenwirkungen. Bildschirmzustand getrennt vom gerenderten Screenshot prüfen. Reale Transportmitschnitte soweit passend abgleichen. Integrationstests nutzen isolierte Endpunkte und Wegwerfkonten; feindselige Eingaben nie gegen Produktivsysteme testen. Unit-, Integrations-, Hardware-, Sanitizer-/Fuzz-Tests sowie manuelle Barrierefreiheits-/Kompatibilitätschecklisten pflegen. Jeder Defekt erhält soweit möglich ein minimiertes Fixture.

| Testebene | Werkzeuge / Daten | Bestehenskriterium |
|---|---|---|
| Unit | CTest + ausgewähltes C++-Harness, Testuhr/-transport, Sitzungs-/Policy-Spies | Deterministische Ergebnisse; alle Pflicht-Unit-Fälle bestanden |
| Emulationskonformität | DEC-Handbücher, ECMA-48, xterm-Doku, vttest und Fixtures | Manifestspezifische Pflichtfälle bestehen; nicht unterstützt/ungetestet explizit dokumentiert |
| Transportintegration | PTYs, Echo-/Telnet-Fixture, lokaler SSH-Server, realer Serial-Loopback/Gerät | Erwartete Bytes/Zustände und Negativfälle; reale Serial-Hardware für Release nötig |
| Sicherheit | Sanitizer, Fuzzkorpus, bösartige Sequenzen, Testgeheimnisse, verspätete Callbacks | Kein ungelöster Absturz, keine unautorisierte lokale Aktion, Trust-Bypass, Secret-Leck oder sitzungsübergreifender Schreibzugriff |
| Bedienbarkeit | Szenarien für Tastatur/Skalierung/Kontrast und manuelles Review | UC-01–07 auf deklarierter Plattform bestanden; später UC-08 |
| Performance | Protokollierte Referenzhardware, fixierter Build, 5 Kaltstarts und wiederholte Lasttests | Freigegebene Budgets aus Lastenheft; p95, CPU, Spitzen-RSS und Einstellungen melden |
| Distribution | Frische VM, Installieren/Upgrade/Deinstallieren offline, Abhängigkeits-/Lizenz-/SBOM-Prüfung | Installierbarer Kern, Doku passt zum Paket, keine X11-Subsystem-Abhängigkeit |

Pro Manifest Sequenzfamilie/Kennung, Encoding, Tastatur-/Mausmodi, Geometrie, erwartete Antwort, TERM/terminfo, Referenz und Test-ID nennen. TERM=vt100 oder xterm-256color erst setzen, wenn zugehörige Pflichtfähigkeiten verifiziert sind; bei engerem Umfang passenden getesteten terminfo-Eintrag samt Installation veröffentlichen oder Profil zurückhalten. Protokollfehler von nicht unterstützten Fähigkeiten unterscheiden. Ein vttest-PASS allein beweist keine vollständige Kompatibilität.

Vorläufiger Benchmark-Ablauf: Releasebuild ohne Effekte ausführen, Kaltstart vom Start bis nutzbarem Dashboard messen, 60 s Leerlauf mit einer ruhigen verbundenen Sitzung, dann vier parallele Sitzungen mit deterministischer Ausgabe aggregiert 1 MiB/s und Historie gemäß Lastenheft belasten; Spitzen-/Dauer-RSS, Hinweise auf Byteverlust/Warteschlangengrenzen, Eingabe-zu-Echo-Latenz und CPU messen. Mit CRT-Effekten wiederholen und separat erfassen. Ändert Backpressure den tatsächlichen Durchsatz, erreichte Last berichten und keinen Benchmark-Erfolg behaupten. Endgültige Budgets brauchen Freigabe.

Vorschlag Nachweisdatei: `tests/evidence/<release>/<test-id>-<platform>.md` mit Soll/Ist, Build-SHA, Befehl, Fixture-Hash, Plattform, Datum, Reviewer und Status. Separate Kompatibilitäts- und Plattformmatrix pflegen; automatisierte Prüfungen validieren eindeutige Anforderungs-IDs, verknüpfte Umsetzungs-/Test-IDs und passende englisch/deutsche Paare. Sicherheitsprüfungen soweit möglich in CI; Serial-Hardware-/manuelle und X11-Tests benötigen explizite Nachweise statt erfundener CI-PASS-Ergebnisse.

## 8. Umsetzungspakete und Gates

| Phase | Liefergegenstand | Gate |
|---|---|---|
| 0.1 | ADRs E-01–04/E-07, Headless-Build, eigener Terminalkern, Testtransport, Anwendungsschnittstelle, optionale freigegebene Minimal-GUI | Lizenzreview, sauberer Build/Test, Fixtures und Headless-Nachweis |
| 0.2 | Serial-Adapter, UI-Einstellungen, Hardware/Rechte | Realer Adapter und Negativfälle bestehen |
| 0.3 | VT100-Manifest und Profilverhalten | vttest/Fixtures entsprechen freigegebenem Umfang; Abweichungen dokumentiert |
| 0.4 | POSIX-PTY | Shell, Resize, Signale und Kindprozesslebenszyklus bestehen |
| 0.5 | Raw und Telnet | Klartextpolicy und Verhandlung bestehen |
| 0.6 | SSH-Identität/Auth, Credential-Integration | Hostschlüsselkonflikt, Trust-Review und Abbruch bestehen |
| 0.7/0.8 | xterm/ANSI/Unicode/Eingabe/Farbe/Alternativbildschirm | Moderne Anwendungen und sicheres Einfügen verifiziert |
| 0.9 | Profile, Dashboard, Tabs, Style, Diagnose, Wiederherstellung | UC-Abläufe, Migration, Ressourcen-/Sicherheitstests |
| 1.0 | Debian-Paket, Doku, SBOM, Release-Nachweise | Alle Muss-Tests bestanden; Review der S-Abweichungen; Auftraggeberabnahme |
| 1.x | Weitere verifizierte Profile/Plattformen, Jump-Hosts und optionales vorhandenes X11-Forwarding | Eigenes Feature-Gate und aktualisierte Kompatibilitätsmatrix |
| 2.0+ | Verwaltete Grafikprovider, spätere Persistenz | Separater Build/Paket und explizite Sicherheits-/Isolationsabnahme |
| 3.0 | IBM-Mainframe-Discovery; separat paketierter 3270/TN3270E-Prototyp | Genehmigter ADR, autorisierte Host-/Gerätefixtures, Block-Engine-Trennung und Sicherheitsnachweis |
| 3.x+ | 1052-/2260-Profile oder weitere Familien erst nach Recherche; 5250 separat | Gerätespezifische Anforderungen, Evidenz und Auftraggeberfreigabe |

## 9. Risiken, offene Entscheidungen und Wartung

| Risiko | Gegenmaßnahme / Entscheidungsnachweis |
|---|---|
| Engine fehlt historisches Verhalten | Gleiche Fixtures über Engines; Adapter isolieren; engeres freigegebenes Profil statt falscher Kompatibilität |
| Lizenz/unübersichtliche transitive Abhängigkeit | E-01, SBOM/NOTICE, ggf. fachkundige Lizenzprüfung; ungeklärte Distribution stoppen |
| SSH-Kindprozess verbirgt Trust-Ereignisse | E-06; Backendpfad verwerfen, der Deaktivierung der Hostprüfung braucht |
| Unbegrenzte oder bösartige Terminaldaten | Policy, Limits, Fuzzing, Sanitizer und Sitzungsisolation ab erstem Prototyp |
| Serial-Hardware unterscheidet sich von PTY | Reale Adapter-/Host-Testmatrix; elektrische und OS-Grenzen ausdrücklich dokumentieren |
| Unicode-Breite weicht auf Host ab | Unicode-/Locale-Profilannahmen fixieren; strittige Breiten und Regressionsfixtures dokumentieren |
| Performance oder CRT-Kosten | Gleiche Last messen und Optionen anhand gemessener Tradeoffs wählen |
| X11 unterläuft lokale Isolation | Funktion aus, kontrollierte Provider/Zugangsdaten, unabhängige Isolationsbewertung; kein Release ohne Pflichtnachweis |
| Umfangswachstum/Portierungsaufwand | Debian-Kern zuerst; neues Protokoll/Plattform braucht ADR, freigegebene Anforderungen und Tests |
| Blockterminal in VT-Modell gezwängt | Separate 3270-Engine/Vertrag und Architekturtests; nur passende Sitzungs-/Präsentationsdienste teilen |

Vor Programmierfreigabe: Auftraggeberreview beider Spezifikationen, VT100-Pflichtumfang, Referenzhardware und unterstütztes OS festlegen, vorgeschlagene Limits/Benchmarks abstimmen, Experimentumfang E-01–E-09 definieren und aktuelle Versionen geltender SASD-Standards bestimmen. Eigenbibliotheken entwerfen; externe Grundlagen nur nach Nachweisen und Freigabe. Vor X11-Aufnahme Bedrohungsmodell und Provider-Weitergabe-/Berechtigungsanforderungen separat evaluieren.

Beide Sprachversionen, Anforderungen, Umsetzung, Tests und Kompatibilitätsnachweise in derselben Änderung aktualisieren; IDs und Historie erhalten, neue IDs für neuen Umfang anhängen. Abhängigkeitsupdates benötigen Schwachstellen- und Lizenzreview, fixierte Version und Regressionsergebnisse. Defekte und Architekturentscheidungen mit UTE-IDs verknüpfen. Restlücken in Release Notes dokumentieren. Auftraggeber genehmigt Releaseumfang/Nachweise; Speichern eines Entwurfs in Git ist keine Implementierungs- oder Distributionsfreigabe.

## 10. Referenzen

[Lastenheft](REQUIREMENTS.de.md), [README](../README.de.md), [MIT-Lizenz](../LICENSE), SASD-UTE-Markt-und-Technologierecherche-2026_12_18.md (gespeicherte Recherche des Auftraggebers, besonders E-01–E-12). Technische Evaluationsquellen: [libvterm](https://www.leonerd.org.uk/code/libvterm/), [Contour](https://github.com/contour-terminal/contour), [SASD UI Toolkit](https://github.com/Robin-Goerlach/SASD-UI-Toolkit), [Qt](https://www.qt.io/), [PuTTY](https://www.chiark.greenend.org.uk/~sgtatham/putty/), [Tera Term](https://teratermproject.github.io/index-en.html), [Kermit 95](https://github.com/davidrg/ckwin), [DEC-Handbücher](https://bitsavers.org/pdf/dec/terminal/), [xterm-Sequenzen](https://invisible-island.net/xterm/ctlseqs/), [vttest](https://invisible-island.net/vttest/vttest.html), [OpenSSH](https://man.openbsd.org/ssh), [X.Org](https://www.x.org/), [Xwayland-Architektur](https://wayland.freedesktop.org/docs/book/Xwayland.html), [IBM-3270-Einführung](https://www.ibm.com/docs/en/zos-basic-skills?topic=enhanced-introduction-3270-terminal), [RFC 2355](https://www.rfc-editor.org/rfc/rfc2355), [SPDX](https://spdx.dev/). Konkrete Releases und Dokumentation zum Evaluationszeitpunkt prüfen.
