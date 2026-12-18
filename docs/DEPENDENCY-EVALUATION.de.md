# SASD UTE – Systematische Abhängigkeitsevaluation und Quellherkunft

[English](DEPENDENCY-EVALUATION.md) | Deutsch

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: Evaluationsplan, keine Abhängigkeitsfreigabe**

> **Implementierungsstand 18.12.2026:** [Phase 0.1 – Build, Kern-API und Teilnachweis](PHASE-0.1.de.md). P02/P03/einfacher P04 sind begonnen und lokal getestet; die vollständigen Gates bleiben offen. Die nachfolgenden Planungsangaben sind keine vollständige Funktionsabnahme.


## 1. Auftraggeberentscheidung

Die Forschungspräferenz libvterm/Contour ist ersetzt: SASD-Funktionscode wird unabhängig unter MIT entwickelt. Fremde Engines sind auch bei permissiver Lizenz keine Integrationsoption. Nicht kopieren, forken, umbenennen, übersetzen, mit KI paraphrasieren oder strukturell nachbauen. Eigene Bibliotheken und native OS-/Standardsprachfunktionen bevorzugen. Eigenentwicklung reduziert Herkunftsrisiken, garantiert keine Rechtssicherheit. Keine eigene Kryptografie, eigener Compiler oder eigenes OS; sichere gepflegte Grundlage separat freigeben, sonst Funktion zurückstellen. SASD UI Toolkit ist bevorzugter GUI-Kandidat, aber nicht implizit freigegeben; Qt bleibt Fallback/Referenz. SSH, X11 und Testtools keine implizite Freigabe. OS-Hersteller-/Distributionspaketierung verbessert Update-/Herkunftsoptionen, ist aber keine Lizenz-/Sicherheits-/Fähigkeitsfreigabe. Nach Freigabe Systempaket statt Vendoring/Laufzeitdownload.

## 2. Klassifizierung und Verfahren

| Klasse | Behandlung |
|---|---|
| A | SASD-Eigenbibliothek: eigener Code, MIT, Herkunft, unabhängiger Test |
| B | Standardumgebung: OS-API, Sprachlaufzeit/Toolchain; exakte Version und Distributionsgrenze dokumentieren |
| C | Black-Box-Referenz: Verhalten beobachten, Standards/Manuals referenzieren; kein Code oder Asset übernehmen |
| D | Zulässiges Quellstudium: konzeptionell, dokumentiert, möglichst getrennt von Implementierung |
| E | Entwicklungs-/Testtool: separat ausgeführt, nicht standardmäßig verlinkt/verteilt; Freigabe |
| F | OS-Fähigkeit/externer Prozess: SSH, X-Server, Credential-Speicher; Freigabe und Sicherheitsprüfung |
| G | Gelinkte/gebündelte Ausnahme: z.B. GUI-Toolkit; konkrete Version/Pflichten/Alternativen und Auftraggeberausnahme |
| H | Abgelehnt: fremde Terminalimplementierung, proprietäre Assets, unklare Rechte, eigene Kryptografie |

Bevorzugt öffentliche Spezifikation und beobachtbares Verhalten. Bei zulässigem Quellstudium wer/was/wann/warum, Version und Bedingungen erfassen; unabhängige sachliche Anforderungen und Tests schreiben. Clean-Room-inspiriert: Recherche und Implementierung soweit möglich trennen, Implementierer erhält Spezifikation statt Code. Keine fremden Snippets in Generierungskontext, Tests oder Repo; keine Übertragung charakteristischer Ausdrucksform. Kein formal bestätigtes Clean Room oder rechtliche Freigabe behaupten. Zweifelhafte Änderung isolieren, Auftraggeber-/fachkundige Prüfung vor Aufnahme.

## 3. Kandidateninventar

Aus Marktrecherche 18.12.2026; qualitative Vorauswahl, keine aktuelle versionsspezifische Lizenzprüfung oder Messung.

| Kandidat | Lern-/Vergleichsmöglichkeit | Entscheidungsvorschlag |
|---|---|---|
| [libvterm](https://www.leonerd.org.uk/code/libvterm/) | Verhalten, Zellzustand, Callbacks/Fragmentierung | nur Referenz, kein Linken/Kopieren |
| [Contour](https://github.com/contour-terminal/contour) | modernes Verhalten, Renderertrennung, Performance | nur Referenz |
| [xterm](https://invisible-island.net/xterm/ctlseqs/) | dokumentiertes Sequenzverhalten/TERM, DEC/moderne Kompatibilität | technische Schnittstellendoku und Black Box, keine Codeübernahme |
| [PuTTY](https://www.chiark.greenend.org.uk/~sgtatham/putty/) / Tera Term / Kermit 95 | Serialparameter, historische Tasten/Encoding, SSH-Ablauf | Verhaltensreferenz; kein Code/Asset/UI-Nachbau |
| WezTerm / Tabby / electerm | Workspace-, Profil- und Transportergonomie | Produktreferenz |
| QTermWidget / VTE / xterm.js | Verhalten, GUI-Kopplung und Ressourcen | keine Integration; Lizenzklasse keine Freigabe |
| WindTerm / MobaXterm / SecureCRT / ZOC / cool-retro-term | UI-Abläufe und CRT-Darstellung | nur Ideen/eigener Entwurf, keine proprietären Assets kopieren |
| [vttest](https://invisible-island.net/vttest/vttest.html), terminal apps | Konformität und Praxistests | separate Testtools nach Prüfung; eigene Fixtures |
| [SASD UI Toolkit](https://github.com/Robin-Goerlach/SASD-UI-Toolkit) | bevorzugter SASD-eigener Präsentationskandidat; backendneutrale/Headless-Richtung | exakten Commit/Release und aktuelle Plattform-/Backendvollständigkeit bewerten; keine automatische Freigabe |
| Qt 6 / Qt Serial Port | GUI-Fallback/Referenz und Serial-API | Ausnahmekandidat nur bei fehlender Pflichtfähigkeit des bevorzugten Wegs; natives Serial bevorzugt |
| POSIX PTY / termios / sockets | native Shell-, Serial- und TCP-Grundlagen | Plattform-API-Richtung; genaue Versionen prüfen |
| [OpenSSH](https://man.openbsd.org/ssh) executable | gepflegte SSH-Fähigkeit, Hostprüfung/Forwarding | separater Prozesskandidat; Sicherheits-/Freigabegate |
| libssh / libssh2 | Schnittstellen/Grenzen vergleichen | Linking nicht geplant; keine implizite Ausnahme |
| OS credential services | geschützte Zugangsdaten | separat bewerten; transienter Fallback |
| X.Org / Xephyr / Xwayland / XQuartz / Cygwin-X | spätere Displayprovider und Isolation | separat beaufsichtigter Prozess falls freigegeben |
| tmux / Screen / Xpra | Remote-Persistenzsemantik | spätere Fähigkeitsprüfung, keine eigene Multiplexerpflicht |
| C++ standard library / compiler / CMake / CTest / sanitizers | Sprache/Laufzeit/Build/Tests | Grundlagen-/Toolkandidaten; exakte Versionen, Bedingungen, Freigabe |

## 4. Bewertung und Experimente

Je Klasse 0 unakzeptabel, 1 schwach, 2 ausreichend, 3 stark, U unverifiziert, nur mit Evidenz. Kriterien Pflichtfunktion/Testbarkeit, Herkunft/Trennung, exakte Lizenz-/Weitergabepflichten, transitive Last, Sicherheitspflege/Isolation, Portabilität, Buildreproduzierbarkeit, Ressourcen/Bedienung, Betriebsaufwand. Veto: ungeklärte Rechte/Fremdcode, unbelegter Pflicht-Sicherheitsnachweis, essenzielle Plattform fehlt, keine Freigabe. Kein Veto durch Mittelwert ausgleichen. Keine Scores ohne Versuche.

| ID | Versuch | Ergebnis/Gate |
|---|---|---|
| E-01 | exakte Toolchain, OS-, GUI- und Prozessausnahmen prüfen | Register und Freigabe, keine ungenehmigte Abhängigkeit |
| E-02 | eigener gemeinsamer Kern + erste VT-Bibliothek, Speichertransport, eigene Fixtures | deterministische Bytes/Zellen/Antworten, Limits, keine GUI |
| E-03 | eigene Szenarien Black Box gegen libvterm/Contour/xterm soweit zulässig | Verhaltensmatrix, Performance falls gemessen; kein Integrationswettbewerb |
| E-04 | DEC-Handbücher, xterm-Doku, vttest, Tera Term/Kermit | freigegebenes Manifest und Sollbytes/-tasten |
| E-05 | natives Serial vs Alternativen, realer Loopback | Hardware- und Verweigerungs-/Hotplug-Ergebnis |
| E-06 | System-SSH über eigenen Prozessadapter | Identitäts-/Auth-/Abbruchnachweis; sonst zurückstellen |
| E-07 | fixiertes SASD UI Toolkit zuerst; nativer/Qt-Fallback nur begründet | Release/Reife, Plattform/Backend, Lizenz/Herkunft, Barrierefreiheit, Rendering, Paketierung, Sicherheitspflege und Headless-Nachweis; Freigabe |
| E-08 | eigene CRT-Themes | protokollunabhängig, Kontrast/DPI/Ressourcentests |
| E-09 | eigener Parser/Codec Fuzz/Limits | kein ungelöster Absturz/Bypass |
| E-10 | später vorhandenes Display/Managed Provider Isolation | separate Freigabe und Domänen-Negativtests |
| E-11 | separat ausgeführte Persistenztools | Umfang-/Zurückstellungsentscheidung |
| E-12 | Debian zuerst, später native Plattformen/Paketierung | Plattformmatrix, Laufzeit-/Lizenznachweis |

## 5. Register und Review

Pro Kandidat ID/Klasse, Name, exakte URL/Version/Hash, Maintainer, Zweck, Alternativen eigen/nativ, Lizenzdateien/SPDX, Dateien/transitive Abhängigkeiten, Linking-/Prozess-/Distributionsmodell, Notices/Quellpflichten, Herkunft, Sicherheitspflege, Plattform, E-/UTE-T-ID, Nachweis, Entscheidung, Freigebender/Datum, Review-/Ablaufbedingung, Rückbauplan. Separat Herkunft der eigenen Module, Beitrag, Spezifikationsquelle und unabhängige Tests erfassen. Proposed → Investigating → Approved (konkrete Version/Umfang) oder Reference-only/Rejected → Review/Retired. Unknown blockiert Einbau. Keine automatischen Fetches/Vendoring/Submodules/Paketinstallationen. Paketmanager-Verfügbarkeit allein genehmigt keine Nutzung; Repository/Hersteller, exaktes Paket/Version, Signatur-/Updatekanal, Supportdauer, transitive/Laufzeitdateien und reproduzierbares Offline-Buildverhalten erfassen. Labortoolnutzung keine Distributionsfreigabe; separater Prozess keine pauschale Lizenzbefreiung. SBOM tatsächlicher verlinkter/verteilter Dateien, nicht Wunschliste. Fremdes Werk nie als MIT umdeklarieren.

Zukünftige V3-Spezifikationsquellen: [IBM-3270-Einführung](https://www.ibm.com/docs/en/zos-basic-skills?topic=enhanced-introduction-3270-terminal), [IBM-3270-Datenstrom](https://www.ibm.com/docs/en/zos-basic-skills?topic=terminal-3270-data-stream), [RFC 2355 TN3270E](https://www.rfc-editor.org/rfc/rfc2355). Sie sind Anforderungs-/Testreferenzen, keine Quellcodeabhängigkeiten oder Kompatibilitätsbeweise. Historische 1052/2260 und 5250 brauchen eigene Quellenevaluationen.

Quellen: [README](../README.de.md), [Architektur](ARCHITECTURE.de.md), [Sicherheit](SECURITY.de.md), [DEC-Handbücher](https://bitsavers.org/pdf/dec/terminal/), [xterm-Steuersequenzen](https://invisible-island.net/xterm/ctlseqs/), [SPDX](https://spdx.dev/), SASD-UTE-Markt-und-Technologierecherche-2026_12_18.md (gespeicherte Recherche, Abschnitte 11–14). Keine externen Komponenten freigegeben; tatsächliche Lizenzprüfungen, Experimente, Scores offen.
