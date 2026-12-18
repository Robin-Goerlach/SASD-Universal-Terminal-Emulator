# SASD UTE – Entwicklungsroadmap

[English](ROADMAP.md) | Deutsch

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: Planungsentwurf zur Freigabe**

> **Implementierungsstand:** [Phase 0.1 – Prototyp und Gate-Teilnachweis](PHASE-0.1.de.md). P02/P03/einfacher P04/P06/P07 sind implementiert und direkt getestet; P09-Prüfung begonnen, CMake-/CTest-Wiederholungsprüfung weiterhin blockiert. P01/P05/P08 und vollständige Gate-Abnahme bleiben offen. Die nachfolgenden Planungsangaben sind keine vollständige Funktionsabnahme.


## 1. Planung und Freigabe

Gate-basierter Plan, keine Kalenderzusage und keine Implementierungsfreigabe. Eigene Bibliotheken und dünne Präsentation ersetzen Fremdengine-Integration; höherer Anfangsaufwand ausdrücklich berücksichtigt. Früh kleine überprüfbare Funktion statt vollständiger Emulator. Meilensteinzählung beibehalten, 0.1 Headless-first. Siehe [Lastenheft](REQUIREMENTS.de.md), [Architektur](ARCHITECTURE.de.md), [Sicherheit](SECURITY.de.md), [Teststrategie](TESTING.de.md), [Abhängigkeiten](DEPENDENCY-EVALUATION.de.md).

## 2. Meilensteine

| Version | Arbeitspakete | Abschlussgate |
|---|---|---|
| 0.1 | Planung, Eigenkern, Speichertransport und App-Skeleton; Standards/Toolchain/Herkunft freigeben | Sauberer Headless-Build, Limits/Fragmentierung, direkte Anwendungstests, keine Fremdengine |
| 0.2 | Nativer Serialadapter, Parameter, Erkennung, Fehler/Hotplug und realer Hardware-Loopback | Exakte Bytes am realen Adapter; verweigert/belegt/abgezogen, kein Replay |
| 0.3 | Eigene VT-Bibliothek: Profilmanifest, Cursor/Scroll/Löschen/Reset, Charset/Keypad/DA/DSR; Geometrie verifiziert | Freigegebene VT100-Teilmenge, vttest/eigene Fixtures; TERM und Lücken dokumentiert |
| 0.4 | Lokales POSIX-PTY: Spawn, Resize, Signal, Exit und Anwendungsaktion | Interaktive Shell, Resize, Ctrl-C und Reaping |
| 0.5 | Nativer TCP-Adapter, eigener Telnet-Codec, explizite Legacywarnung, Verhandlung, isolierte Tests | Exakte Bytes, IAC-Fragmentierung/Erschöpfung, Timeout/Abbruch |
| 0.6 | Nachweis freigegebener gepflegter System-SSH-Fähigkeit; Trust, Auth, PTY und Credentialreview | Konflikt blockiert, kein Downgrade/Leck; zurückstellen falls sicherer freigegebener Weg fehlt |
| 0.7 | Eigene xterm-Bibliothek, gemeinsame ECMA-48-Operationen, Anwendungen und terminfo-Manifest | Unabhängige VT-/xterm-Tests, keine Duplikation, verifizierte Praxiskompatibilität |
| 0.8 | UTF-8/Breit-/Kombinationszellen, Farben/Alternativscreen, Modi, Tasten/Maus/Resize und geschütztes Paste | Korrekte Zustände/Antworten und Sicherheit/Regressionen |
| 0.9 | Profile/Recovery, Dashboard/Tabs, optional CRT, Workspace/Barrierefreiheit, Diagnose/Härtung | UC-01–07 durchgängig, Headless-Regeln, Rechte und Isolation |
| 1.0 | Installierbares unterstütztes Debian-Release, frisches System, Benchmark, Fuzz/Sicherheit, Doku/SBOM | Alle Pflichtnachweise PASS, Freigabe, kein Blocker |
| 1.x | Weitere DEC-Profile, Ubuntu/Rocky/ARM64, Jump-Hosts und optional vorhandenes X-Display | Feature-ADR, native Nachweise, X11 Opt-in und geprüfte Identität |
| 2.0 | Separates Managed-X11-Providerpaket, grafische Arbeitsbereiche/Vertrauensdomänen | Kern ohne Grafik nutzbar; unabhängiger Isolationsnachweis |
| 2.x+ | Windows-/macOS-Adapter und persistente Sitzungen nur separat freigegeben | Verifizierte Plattform-/Featurematrix und Auftraggeberumfang |
| 3.0 | IBM-Mainframe-Discovery, genehmigter 3270/TN3270E-ADR und separat paketierter Blockterminalprototyp | Autorisierte Referenzumgebung; Record-/Feld-/AID-/Codepagetests; keine VT-Parserkopplung; Sicherheitsgate |
| 3.x+ | Evidenzgeleiteter 3270-Ausbau und separate 1052-/2260-Recherche; 5250 nur nach neuer Entscheidung | Gerätespezifische Kompatibilitätsmatrix und Auftraggeberabnahme |

Gates kumulativ, frühere Regressionen müssen grün bleiben. S-Anforderungen nur begründet mit Freigabe zurückstellen; M2 bei grafischem Managed-Release. Separate Bibliotheksrepositories erst nach Standalone-Build, dokumentierter API, Beispielnutzer, Lizenz- und Releasefreigabe. Keine spekulative gleichzeitige Umsetzung.

## 3. Erste Arbeitspakete 0.1

- **P01:** Anforderungen 0.3, ADR A01/A02, Standards/Ausnahmen bestätigen; Umfang freigeben.
- **P02:** Compiler-/CMake-/CTest-Versionen festlegen; Headless-Skeleton und tatsächliche Build-/Testanleitung.
- **P03:** Eigenes terminal-core Raster/Cursor/Modi, Größen-/Überlauffixtures und separates Target.
- **P04:** Inkrementelle einfache Druck-/Steuerbytes, Split/Reset/Fehlfälle und typisierte Wirkungen.
- **P05:** Eigenes VT-Profil/Bibliothek mit unabhängigem Beispiel; keine vollständige VT100-Zusage.
- **P06:** Speichertransport, Sitzungs-ID/Generation/Abbruch; parallele Sitzungen und kein Replay.
- **P07:** Anwendungs-Connect/-Disconnect und Ergebnisse mit Testdoubles; ohne GUI testen.
- **P08:** Fixiertes SASD UI Toolkit zuerst als bevorzugte E-07-UI-Grundlage evaluieren; Mini-View delegiert an gleiche Methoden. Bei Reife-/Fähigkeitsblocker Headless erhalten und jeden Fallback-ADR dokumentieren.
- **P09:** Build, Tests, Herkunft, Ressourcen/Sicherheit, zweisprachige Doku und Gatebericht prüfen.

## 4. Querschnitt und Risiken

- Herkunft/Abhängigkeiten vor erstem Code und fortlaufend; jede Änderung versionsgenau bewerten.
- Security und Limits ab Parser-/Session-Skeleton; Headless-Tests ab erstem Target; Kompatibilitätsmanifest ab erster VT-Funktion.
- Barrierefreiheit vor GUI-Auswahl und je View; zweisprachige Doku bei jedem Commit; Paketierung und reale Serial-Hardware früh planen.
- Unbekannt: Hardware, unterstützte Debian-Versionen, genauer VT100-Umfang, Reife/Fallback des SASD UI Toolkits, System-SSH-Fähigkeit, Performance. Eigener Parser vergrößert Aufwand; Scope eng, nach Evidenz erweitern. X11 kann an Isolation scheitern, ohne Zeichenkern zu blockieren.
- Keine Kalenderabschätzung bis erste Messungen. Status Planned/Approved/In progress/Blocked/Verified/Accepted je Paket; IDs, Commit, Nachweis und Fehler verknüpfen. Kein Prozentfortschritt anhand Codezeilen.

## 5. Freigabeverfahren

Ein Paket pro überprüfbarem Schritt. Erwartetes Verhalten, tatsächliche Befehle/Ergebnisse, Scope, Einschränkungen, Risiko und nächste Empfehlung melden. Fehlgeschlagenes Gate beheben oder Entscheidung einholen, nicht heimlich Anforderungen ändern. Tag/Release erst nach sauberem Build, Pflichtnachweisen, Lizenzprüfung, Release Notes und Freigabe. Nächster Schritt: Auftraggeberreview Planungsbasis, dann Freigabe P01/P02.
