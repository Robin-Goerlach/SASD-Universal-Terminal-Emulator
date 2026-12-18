# SASD UTE – Teststrategie und Testinfrastruktur

[English](TESTING.md) | Deutsch

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: Planungsentwurf zur Freigabe**

> **Implementierungsstand 18.12.2026:** [Phase 0.1 – Build, Kern-API und Teilnachweis](PHASE-0.1.de.md). P02/P03/einfacher P04 sind begonnen und lokal getestet; die vollständigen Gates bleiben offen. Die nachfolgenden Planungsangaben sind keine vollständige Funktionsabnahme.


## 1. Qualitätsziele

Verhalten nachweisen, nicht Codeumfang oder Screenshots. Jedes UTE-R mit UTE-S und UTE-T im [Pflichtenheft](FUNCTIONAL-SPECIFICATION.de.md) verknüpft. Die 48 vollständigen Abnahmetests bleiben offen; erste Teilfälle wurden ausgeführt (siehe Teilnachweis). Bibliotheken, Domäne und Anwendung ohne GUI/Display testbar; Business-Tests rufen dieselben Methoden wie Buttons auf. Dieses Dokument ergänzt Unterfälle/Nachweisregeln, keine neuen Anforderungs-IDs. Soweit möglich unabhängige Verifikation.

## 2. Testebenen

| Ebene | Umfang | Nachweis |
|---|---|---|
| Unit | Tokenizer, Zellen, Cursor, Zeichensätze, Tastencodierung, Telnetoptionen, Policy und Validatoren | C++-Standalone-Harness/CTest, deterministische Fixtures |
| Bibliothekskontrakt | öffentliche Header, unabhängiger Beispielnutzer, Fehler, Ressourcengrenzen und Abhängigkeiten | Standalone-CMake-Target/Build, Compile-/Link-/Graphchecks |
| Anwendung | SaveProfile/OpenSession/RequestPaste/etc. mit Fakes | Headless-Tests prüfen Ergebnis, Zustand, Anfragen, Nebeneffektanzahl |
| Integration | Serial/PTYs, TCP/Telnet, lokaler SSH-Server falls freigegeben, Speicherung | temporäre isolierte Endpunkte, exakte Bytemitschnitte, Negativfälle |
| Konformität | DEC-/ECMA-48-/xterm-Schnittstellendoku, vttest, reale Apps | exakte Bytes/Zellen/Modi/Antworten, Profilmanifest |
| GUI | Dispatch, Bindung, Rendering, Fokus, Tastatur/Barrierefreiheit | genehmigter GUI-Smoke/manuelle Checkliste; Fachlogik außerhalb |
| Hardware | reales Serialgerät/-adapter, Abziehen, elektrische/Treiberunterschiede | Laborprotokoll, bereinigte Bytespur |
| Sicherheit/Last | feindselige Eingaben, Negative Trust, Secrets, Races, Erschöpfung | Sanitizer/Fuzz, Testuhr, isolierte VMs |
| Release | saubere Installation/Upgrade/Deinstallieren offline, Doku, SBOM | Debian-VM und reale Hardware soweit erforderlich |

Zunächst Standard-C++-Assertions/CTest; externes Harness nur mit Freigabe. Kandidatenpresets headless-debug, headless-release, sanitizers (ASan/UBSan), fuzz, gui-debug (genehmigte Grundlage), package-release. Debug/Release testen; Sanitizer Entwicklungswerkzeuge nach Bewertung. Für den Kernprototyp ausgeführte Befehle (Teilnachweis siehe oben):
```sh
cmake -S . -B build/headless -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON
cmake --build build/headless
ctest --test-dir build/headless --output-on-failure
```
Generierte Buildoutputs nicht in Git. Tatsächliche Befehle, Exit, Toolchain, Version und Commit erfassen. Keine ungenehmigten automatischen Downloads. Headless-Build ohne GUI-Toolkit.

## 3. Fixtures und Sollzustand

Vorgesehene Ordner tests/fixtures/{vt,ansi,xterm,telnet,unicode,security,profiles,mainframe/3270}, tests/integration/{memory,serial,pty,tcp,telnet,ssh}, tests/conformance, tests/fuzz, tests/hardware, tests/evidence und Bibliothekstests; app/application/tests sowie app/presentation/tests separat. Fixture erfasst Quelle/Spezifikation/Version oder eigenes Szenario, ID, UTE-T, Profil/Geometrie/Locale, Startzustand, Bytefluss hex/erzeugte Notation, Teilungen, Sollraster (Codepoints/Attribute/Breitflags), Cursor, Modi, Antworten, typisierte Nebenwirkungsanfragen und Resultat. Expliziter Reset. Soll unabhängig aus Spezifikation ableiten; logischen Bildschirm unabhängig vom Screenshot prüfen. Gesamten Strom, jede Teilung kurzer Fälle, deterministisch gesäte Teilung langer, fehlerhafte/überlange Fälle und Abbruch. Regression minimieren/Herkunft sichern. Keine fremden Fixtures/Code kopieren; Referenzprogramme Black-Box-Vergleich und bei Spezifikationswiderspruch nicht normativ.

## 4. Abnahmeabdeckung

| IDs | Unterfälle | Erwartet |
|---|---|---|
| T-01–04 | gleiches Profil Memory/Serial, Fragmentierung, Ursprung/Scrollbereich, Umbruch, Reset, Charset, Keypad, verifizierte 80/132 | gleiche Snapshots/Antworten im normativen Umfang |
| T-05–09 | SGR, Alternativscreen, breites/kombinierendes UTF-8 am Rand, split/ungültige Bytes, Mausmodi, Themewechsel | moderne Semantik; Theme ändert keine Bytes/Zustand/TERM |
| T-10–11 | Serialparameter/Flow/Break, Loopback, belegt/verweigert/abgezogen/ersetzt | exakte unterstützte Bytes, Fehler sichtbar, kein Replay |
| T-12 | Shell, stty Resize, Interrupt, exec-Fehler, Close/Exit | korrektes PTY, kein verwaistes Kind |
| T-13–14 | Raw-Binär ff, fragmentiertes IAC, unbekannte Optionen, NAWS/TTYPE, Abbruch | begrenzte Verhandlung/exakter Strom; Abbruch kein Socket |
| T-15,23–24 | bekannter/unbekannter/geänderter Schlüssel, Entzug/Ablauf, falsche Auth, Abbruch, Testgeheimnis | Konflikt blockiert, kein Downgrade oder Secretpersistenz |
| T-16 | später Zwei-Hop-Konflikt und expliziter Remote-Multiplexer | alle Identitäten geprüft, Reconnect kein Replay |
| T-17,42 | Import UUID-Kollision, ungültiges Schema, Executable-Feld, voller Datenträger, unterbrochener Save/Neustart | Altdaten erhalten, kein Auto-Connect/Exec/Trust |
| T-18–22,45 | parallele Sitzungen, Fokus/Altcallbacks, Split/Detach, Abbruch, App-Befehle/UI-Dispatch | Zielisolation und gleiche Aktion unabhängig GUI |
| T-25–29 | bösartige OSC/DCS, unsicherer Link, Pastekontextwechsel, Abbruch, Prozess-/Socketprüfung und Limits | keine unautorisierte Wirkung, Altbytes oder Privilegien |
| T-30–33,40–41 | Last, sauberes Paket, Profil-/Plattformmatrizen, Apps und Dokuparität | Belege deklarierter Fähigkeiten/Schwellen |
| T-34–37 | später fehlender X-Server, Domänenauth, Absturz, Listener/Persistenz | unautorisierter Zugriff verweigert; Kern unabhängig |
| T-38–39,43–44,46 | Herkunft/NOTICE/SBOM, sauberer Build, unabhängige Targets, Graphkanten, Abhängigkeitsaudit | Eigencode, keine ungenehmigte Lib, Headless-Beleg |
| T-47 | fixierter SASD-UI-Toolkit-Adapter, Control-Dispatch, Headless-Graph und Fähigkeits-/Fallbackentscheidung | bevorzugter Kandidat belegt; kein Toolkit-/Fachlogikleak in Kern |
| T-48 | spätere 3270/TN3270E-Records/EOR, Felder, AID, Codepages, Verhandlung, fehlerhafte/begrenzte Eingabe und Parsergraph | korrekte Blocksemantik, keine VT-Parserkopplung, ehrliche Gerätematrix |

Tabelle kürzt UTE-T-IDs ab, Pflichtenheft normativ. Status NOT TESTED bis tatsächlicher Test.

### 4.1 Anwendungstests dünner Präsentation

Fake-Transport, Repository, Trust, Credential-Speicher, Uhr, Prozessrunner, Nebenwirkungssink und Ereignisrekorder injizieren. Controller ohne GUI erzeugen. Ungültiges Profil speichern → Feldfehler/null Writes; gültig → ein Write. Legacy-Connect → offene Risikofreigabe, null Socket vor Zustimmung. SSH unbekannt/Konflikt → typisierte Anfrage/Ablehnung; keine interaktive Shell vor Verifikation. Mehrzeiliges Paste → offene Freigabe für Ziel/Inhalt/Generation; Abbruch, Fokuswechsel oder Reconnect → null Bytes. Zwei Sitzungen verwoben → unabhängige Snapshots und nur Ziel erhält Eingabe. Späte Callbacks alter Generation ignorieren. GUI-Smoke nutzt Spy-Anwendung: Button, Menü, Tastatur delegieren identische Methode mit typisierten Args. UI stellt dar/erfasst, entscheidet nicht. Targetgraph/Includes mechanisch prüfen; Anwendung ohne GUI bauen. Bestandener Widget-Test ersetzt keinen Headless-Business-Test.

### 4.2 Zukünftige IBM-Blockterminaltests

V3-Fixtures werden unabhängig aus öffentlichen IBM-/RFC-Spezifikationen abgeleitet und verwenden Record-Sollzustände statt VT-Bildschirmstromerwartungen. Telnet-/TN3270E-Verhandlung getrennt von 3270-Datenrecords erfassen; Positionen des abgebildeten Puffers, Feldattribute/-schutz, Cursor, AID und exakte codierte Antworten prüfen. Jede Teilung kurzer Records, fehlendes/doppeltes EOR, ungültige Adresse/Order/Header, nicht unterstützte Funktion/Gerät, maximale ausgehandelte Größen, Codepagefehler, Abbruch und Reconnect ohne Replay testen. Referenzhosts/-emulatoren ausdrücklich autorisieren/fixieren; beobachtete Kompatibilität erweitert nicht automatisch die deklarierte Gerätematrix. Historische 1052/2260 und 5250 brauchen eigene Fixtures/Anforderungen.

## 5. Konformität, Barrierefreiheit und Hardware

Je Fähigkeit Profil/Version, Spezifikation, Encoding/Modus, Sequenz, Sollzustand/-antwort, TERM/terminfo, Test-ID/Status/Lücken erfassen. Vollständige VT100-/xterm-Zusage ohne Umfang/Evidenz verboten. vttest allein unzureichend. Reale vim, htop, tmux, Screen, Midnight Commander, ncurses und Turbo Vision soweit verfügbar; genaue Versionen, Locale, TERM, Maße und Transport erfassen. Nur Wegwerfdateien/VMs. Tastatur-only Profil/Connect/Switch/Disconnect, 100/200% DPI, hoher Kontrast, Status nicht nur Farbe, grundlegender Screenreaderreview; keine unbelegte Accessibility-Zusage.

Physisches Serialinventar: Adapter/Host, RS-232 vs anderer elektrischer Standard, Kabel/Treiber, unterstützte Geschwindigkeit/Flow; Loopback, Verweigerung, Abziehen/Gerätetausch. PTY Simulation keine Hardwareabnahme. Nur autorisierte isolierte Laborendpunkte.

## 6. Ressourcen- und Sicherheitstests

Feindselige Bytefixtures (überlange OSC/DCS, ungültiges Unicode, Geometrieüberlauf, Telnetfluten), Lebenszykluswechsel, async Close, voller Datenträger und Logrotation. Fuzz-/Sanitizerläufe erfassen Seed/Korpus, Flags, Zeitbudget, Exit und minimierte Regression. Ungelöste unautorisierte Wirkungen, Lecks, Speicherfehler, Absturz, sitzungsfremde Writes blockieren Release. Vorgeschlagener Debian-Referenzdesktop ≥4 logische CPUs, 8 GiB, SSD; vier 80×24-Sitzungen, 1 MiB/s aggregiert, Kaltstart ≤3 s, Idle-CPU ≤2 % eines logischen CPU-Kerns 60 s, Taste-lokales Echo p95 ≤50 ms, Dauer-RSS ≤512 MiB. Fünf Kaltstarts und wiederholte Last; tatsächlichen Durchsatz, Spitzen-/Dauer-RSS und p95 erfassen, CRT aus/an separat. Ziele, keine Messwerte; nach Experimenten freigeben. Speicher-/Queuegrenzen aus Sicherheitsdoku prüfen.

## 7. CI und Nachweise

Je Commit sauberer Headless-Build, Unit-/Anwendungs-/Kontrakttests, Architekturgrenzen, IDs/Links/Sprachparität. Kontrollierte Integration soweit möglich; Sanitizer-/Fuzz-/Lastjobs nur genehmigt, keine Produktivhosts oder Secrets. Manuelle Hardware-/GUI-/Sicherheitsprüfung vor Release. Native Matrix statt Cross-Compile-Zusage. Übersprungen NOT TESTED/BLOCKED, nie PASS. Vorgeschlagener Nachweispfad tests/evidence/<release>/<test-id>-<platform>.md; Felder Anforderungs-/Umsetzungs-/Test-/Unterfall-ID, Build-SHA, OS/Hardware/Toolchain, Fixture-Hash/Herkunft, Setup, Befehl, Soll/Ist, PASS/FAIL/BLOCKED/NOT TESTED, Zeitpunkt/Reviewer, Grenzen/Issue. Nur bereinigte Logs. Auftraggeberabnahme separat. Siehe [Roadmap](ROADMAP.de.md) und [Sicherheit](SECURITY.de.md).
