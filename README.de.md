# SASD Universal Terminal Emulator (UTE)

Deutsch | [English](README.md)

**Eine universelle Arbeitsumgebung für den Zugriff auf moderne und historische Computersysteme.**

SASD Universal Terminal Emulator ist als modulare, plattformübergreifende Anwendung für zeichenbasierte Terminals, serielle Konsolen, die Remote-Administration und in späteren Versionen grafische X11-Sitzungen konzipiert. Das Projekt soll die einfache Bedienbarkeit eines Terminalemulators mit der Flexibilität verbinden, die Systemadministratoren, Netzwerktechniker und Forscher beim Umgang mit unterschiedlichen Computergenerationen benötigen.

> **Projektstatus — Phase 0.1, vertikaler Headless-Prototyp:** ASCII-Raster/Cursor, Memory-Transport, Sitzungsbibliothek und Headless-Anwendungsdienst mit direktem GCC-Debug-/Release-Nachweis. Frühe CMake-/CTest-Builds von Kern/Transport bestanden; die Sitzungs-/Anwendungs-CMake-/CTest-Wiederholung ist durch die aktuelle Umgebung blockiert. Keine installierbare Version oder verifizierte Terminalkompatibilität. Weitere Funktionen unten bleiben Entwicklungsziele. Siehe [Build und Teilnachweis](docs/PHASE-0.1.de.md).

### VT100-Modus — Designentwurf

![SASD UTE-Designentwurf mit grüner VT100-Phosphoranzeige, serieller Konsole und Sitzungsverwaltung](docs/images/vt100-linux-terminal-console.png)

*Konzeptvisualisierung der geplanten Oberfläche mit optionalen CRT-Effekten und einer beispielhaften seriellen Linux-Sitzung. Kein Screenshot einer lauffähigen Anwendung.*

### Planungsdokumente

- [Lastenheft](docs/REQUIREMENTS.de.md) ([English](docs/REQUIREMENTS.md))
- [Pflichtenheft](docs/FUNCTIONAL-SPECIFICATION.de.md) ([English](docs/FUNCTIONAL-SPECIFICATION.md))

Planungsentwürfe zur Freigabe; Lasten-/Pflichtenheft Version 0.3, ergänzende Dokumente Version 0.2. Die begrenzte Headless-Implementierung ist freigegeben; weitere Funktionen bleiben ungeprüft.

- [Softwarearchitektur](docs/ARCHITECTURE.de.md) ([English](docs/ARCHITECTURE.md))
- [Sicherheitsarchitektur](docs/SECURITY.de.md) ([English](docs/SECURITY.md))
- [Entwicklungsroadmap](docs/ROADMAP.de.md) ([English](docs/ROADMAP.md))
- [Teststrategie](docs/TESTING.de.md) ([English](docs/TESTING.md))
- [Abhängigkeitsevaluation](docs/DEPENDENCY-EVALUATION.de.md) ([English](docs/DEPENDENCY-EVALUATION.md))
- [Agentenanweisungen](AGENTS.de.md) ([English](AGENTS.md))

## 1. Vision und Ziele

UTE soll eine gemeinsame, konsistente Benutzeroberfläche für verschiedene Computergenerationen und Kommunikationsprotokolle bereitstellen, ohne vom Anwender ein Verständnis sämtlicher technischer Details zu verlangen.

- Historische DEC-Zeichenterminals mit dokumentiertem und überprüfbarem Verhalten emulieren.
- Moderne Terminalanwendungen durch ANSI/ECMA-48 und schrittweise verifizierte xterm-Kompatibilität unterstützen.
- Reale Hardware über RS-232 und USB-Seriell-Adapter anbinden.
- Entfernte Rechner über SSH, Telnet und direktes TCP/IP erreichen sowie lokale Shells bereitstellen.
- Mehrere unabhängige Sitzungen und wiederverwendbare Verbindungsprofile unterstützen.
- Die Arbeitsumgebung um grafischen X11-Zugriff erweitern, ohne X11 zur Voraussetzung des Zeichenterminals zu machen.
- Portabilität, Wartbarkeit, Sicherheit, Barrierefreiheit und historische Kompatibilität gewährleisten.
- Die SASD Screen Design Philosophy, den SASD Development Standard und die SASD-Negative-Trust-Prinzipien von Beginn an berücksichtigen.

Das Projekt soll sowohl als Werkzeug für die tägliche Administration als auch als Plattform für historische IT-Forschung nutzbar sein. Es handelt sich nicht um einen vollständigen Rechneremulator, einen Virtual Machine Monitor oder einen Ersatz für ein Betriebssystem.

## 2. Zielgruppen und Anwendungsfälle

| Anwender oder Umgebung | Typische Verwendung |
| --- | --- |
| Linux-/UNIX-Administratoren | SSH-Sitzungen, lokale Shells, Log-Analyse, Konfiguration und Fehlersuche |
| Netzwerktechniker | Serielle Konsolen von Switches, Routern und anderen administrierbaren Geräten |
| Embedded-System-Entwickler | Serieller Zugriff auf Platinen, Bootloader und Diagnoseshells |
| Historische IT-Forschung | Zugriff auf DEC-, UNIX-, OpenVMS- und andere Systeme über kompatible Terminalprotokolle |
| SASD-R&D-Infrastruktur | Unabhängiger Konsolenzugriff, Labornetze und kontrollierte Administration |
| Entwickler von Terminalanwendungen | Tests von ncurses, Turbo Vision und anderen zeichenbasierten Anwendungen |
| Benutzer grafischer Anwendungen (später) | Entfernte X11-Anwendungen und grafische Sitzungen am lokalen Arbeitsplatz nutzen |

## 3. Geplante Terminalemulation

Emulationsprofile definieren das Terminalverhalten unabhängig vom verwendeten Kommunikationsweg. Jedes Profil benötigt einen dokumentierten Funktionsumfang und eigene Kompatibilitätstests.

| Profil | Geplanter Funktionsumfang |
| --- | --- |
| DEC VT52 | Historisches Zeichenterminalverhalten; spätere Erweiterung |
| DEC VT100 | Erstes historisches Referenzprofil |
| DEC VT102 / VT220 | Weitere DEC-Modi, Tasten und Steuersequenzen; schrittweise Entwicklung |
| ANSI / ECMA-48 | Standardisierte Zeichenattribute, Cursorbewegungen und Steuersequenzen |
| xterm | Praxistaugliche Kompatibilität mit modernen Anwendungen statt vollständiger Nachbildung von xterm |
| xterm-256color | Verifizierte erweiterte Farben und Terminalfunktionen |
| VT320 / VT420 / VT520 | Mögliche spätere Erweiterungen, abhängig von Spezifikationen und Testmöglichkeiten |

Zu den funktionalen Zielen gehören:

- Cursorpositionierung, Scrollbereiche, Zeilenumbruch, Tabulatoren, Bildschirm löschen sowie Einfügen und Löschen.
- DEC-Spezialgrafik, Zeichensätze, Cursor- und Ziffernblock-Anwendungsmodi, Gerätestatus und Identifikationsantworten.
- Historische 80-/132-Spalten-Modi sowie doppelt breite und doppelt hohe Zeichen, soweit vom Profil unterstützt.
- UTF-8, Unicode-Zeichenbreiten und kombinierende Zeichen für moderne Profile; historische Zeichencodierungen, wo erforderlich.
- ANSI-Farben, 256-Farben-Paletten und 24-Bit-Farben, soweit verifiziert.
- Alternativer Bildschirmpuffer, Scrollback, dynamische Größenänderung, Mausmeldungen und Bracketed Paste.
- Korrekte Tastenzuordnung einschließlich Funktionstasten, Modifikatortasten und besonderer Terminaltasten.
- Korrekte Verarbeitung fragmentierter oder fehlerhafter Eingaben und Begrenzung der Parser- und Bildschirmressourcen.

Ein Profil darf nur Funktionen gegenüber dem Host deklarieren, die tatsächlich implementiert und getestet sind (einschließlich seines TERM-Werts und der zugehörigen terminfo-Anforderungen). Die Unterstützung ausgewählter xterm-Sequenzen bedeutet keine vollständige xterm-Kompatibilität. Optionale Sixel-Grafik, Tektronix-Emulation und andere Spezialerweiterungen gehören nicht zum anfänglichen Umfang.

## 4. Geplante Verbindungen

| Kommunikationsweg | Verwendungszweck |
| --- | --- |
| RS-232 | Physische serielle Konsolen und historische Rechner |
| USB-Seriell | USB-Seriell-Adapter oder unterstützte serielle Geräteschnittstellen; keine beliebigen USB-Protokolle |
| Direktes TCP/IP (Raw Socket) | Terminalserver und serielle Netzwerkadapter |
| SSH | Authentifizierte, verschlüsselte Remote-Administration; Schlüssel, Hostverifikation und später Jump Hosts |
| Telnet | Historische Systeme in ausdrücklich freigegebenen, isolierten Netzen |
| Lokales PTY | UNIX-/Linux-Shells und lokale interaktive Programme |
| Windows ConPTY | Zukünftige native Windows-Unterstützung lokaler Shells |

Serielle Profile sollen Baudrate, Datenbits, Parität, Stopbits, Flusskontrolle, Break-Signale soweit unterstützt, Zeilenende-Konfiguration und explizites lokales Echo unterstützen. Geräte- und Adapterkompatibilität hängen von der jeweiligen Hardware ab; TTL-UART und RS-232 sind elektrisch nicht austauschbar.

Dasselbe Terminalprofil soll über alle jeweils geeigneten Transportwege nutzbar sein. Transportspezifische Protokollverhandlungen, etwa Telnet-IAC-Verarbeitung oder SSH-Kanäle, müssen von der Verarbeitung der Terminal-Steuersequenzen getrennt bleiben. Lokale PTYs sollen Größenänderungen, Prozesslebenszyklus und Terminal-Eingabemodi berücksichtigen. Verbindungsabbrüche und Fehler müssen sichtbar sein; erneute Verbindungen dürfen keine Befehle unbemerkt erneut ausführen.

## 5. Grafischer X11-Zugriff (spätere Version)

xterm-Kompatibilität und X11-Server-Unterstützung sind unterschiedliche Aufgaben. Ein Zeichenterminal benötigt keinen X-Server. Bei X11 sind die grafischen Anwendungen Clients; der X-Server für Anzeige und Eingabe läuft auf dem Arbeitsplatz des Anwenders oder ist von dort aus erreichbar.

Vorgesehen ist ein optionales grafisches Terminalsubsystem:

- SSH-X11-Forwarding über einen vorhandenen lokalen X-Server.
- Erkennung, Start und Überwachung geeigneter plattformspezifischer X-Server-Implementierungen.
- Separate grafische Arbeitsbereiche, einzelne Desktopfenster und grafische Vollbildsitzungen, soweit unterstützt.
- Explizite Autorisierung und Isolation zwischen unterschiedlichen Vertrauensbereichen.
- Kompatibilitätstests für historische X11-, Motif-, CDE- und DECwindows-Anwendungen, sofern geeignete Umgebungen verfügbar sind.
- Optionale persistente Remote-Sitzungen mit Xpra nach einer späteren Architektur- und Sicherheitsbewertung.

Bestehende Technologien wie X.Org, Xephyr, Xwayland, Cygwin/X, VcXsrv und XQuartz sind Evaluationskandidaten; sie sind noch nicht integriert oder als Abhängigkeiten festgelegt. Der X-Server soll als separat überwachter Prozess mit definiertem Lebenszyklus und definierter Sicherheitsgrenze laufen. Die vollständige Eigenentwicklung einer X11-Protokollimplementierung ist keine Anforderung. XDMCP wäre bei einer eventuellen Unterstützung auf freigegebene historische Netze zu beschränken. VNC und RDP sind mögliche zukünftige Erweiterungen, keine Zusagen für die anfängliche Roadmap.

## 5.1 IBM-Mainframe-Terminals (Kandidat für Version 3)

IBM-Mainframe-Terminals sind eine wertvolle spätere Erweiterung, aber nicht einfach ein weiteres VT-Profil. Der erste praktische V3-Kandidat ist die 3270-Familie über TN3270/TN3270E: blockorientierte Datensätze, ein abgebildeter Bildschirmpuffer, geschützte/ungeschützte Felder, Attention-Identifier-Tasten und EBCDIC-/Codepage-Konvertierung erfordern eine eigene SASD-Engine und einen eigenen Transportcodec. UTE darf Sitzungsverwaltung, Policy, Diagnose und die dünne Präsentationsgrenze gemeinsam nutzen, aber keine unpassende VT-Parsersemantik übernehmen.

„System/360-Terminal“ bleibt zunächst ein Forschungsoberbegriff statt einer vorschnellen Kompatibilitätszusage. Historisch passende Geräte wie IBM 1052-Konsole und IBM 2260-Anzeige benötigen eigene Quellenstudien und Profile. IBM 5250 ist technisch eigenständig und nicht automatisch enthalten. Version 3 beginnt mit Discovery-/ADR-Gate; derzeit gibt es weder Implementierung noch Kompatibilitätsversprechen.

## 6. Vorgeschlagene modulare Architektur

```text
Benutzeroberfläche / Arbeitsbereichsverwaltung
                 |
       Sitzungs- und Profilverwaltung
        /                         \
Zeichenbasiertes Terminal      Grafisches Subsystem (optional)
  Tastenzuordnung                X11-Forwarding
  Emulationsengine               X-Server-Lebenszyklus
  Bildschirmmodell / Renderer    Anzeige- / Fensterintegration
        |                         |
Transportabstraktion / Sitzungskanäle
  RS-232 | USB-Seriell | TCP | SSH | Telnet | lokales PTY
                 |
Plattformdienste / Konfiguration / Sicherheit / Diagnose
```

Die Darstellung ist konzeptionell. Nicht jeder Transport unterstützt grafischen Zugriff; X11-Forwarding nutzt geeignete Netzwerk- und Sitzungskanäle, keinen VT100-Zeichenstrom.

Architektonische Abgrenzungen:

- **Emulationsengine:** eingehende Bytes verarbeiten, Terminalzustand verwalten und Protokollantworten erzeugen, ohne Benutzeroberfläche oder Transport zu kennen.
- **Bildschirmmodell und Renderer:** Zeichenzellen, Attribute und Puffer von der visuellen Darstellung und Barrierefreiheit trennen.
- **Eingabeschicht:** Tastatur-, Maus- und Einfügeereignisse entsprechend dem aktiven Terminalmodus abbilden.
- **Transportadapter:** serielle Ein-/Ausgabe, Netzwerkverbindungen, Authentifizierung sowie lokale PTYs und Prozesse verwalten.
- **Sitzungsverwaltung:** Verbindungszustand, Konfiguration, Abbruch, Fehlermeldungen und sitzungsbezogene Isolation verwalten.
- **Grafisches Subsystem:** optionale X11-Komponenten getrennt von der Terminalkernfunktionalität verwalten.
- **Plattformabstraktion:** betriebssystemspezifische APIs kapseln, damit der portable Kern testbar bleibt.
- **Konfiguration und Diagnose:** versionierte Profilschemata, begrenzte Protokollierung, sichere Standardeinstellungen und hilfreiche Fehlermeldungen.

Library-first: SASD-eigener gemeinsamer Terminalkern und unabhängige DEC-VT-/xterm-Bibliotheken unter MIT; vorhandene Engines wie libvterm und Contour nur Referenz. Eine spätere IBM-Mainframe-Familie erhält eine eigene Blockterminal-Engine, statt in den VT-Bytestromparser gezwängt zu werden. Kohärente Transport-/Session-/Hilfsbibliotheken, später mögliche Ausgliederung. Präsentationshandler rufen ausschließlich Anwendungsmethoden auf; Fachlogik und Validierung ohne GUI testbar. Siehe [Architektur](docs/ARCHITECTURE.de.md).

## 7. SASD Screen Design Philosophy

Die Anwendung soll Komplexität beherrschbar machen, statt wichtige Funktionen zu entfernen.

- **Dashboard:** direkter Zugriff auf lokale Terminals, neue Verbindungen, Favoriten, zuletzt genutzte Verbindungen und aktive Sitzungen.
- **Standard- und Expertenansicht:** zunächst die häufig benötigten Einstellungen; erweiterte Protokollparameter durch schrittweises Einblenden und klar beschriftete aufklappbare Bereiche.
- **Kontextabhängige Konfiguration:** serielle Einstellungen nur für serielle Verbindungen, SSH-Authentifizierung für SSH und X11-Optionen nur, wenn relevant.
- **Flexible Arbeitsbereiche:** Registerkarten, geteilte Ansichten, abtrennbare Fenster, mehrere Monitore und optionale historische Vollbildterminals, schrittweise eingeführt.
- **Orientierung:** aussagekräftige Sitzungsnamen, Host- und Transportkennzeichnung, Verbindungs- und Verifikationszustände sowie Breadcrumbs, wo sinnvoll.
- **Barrierefreiheit:** Tastaturnavigation, skalierbare Schrift, gut lesbare Kontraste und Statusinformationen, die nicht ausschließlich Farben verwenden.
- **Sichere Interaktion:** explizite Wechsel zwischen Hosts, eindeutige Warnungen vor potenziell unbeabsichtigtem mehrzeiligem Einfügen und sichtbare Sitzungsfehler ohne unnötige Unterbrechungen.

Die Philosophie soll Architektur, UI-Komponenten, Usability-Tests und Abnahmekriterien prägen. Die bei der Implementierung gewonnenen Erfahrungen sollen in ihre Weiterentwicklung einfließen.

## 8. Sicherheit und SASD Negative Trust

Alle entfernten Eingaben, Terminal-Steuersequenzen, Verbindungsprofile und externen Komponenten sind als potenziell nicht vertrauenswürdig zu behandeln. Vertrauen sollte auf verifizierten Nachweisen beruhen, begrenzt und im Laufe der Zeit überprüfbar sein.

- SSH-Hostidentität verifizieren; geänderte oder unbekannte Hostschlüssel ausdrücklich behandeln. Keine unbemerkte Umgehung.
- Gepflegte SSH- und kryptografische Implementierungen einsetzen, statt eigene Kryptografie zu entwickeln.
- Keine impliziten Root-/Administratorrechte; eng begrenzte Betriebssystemberechtigungen für serielle Geräte verwenden.
- Direktes TCP, Telnet und andere unverschlüsselte Legacy-Transporte müssen explizit ausgewählt und klar gekennzeichnet werden; sie sind kein sicherer Ersatz für SSH.
- Zugangsdaten nach Möglichkeit in den Zugangsdaten-Speichern des Betriebssystems schützen; keine Passwörter, privaten Schlüssel oder Authentifizierungsantworten in Profilen oder Diagnoseausgaben ablegen.
- Länge von Escape-Sequenzen, Parserpuffer, Scrollback, Sitzungsspeicher und Ressourcen externer Prozesse begrenzen; feindselige und fehlerhafte Eingaben testen.
- Zugriff auf die Zwischenablage (einschließlich OSC 52), dateibezogene Aktionen, Fensteränderungen und andere sensible Terminalerweiterungen durch Richtlinien kontrollieren; unsichere Vorgänge standardmäßig verweigern.
- X11-Forwarding standardmäßig deaktivieren, pro Sitzung aktivieren, SSH-Transport und authentifizierten lokalen Displayzugriff bevorzugen. Keine automatischen weitreichenden Zugriffsfreigaben oder exponierten X11-Listener.
- Vertrauenswürdiges X11-Forwarding erfordert eine ausdrückliche Risikoakzeptanz. Separate X-Server-Instanzen und Betriebssystem-Sandboxing für unterschiedliche Vertrauensbereiche evaluieren; eine separate Instanz allein ist keine vollständige Sicherheitsgrenze.
- Sitzungsprotokollierung muss optional, transparent und geschützt erfolgen; sensible Diagnosedaten unkenntlich machen und eine automatische Aufzeichnung von Zugangsdaten vermeiden.
- Keine unbemerkte Befehlsausführung, unbeaufsichtigte Remediation oder erneute Befehlsausführung im Hintergrund. Absicht des Anwenders und Sitzungskontext bleiben maßgeblich.
- Abhängigkeitsaktualisierungen, Schwachstellen und Lizenzpflichten verfolgen; Grenzen der Sicherheitszusagen dokumentieren.

## 9. Plattformen und vorgeschlagene Technologie

| Bereich | Erster Vorschlag |
| --- | --- |
| Primäre Entwicklungsplattform | Linux; zunächst Debian, anschließend Validierung auf Ubuntu und Rocky Linux |
| Weiteres Linux-Ziel | ARM64/Raspberry Pi, abhängig von Paketierungs- und Hardwaretests |
| Spätere Plattformen | Windows und macOS über Plattformadapter |
| Kernsprache | C++20 |
| Desktop-Framework | SASD UI Toolkit als bevorzugter Erstkandidat, vorbehaltlich Release-/Reifenachweis, Plattform-, Sicherheits-, Paketierungs- und Headless-Grenzen; Qt 6 bleibt Ausnahme-/Fallbackkandidat |
| Build-System | CMake |
| Serielle Kommunikation | Eigener Adapter über native OS-APIs; Qt Serial Port keine Freigabe |
| Terminalengine | SASD-Eigenbibliotheken: gemeinsamer Kern, VT, xterm |
| SSH-Remote-Zugriff | Eigener Prozessadapter für freigegebene gepflegte System-SSH-Fähigkeit; keine eigene Kryptografie |
| Lokale Terminals | POSIX PTY; später Windows ConPTY |
| Testinfrastruktur | CTest und geeignetes C++-Testframework; vttest und Protokolltestdaten |

Eigenentwicklung und dünne Präsentation sind Auftraggebervorgaben. Vom OS-Hersteller oder der Distribution gepflegte Pakete dürfen vorgeschlagen werden, doch Verfügbarkeit ist keine Freigabe: konkrete Version, Lizenz, Sicherheitspflege, transitive Abhängigkeiten sowie Offline-/Installationsverhalten durchlaufen weiterhin das Gate. Freigegebene Systempakete werden Vendoring oder versteckten Downloads vorgezogen. Keine Fremdkomponente ohne dokumentierte Freigabe, siehe [Abhängigkeitsevaluation](docs/DEPENDENCY-EVALUATION.de.md).

## 10. Entwicklungsroadmap

| Meilenstein | Angestrebtes Ergebnis |
| --- | --- |
| 0.1 | Architektur, Anforderungen, Headless-Build, Terminalkern und Memory-Transport-Prototyp |
| 0.2 | Serieller Transport, Gerätekonfiguration und Loopback-Tests |
| 0.3 | VT100-Profil und dokumentierte Kompatibilitätstests |
| 0.4 | Lokales Linux-PTY und interaktive Shell-Integration |
| 0.5 | Direktes TCP und explizit aktiviertes Telnet |
| 0.6 | SSH-Transport mit verifizierter Hostidentität |
| 0.7 | Praxistaugliche xterm-Emulation und Tests moderner Anwendungen |
| 0.8 | Erweiterte Farben, Unicode, Tastatur-/Mausverarbeitung und alternativer Bildschirmpuffer |
| 0.9 | Verbindungsprofile, Arbeitsbereiche, sichere Protokollierung sowie Sicherheits- und Stabilitätsprüfung |
| 1.0 | Dokumentierte, paketierte und getestete Linux-Version des Zeichenterminals |
| 1.x | Weitere Profile, Plattformarbeit und grundlegendes X11-Forwarding |
| 2.0 | Optionale verwaltete X-Server-Integration und grafische Sitzungen |
| 2.x / später | Breitere Plattformunterstützung und Evaluation persistenter grafischer Sitzungen |
| 3.0 | Separat gegatete IBM-Mainframe-Terminalfamilie: 3270/TN3270E als erster Kandidat; historische System/360-Konsolen-/Displaystudie |
| 3.x / später | Weitere Mainframe-Profile wie 1052/2260 erst nach Recherche; 5250 bleibt eigene Entscheidung |

Meilensteine sind Planungsziele, keine Veröffentlichungstermine oder Garantien. Jede Iteration soll getestete Funktionen liefern; Fortschritt wird anhand unterstützter Anwendungsfälle und verifizierten Verhaltens gemessen, nicht am Codeumfang.

## 11. Verifikation und Qualitätskriterien

- Unit-Tests für Byte-Stream-Parser, Bildschirmzustand, Eingabezuordnung, Unicode, Konfiguration und Verbindungszustand.
- Regressionstests für über beliebige Lesegrenzen verteilte Escape-Sequenzen, ungültige Eingaben und Ressourcengrenzen.
- [vttest](https://invisible-island.net/vttest/vttest.html) für jeweils relevantes DEC- und xterm-Verhalten; eine dokumentierte Kompatibilitätsmatrix mit exakten Testergebnissen und nicht unterstützten Funktionen.
- Integrationstests für serielle Loopbacks/Pseudoterminals, lokale Shells, kontrollierte Netzwerkendpunkte, SSH-Hostverifikation und Verbindungsabbrüche.
- Praktische Anwendungstests mit vim, htop, tmux, GNU Screen, Midnight Commander, ncurses und Turbo Vision, soweit verfügbar.
- Hardwaretests mit realen seriellen Adaptern und Geräten einschließlich Flusskontrolle und Baudratenkombinationen.
- Sicherheitstests für bösartige Terminalsequenzen, Zwischenablagebeschränkungen, Unkenntlichmachung von Geheimnissen, Vertrauensänderungen und Isolation zwischen Sitzungen.
- Spätere X11-Tests für Forwarding, Autorisierung, Serverlebenszyklus, Darstellung, Tastatur-/Mausfokus und Trennung der Vertrauensbereiche.
- Usability- und Barrierefreiheitstests für Standard- und Expertenansicht, Tastaturbedienung und Erkennbarkeit von Hosts und Sitzungen.

Das [DEC-VT100-Benutzerhandbuch](https://bitsavers.org/pdf/dec/terminal/vt100/) und die [xterm-Steuersequenzen](https://invisible-island.net/xterm/ctlseqs/ctlseqs.html) sind Referenzmaterial für Spezifikationen und Tests, kein Nachweis bereits vorhandener Projektunterstützung.

## 12. Entwicklungsgrundsätze und Dokumentation

Das Projekt soll dem SASD Development Standard folgen: klare Modulverantwortlichkeiten, verständlicher Quellcode, aussagekräftige Kommentare zu nicht offensichtlichen Entscheidungen, nachvollziehbare Änderungen und reproduzierbare Tests. Wartbarkeit und Korrektheit stehen vor vorschneller Optimierung. Sicherheits- und Usability-Anforderungen sind während der gesamten Entwicklung zu berücksichtigen, nicht erst als abschließende Feinarbeit.

Englisch ist die primäre Sprache für Quellcode und technische Dokumentation. Deutsche Begleitdokumente tragen die Endung `.de.md` und sollen inhaltlich gleichwertige Aussagen, Einschränkungen und Statusinformationen enthalten. Dokumentationslinks und beide Sprachversionen sollen gemeinsam aktualisiert werden. Architekturentscheidungen, Kompatibilitätsnachweise und bekannte Einschränkungen sollen mit zunehmender Projektgröße in separate Dokumente ausgelagert werden.

## 13. Einstieg und Mitwirkung

Noch keine installierbare Version. Die [Headless-Build- und Nachweisanleitung](docs/PHASE-0.1.de.md) enthält Toolchain, API, Tests, den aktuellen CMake-/CTest-Blocker und Grenzen. Der [Anwendungsdienst](app/application/README.de.md) enthält das erste durchgängige Headless-Beispiel mit Memory-Transport.

Vorschläge, reproduzierbare Fehlerberichte, Terminalspezifikationen, Kompatibilitätsnachweise und klar abgegrenzte Beiträge sind willkommen. GitHub Issues dienen für Funktionsvorschläge und Fehlermeldungen. Soweit relevant, bitte Betriebssystem, Terminalprofil, Verbindungstyp, erwartetes Verhalten, beobachtetes Verhalten und bereinigte Reproduktionsschritte angeben. Keine Passwörter, privaten Schlüssel oder vertraulichen Sitzungsprotokolle veröffentlichen.

## 14. Lizenz

Der projekteigene Quellcode und die Dokumentation stehen gemäß Repository unter der [MIT-Lizenz](LICENSE). Komponenten Dritter unterliegen weiterhin ihren jeweiligen Lizenzen; Weitergabe- und Namensnennungspflichten müssen vor der Integration geprüft werden.

---

**SASD Universal Terminal Emulator — verbindet historische Terminals, moderne Systeme und grafischen Fernzugriff durch eine klare, modulare und sichere Architektur.**
