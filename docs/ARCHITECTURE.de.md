# SASD UTE – Softwarearchitektur

[English](ARCHITECTURE.md) | Deutsch

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: Planungsentwurf zur Freigabe**

> **Implementierungsstand 18.12.2026:** [Phase 0.1 – Build, Kern-API und Teilnachweis](PHASE-0.1.de.md). P02/P03/einfacher P04 sind begonnen und lokal getestet; die vollständigen Gates bleiben offen. Die nachfolgenden Planungsangaben sind keine vollständige Funktionsabnahme.


## 1. Architekturziele

UTE ist eine native Administrationsarbeitsumgebung aus unabhängig entwickelten SASD-Bibliotheken unter MIT. Dies ersetzt die frühere Präferenz zur Integration von libvterm oder Contour. Vorhandene Programme sind Referenzen, keine Quellcodelieferanten. Eine schlanke Anwendung setzt Bibliotheken zusammen; Plattform und Oberfläche bleiben austauschbar. Historische und moderne Emulation teilen Infrastruktur, aber keine unverifizierte Semantik. Siehe [Lastenheft](REQUIREMENTS.de.md), [Pflichtenheft](FUNCTIONAL-SPECIFICATION.de.md), [Sicherheit](SECURITY.de.md), [Teststrategie](TESTING.de.md), [Roadmap](ROADMAP.de.md) und [Abhängigkeitspolitik](DEPENDENCY-EVALUATION.de.md). Architektur ist Vorschlag außer den Auftraggebervorgaben Eigencode, Library-first und dünne Präsentation.

## 2. Schichten und Abhängigkeitsregeln

```text
                      UTE Composition Root
                              |
                   Präsentation / GUI-Bindung
                              | Befehle, lesender View-Zustand
                    Anwendung / Anwendungsfälle
                              | Domänenkontrakte
            +-----------------+-----------------+
            |                 |                 |
         Session          Profil/Trust       Diagnose
         Controller          Dienste           Dienste
            |
     Emulationsinterface -- Eingabe-/Nebenwirkungspolicy
            |
  SASD terminal-core + VT-/XTerm-Profilbibliotheken
            |
  (kein OS/I/O im Parser)   Sitzung -> Transportkontrakt
                                       Serial / PTY / TCP /
                                       Telnet / freigegebenes SSH
                                              |
                                      OS-Plattformadapter

  Optionale grafische Sitzung -> X11-Provider (eigener Kanal)
```

Abhängigkeitsrichtung durch öffentliche Kontrakte bestimmt, nicht durch physische Aufrufe. Composition Root erzeugt Adapter und injiziert Abhängigkeiten. Anwendung/Domäne hängen nie von Widget- oder Displayserver-APIs ab; Infrastruktur implementiert nach innen gerichtete Kontrakte. Parser erhält nur Bytes und liefert Zustand, Antworten und typisierte Anfragen, keine Socket-, Datei-, Prozess- oder Clipboard-Aufrufe. X11 ist nicht xterm; grafische Sitzungen laufen nie durch die Zeichenengine. Kein dynamisches Plugin-ABI in 1.0; typisierte Fabriken und expliziter Besitz.

### 2.1 Dünne Präsentation: Bindung statt Fachlogik

Jeder Button, Menüpunkt, Shortcut und Kontextaktion ruft eine benannte Anwendungsmethode auf. Widgets erfassen Eingaben, binden zurückgegebenen Zustand, zeigen Fehler, zeichnen Terminalzellen, verwalten visuellen Fokus und Layout. Sie entscheiden keine Autorisierung, validieren keine Fachregeln, erzeugen keine Protokollbytes, führen weder Transport noch Persistenz aus, ändern keinen Sitzungszustand direkt und verwalten keine Credentials. Kosmetische Formatierung erlaubt; Sicherheits-/Validierungsprüfungen stets unterhalb der GUI wiederholen. Deaktivierter Button ist keine Sicherheitskontrolle. Anwendungsaktion direkt durch Headless-Test, spätere CLI oder alternative UI aufrufbar.

Konzeptionelles C++-Beispiel (Illustration, kein baubarer Code):
```cpp
void MainWindow::onConnectClicked() {
    application_.connect(view_.selectedProfileId());
}

ConnectResult SessionApplication::connect(ProfileId id) {
    auto profile = profiles_.load(id);
    return sessions_.requestConnect(profile);
}
```
Zweite Methode besitzt Validierung, Policy und tatsächlichen Lebenszyklus über Dienste; typisierten Erfolg, Fehler oder ausstehende Autorisierung liefern. Asynchrone Bestätigung mit Request-ID, Sitzungs-ID, Generation, Ziel und Ablauf; bei Nutzung prüfen, Eingabe erst in Connected. Präsentationslokalen visuellen Zustand von maßgeblichem Sitzungs-Eingaberouting trennen. SaveProfile, OpenSession, DisconnectSession, ResizeSession, SendInput, RequestPaste, ConfirmPaste, RevokeTrust, ChangeTheme, SearchHistory und StopRecording Beispiele, keine fixierten Methodennamen. Gleiche semantische Aktion per direktem Aufruf und GUI-Dispatch testen. Keine doppelten Button-/Menüimplementierungen.

## 3. Library-first-Modularisierung

Arbeitstitel libSASDTerminalCore, libSASDVT und libSASDXTerm vermeiden suggerierte Zugehörigkeit zu libvterm oder xterm. Namen mit Auftraggeber prüfen. Zunächst Monorepo; unabhängige CMake-Targets mit öffentlichen Headern, expliziten Abhängigkeiten, MIT-Hinweisen, Testtarget, Beispielnutzer und API-Doku. Erst separate Repositories veröffentlichen, wenn Schnittstelle, Versionierung, Build und Abhängigkeitsgrenzen belegbar sind. Kohärente Module statt Bibliothek pro Klasse. Zunächst statisch vorgeschlagen; stabiles externes ABI/dynamische Pakete später per ADR.

| Logisches Target | Verantwortung | Abhängigkeiten |
|---|---|---|
| sasd-terminal-core | inkrementeller Tokenizer/gemeinsame Steueroperationen, begrenztes Zellmodell, Attribute, gemeinsame Codierung/Fähigkeitskontrakte | C++-Standardeinrichtungen |
| sasd-terminal-vt | VT100 zuerst; DEC-Profile, Zeichensätze, Modus-/Tasten-/Antwortregeln | terminal-core |
| sasd-terminal-xterm | praxistaugliches ANSI/ECMA-48 und verifizierte xterm-Funktionen, moderne Profilsemantik, kein X-Server | terminal-core |
| sasd-transport-core | Bytequeues, Transportkontrakt, Speicher-Testtransport, Abbruch/Fehler | Standardeinrichtungen |
| sasd-transport-serial | validierte Serial-Parameter und Geräte-I/O | transport-core, Plattform |
| sasd-transport-network | TCP-Client, unabhängig testbarer Telnet-Codec | transport-core, Plattform |
| sasd-transport-pty | lokaler interaktiver Kindprozess-/PTY-Lebenszyklus | transport-core, Plattform |
| sasd-transport-ssh | SASD-eigene Orchestrierung genehmigter gepflegter OS-SSH-Fähigkeit | transport-core, Plattform, freigegebene externe Fähigkeit; keine Kryptografie |
| sasd-session | Besitz von Engine+Transport je Sitzung, Lebenszyklus, Generation und Policy | Terminal-/Transport-/Sicherheitskontrakte |
| sasd-profile | versionierte Einstellungen, Import/Export, Validierung, Migration | Speicherkontrakt |
| sasd-security | Vertrauens-/Nebenwirkungsentscheidungen und begrenzte Freigaben | OS-Credential-Kontrakt; kein Cipher |
| sasd-diagnostics | bereinigte Ereignisse und begrenzter optionaler Mitschnitt | Speicherkontrakt |
| sasd-platform-* | POSIX, später OS-Adapter | OS-APIs und Standardeinrichtungen |
| sasd-ute-application | Anwendungsfalldienste, Befehle/Ergebnisse und View-Zustand | öffentliche Bibliothekskontrakte |
| sasd-ute-presentation | Widgets, Bindung, zugänglicher Viewport, CRT-Style | Anwendungskontrakt und freigegebenes Toolkit |
| sasd-graphics-x11 (später) | separater Displayprovider-Lebenszyklus und Isolation | Plattform und Grafikpolicy |

Gemeinsame Parsergrundlagen kein Fork von Fremdcode. Eigene kleine Zustandsmaschine aus Standards und dokumentiertem Verhalten entwickeln, Gemeinsamkeiten erst nach Tests extrahieren. C++20 bleibt Kandidat, CMake/CTest Build-/Testrichtung; kein GUI-Framework (einschließlich Qt) wird hier freigegeben. Native OS-APIs für Serial/PTY/Sockets und genehmigte Grundlagen einsetzen. Keine eigene Kryptografie, Compiler oder OS zur Vermeidung fremder Abhängigkeiten schreiben. Siehe Abhängigkeitsevaluation.

### 3.1 Vorgeschlagene Quellstruktur

```text
CMakeLists.txt
cmake/
libs/
  terminal-core/{include/sasd/terminal,src,tests}
  terminal-vt/{include/sasd/vt,src,tests}
  terminal-xterm/{include/sasd/xterm,src,tests}
  transport-{core,serial,network,pty,ssh}/
  session/ profile/ security/ diagnostics/ platform/
app/
  application/{include,src,tests}
  presentation/{src,resources,tests}
  main/
tests/{fixtures,integration,conformance,fuzz,hardware,evidence}
docs/{adr,compatibility}
```
Plan, nicht bereits existierende Ordner. Headless-Build und Abhängigkeitsrichtung durch CMake und Architekturtests erzwingen. Private Parserstrukturen, OS-Handles, Widgets aus portablen öffentlichen Headern fernhalten. RAII, expliziter Besitz, typisierte Fehler, sinnvolle englische Kommentare zu Invarianten und kleine testbare Einheiten.

## 4. Datenfluss und Kontrakte

1. Transport liefert Bytes ohne Terminalinterpretation; Telnet-IAC-Verarbeitung separat, Serial-Zeilenendeänderungen explizit.
2. Emulationsprofil/Fähigkeiten unabhängig von Transport und CRT-Stil wählen. Parser konsumiert beliebig fragmentierte Eingabe mit begrenztem Zustand; Modi/Charset je Sitzung.
3. Bildschirmmodell repräsentiert Zellen, Cursor, Scrollränder, Attribute, Modussnapshot, Primär-/Alternativpuffer und begrenzte Historie. Renderer konsumiert unveränderliche Snapshots/Dirty Regions; verändert Parser nie; historische Geometrie und moderne dynamische Größe trennen.
4. Engine liefert begrenzte Antworten und typisierte Nebenwirkungsanfragen. Controller sendet Antworten ausschließlich an Ursprung, prüft Policy für OS-Effekte. Tasten-/Paste-/Mausencoder durch aktive Modi gesteuert; Paste-Einwilligung vor Codierung/Schreiben.
5. Profilmanifest enthält verifizierte Sequenzen, Geometrie, Encoding, Tastenmodi und TERM/terminfo. Keine deklarierte Fähigkeit ohne Nachweis.

| Kontrakt | Konzeptionelle Operationen und Invarianten |
|---|---|
| ITerminalEngine | feed(bytes), reset, resize, snapshot, encodeInput; kein I/O |
| ITransport | open(endpoint,cancel), enqueue, resize, breakSignal, close; generationmarkierte Ereignisse |
| IApplication | typisierte Befehle und Ergebnisse/View-State-Abos, keine Widgettypen |
| ISessionService | create/start/approve/cancel/disconnect/query; kein Replay |
| IProfileRepository | load/save/import/export validiertes Schema; atomare Writes |
| ITrustService | Nachweise bewerten, Entscheidung anfragen, widerrufen, ablaufen; Default verweigern |
| IGraphicsProvider | discover, authorize, start, stop eigener Displayressourcen |

### 4.1 Entscheidung über die Präsentationsgrundlage

Die stabile Grenze ist der Vertrag aus Anwendungsbefehlen und View-State, nicht ein GUI-Framework. SASD UI Toolkit wird zuerst evaluiert und ist bevorzugter Adapter, weil es SASD-eigen und bereits auf backendneutrale, headless-testbare Präsentation ausgerichtet ist. Präferenz ist keine Freigabe: exakten Commit/Release fixieren und benötigte Controls, Rendering, Eingabe, Barrierefreiheit, unterstützte Backends/Plattformen, Paketierung, Sicherheitspflege und Lizenz/Herkunft belegen. Unveröffentlichte oder unvollständige Plattformarbeit offen erfassen. Fehlt eine Pflichtfähigkeit, Headless-Anwendung erhalten und Qt-/nativen Fallback per ADR entscheiden, statt Frameworktypen oder Fachlogik nach innen dringen zu lassen.

Ein Paket des OS-Herstellers/der Distribution ist ein Bezugsweg, keine Architekturentscheidung. Freigegebene Pakete werden Vendoring/automatischen Downloads vorgezogen; genaue Paketversion, Supportdauer, transitive/Laufzeitabhängigkeiten, Updateverantwortung, Offline-Build und Weitergabe kommen dennoch ins Abhängigkeitsregister. SSH ist eine besondere Grenze: UTE besitzt Prozessüberwachung und typisierte Trust-/Auth-Ergebnisse, eine freigegebene gepflegte System-SSH-Implementierung besitzt Protokoll/Kryptografie.

### 4.2 IBM-Mainframe-Familie in Version 3

Die vorgeschlagene 3270-Familie ist blockorientiert und erhält eine Schwester-Engine statt eines weiteren VT-Profils in `ITerminalEngine`. Ein Vertrag nach Art `IBlockTerminalSession` liefert unveränderliche Snapshots des abgebildeten Puffers, Felder, Cursor, Status und typisierte AID-Eingabe. Ein SASD-eigenes 3270-Paket parst Befehle/Orders/Adressen und konvertiert explizite EBCDIC-Codepages. Ein TN3270/TN3270E-Transportcodec übernimmt Telnet-Verhandlung, EOR-Record-Framing, Terminal-/Geräte-/LU-/Funktionsverhandlung und TN3270E-Header-/Statusbehandlung. Grenzen, Generationsmarker und Wirkungsvermittlung bleiben gemeinsame Architekturregeln.

Gemeinsam sein dürfen Anwendungsfälle, Profilspeicher, Sitzungsidentität/-lebenszyklus, Diagnose, Policy und Präsentations-View-Models. VT/xterm-Tokenizer, Stromrastersemantik und TERM-/terminfo-Deklaration werden nicht automatisch geteilt. IBM-1052-/2260-Recherche ist von 3270 getrennt; 5250 braucht einen eigenen späteren ADR. Version 3 beginnt erst nach freigegebenem Discovery-ADR und autorisierter Referenzumgebung.

## 5. Nebenläufigkeit, Lebenszyklus und Speicherung

Logische Sitzungs-ID plus Generation identifizieren jedes Ereignis/jede Freigabe. Disconnected → Opening → Verifying/Authenticating (falls relevant) → Connected → Closing/Disconnected; Störungen führen zu Failed mit Aufräumen. Engine-Updates pro Sitzung serialisieren; asynchrone I/O, unveränderliche View-Updates im GUI-Thread, Paints statt Bytes bündeln. Alte Callbacks ignorieren. Schließen leert Sendewarteschlange/Freigaben; eigene Kindprozesse aufräumen, kein automatisches Wiederholen entfernter Befehle. Kann begrenzte Queue Integrität nicht wahren, sichtbar trennen statt still Bytes verlieren.

XDG-Nutzerpfade für Profile/Zustand/Cache, versioniertes Schema und atomarer Ersatz mit vorheriger gültiger Sicherung. Importvorschau und Validierung; keine Ausführung, keine importierten Trust-Freigaben, Workspace getrennt wiederherstellen. Secrets über genehmigte OS-Credential-Fähigkeit, sonst nur transient. Trust-Store separat maßgeblich; Diagnose und optionale Mitschnitte getrennt. Siehe Pflichtenheft und Sicherheitsarchitektur.

## 6. Entscheidungen und Reviewgates

| ADR | Status / nächster Nachweis |
|---|---|
| A01 | Auftraggebervorgabe: originale SASD-Funktionsbibliotheken, Fremdengines nur Referenz |
| A02 | Auftraggebervorgabe: dünne Präsentation, GUI-freie Anwendungstests |
| A03 | gemeinsamer Kern + separate VT-/XTerm-Profile vorgeschlagen; Kontrakte beweisen |
| A04 | GUI-Grundlage und native Plattformadapter offen; Abhängigkeitsgate |
| A05 | gepflegte System-SSH-Integration offen; Vertrauen und Prozesssicherheit prüfen |
| A06 | später X11-Provider/Isolation; gesonderter Sicherheitsnachweis |
| A07 | später separates Repository/Paket bei stabilen Bibliotheksgrenzen |

ADR enthält Kontext, Optionen, Entscheidung, Verantwortlichen, Folgen, Anforderungs-IDs, Nachweise und Revisionsplan. Architekturreview prüft keine Fremdengineaufnahme, keine Fachlogik in Widgets, keine Abhängigkeitszyklen, echte Headless-Builds, unabhängige Enginefixtures, Sitzungsisolation und optionale Grafik. Eigenbibliotheken kosten anfänglich mehr Entwicklungszeit, erhöhen Kontrolle und Wiederverwendung. Erste Implementierung eng und korrekt halten; keine vollständige VT100- oder xterm-Zusage.
