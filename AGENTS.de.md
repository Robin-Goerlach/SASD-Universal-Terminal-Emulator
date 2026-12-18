# AGENTS.de.md — SASD Universal Terminal Emulator

[English](AGENTS.md) | Deutsch

**Version:** 0.2 · **Stand:** 18.12.2026 · **Geltung:** gesamtes Repository

## 1. Autorität und Umfang

[AGENTS.md](AGENTS.md) in deutscher Fassung. Explizite Nutzeranweisungen und höherrangige Regeln beachten. Auftraggeber Robin Görlach / SASD. Repository in Konzeption; keine allgemeine Implementierungs-, Abhängigkeitsinstallations-, Release-, Push- oder Umfangserweiterungsfreigabe. Nur ausdrücklich freigegebenes Paket bearbeiten; bei fehlender Freigabe, Konflikt oder Risiko über Umfang nachfragen. Aktuelles Repository und untergeordnete AGENTS.md vor Änderung betroffener Pfade lesen.

[README](README.de.md), [Lastenheft](docs/REQUIREMENTS.de.md), [Pflichtenheft](docs/FUNCTIONAL-SPECIFICATION.de.md), [Architektur](docs/ARCHITECTURE.de.md), [Sicherheit](docs/SECURITY.de.md), [Roadmap](docs/ROADMAP.de.md), [Teststrategie](docs/TESTING.de.md), [Abhängigkeitsevaluation](docs/DEPENDENCY-EVALUATION.de.md) lesen. Aktuell fixierte Fassungen SASD Development Standard, Screen Design Philosophy, Negative Trust und Ethics Standard soweit relevant anwenden; fehlende genaue Versionen dokumentieren, vor umfangsändernden Annahmen fragen.

## 2. Verbindliche Implementierungsregeln

- SASD besitzt originären MIT-Funktionscode. Fremde Implementierung oder proprietäre UI/Assets weder kopieren, forken, übersetzen, paraphrasieren noch rekonstruieren; Fremdcode nicht als Generierungsmaterial aufnehmen. Standards, Verhaltensreferenzen und eigene unabhängige Spezifikationen/Fixtures nutzen. Zulässiges konzeptionelles Quellstudium dokumentieren und soweit möglich von Implementierung trennen.
- Library-first: eigener gemeinsamer Terminalkern, unabhängige DEC-VT- und xterm-Profilbibliotheken, wiederverwendbare Transport-/Session-/Profil-/Security-/Plattformmodule je kohärentem Bedarf. Vorläufige Namen nicht fixiert. Keine doppelte Parserlogik, Zyklen, spekulatives Pluginsystem. Unabhängige Build-/Testtargets und Beispielnutzer.
- **Zukünftige IBM-Blockterminals getrennt halten.** Ein V3-3270/TN3270E-Paket darf Anwendungs-/Sitzungs-/Präsentationsverträge teilen, nicht VT/xterm-Parserannahmen. 1052/2260-Recherche und 5250 sind separat freizugebende Umfänge; keine Kompatibilitätszusage ohne gerätespezifische Evidenz.
- **Präsentation dünn halten.** Buttons, Menüs, Shortcuts delegieren an benannte Anwendungsmethoden. Keine Fachregeln, Validierung, Autorisierung, Protokoll-I/O, Persistenz, Lebenszyklusübergänge oder Credential-Operationen in Widgets. UI erfasst, delegiert, bindet/visualisiert Zustand und zeigt Rückmeldung; maßgebliche Prüfungen in Anwendungsdiensten. Gleiche Operation headless testbar. Domäne/Anwendung ohne GUI-/Display-Abhängigkeit kompilieren. Rendering lesend bis auf präsentationslokalen Interaktionszustand.
- Zeichenengine arbeitet auf Bytes plus Zustand; kein Socket, Clipboard-/Datei-/Prozess-/Credential-Dienst. Telnet-Codec, Transport, Emulation, Renderer und optionalen X11-Provider trennen. X11 ist nicht xterm; keinen neuen X-Server schreiben.
- C++20/CMake/CTest vorgeschlagen. Portable öffentliche Schnittstellen frei von OS-/GUI-Typen, expliziter Ressourcenbesitz/RAII, typisierte Fehler, abbrechbares asynchrones Arbeiten, generationsmarkierte Sitzungen. SASD Screen Design Philosophy ohne Kopie von Marktprodukten anwenden.
- Keine Fremdbibliothek, Plugin, Submodul, Paketerweiterung oder Netzfetch ohne explizite dokumentierte Ausnahmefreigabe. Standardsprachfunktionen/native OS-APIs bevorzugen; Toolchain und externe Fähigkeiten dokumentieren. SASD UI Toolkit zuerst als bevorzugten GUI-Adapter bewerten, aber Release/Reife fixieren/nachweisen; weder Vollständigkeit noch Freigabe voraussetzen. Qt nur Fallback/Ausnahme. Paketmanager-/OS-Hersteller-Verfügbarkeit ist keine Freigabe; nach Gate freigegebenes Systempaket vor Vendoring/Laufzeitdownload. SSH nutzt genehmigte gepflegte Systemfähigkeit, niemals eigene Protokollkryptografie; falls fehlt zurückstellen. Kein neues externes Repository ohne Freigabe; interne Targets vorbereiten.

## 3. Sicherheitsleitplanken

SECURITY.de.md lesen; lokale Wirkungen standardmäßig verweigern. Remote-Bytes, importierte Profile/externe Komponenten unvertraut. Niemals SSH-Hostprüfung umgehen, geänderten Schlüssel still akzeptieren, downgraden, Befehle abspielen oder Makro/Remediation automatisch ausführen. Explizite Klartextakzeptanz. Kein implizites Root/Admin/sudo, chmod, Benutzer-/Gruppenänderung, unaufgeforderter Listener, Telemetrie, Scheduler oder Hintergrundautomation. Keine Produktivtests/physischen Geräteänderungen ohne explizite Freigabe. Geheimnisse nie in Profil/Log/Args/Commit; synthetische Fixtures. Parser/Raster/Queues/Logs begrenzen, Fehler behandeln, Callbacks auf Generation prüfen, Sitzungsfokus/-rechte isolieren, eigene Prozesse abbrechen/aufräumen. X11 Standard aus, keine pauschalen Freigaben/öffentlichen Listener; separates Gate. Bei blockierter Leitplanke betroffene Arbeit stoppen; kein Umgehungsweg.

## 4. Arbeitsverfahren

1. Git-Status, HEAD, Branch, ausstehende Nutzeränderungen, aktuelle Anforderungen und freigegebenen Meilenstein prüfen. Nie Änderungen verwerfen, Historie umschreiben, force-pushen oder Dateien/Branches ohne Auftrag entfernen. Nutzer-Branchstrategie befolgen; keine direkte main-Implementierungsfreigabe aus Dokucommit ableiten.
2. UTE-R/S/T-IDs, betroffene Schichten, Abnahmetests und Grenzen bestimmen. Plan/Änderungen/Tests nennen. Kein spekulativer nächster Meilenstein.
3. Soweit zutreffend fehlschlagenden Regressionstest erstellen/erweitern, Soll unabhängig aus Spezifikation ableiten. Minimal kohärenter verständlicher Code, sinnvolle englische Kommentare zu Absicht/Invarianten/Risiken/Besitz/Fehlergrenzen; keine vorschnelle Optimierung. Öffentliche API-Doku, README, Beispiel und Tests bei neuem Bibliothekstarget.
4. Mit Dependency Inversion, Testdoubles und Originalcode implementieren. Kandidat nicht integrieren, nur weil installierbar. Keine generierten Outputs, Credentials, binären Abhängigkeiten oder privaten Daten committen.
5. Relevante Builds/Tests ausführen: Standalone-Targets, Headless-Anwendung, Integration und Negativ-/Sicherheitstests, GUI-Smoke soweit verfügbar. Tatsächliche Repositorybefehle statt geplanter Beispiele vor Implementierung. Doku-ID-/Link-/Paritätschecks. Nicht ausführbaren Build/Test begründen und NOT TESTED/BLOCKED/FAIL unterscheiden; nie Erfolg ohne Beobachtung.
6. Diff hinsichtlich Umfang, Herkunft, Schichtung, Sicherheit, Kommentaren, Regressionen und Doku prüfen. Exakte Befehle, Ausgabe/Status, Umgebung und Commit erfassen. Entscheidung bei ungelöstem Risiko/Ausnahme einholen. Tests nicht abschwächen.
7. Englische primäre technische Doku und vollständige deutsche .de.md-Begleitung gemeinsam aktualisieren; IDs, Links, Kompatibilität/Nachweise bewahren. Keine erfundenen Messwerte oder ungeprüften Fähigkeiten.
8. Nur autorisierte Änderungen in überprüfbaren Commits; SHA, Branch und Verifikation melden. Kein Force, Tag/Release, Push, externe Dienstkonfiguration oder Folgeaufgabe ohne Freigabe.

## 5. Abnahmecheckliste

- [ ] Umfang und IDs ermittelt, keine Erweiterung.
- [ ] Eigencode und dokumentierte Herkunft; genehmigtes Inventar aktualisiert.
- [ ] Keine Businesslogik in GUI; Headless-App/Kern und Standalone-Bibliothekstest soweit geändert.
- [ ] Sitzung, Policy, Abbruch, Limits und Fehlerfälle verifiziert.
- [ ] Tests tatsächlich ausgeführt/Ergebnisse erfasst oder explizit blockiert; keine unbelegten Behauptungen.
- [ ] Englisch/Deutsch konsistent, Beispiele als Vorschlag gekennzeichnet falls nicht ausführbar.
- [ ] Diff begrenzt, keine Geheimnisse/generierte Dateien, Nutzeränderungen erhalten.
- [ ] Offene Entscheidungen, Einschränkungen, SHA/Branch/Tests und nächste Empfehlung melden.

Releaseabnahme erfordert Auftraggeberfreigabe und Pflichtnachweise gemäß Roadmap, unabhängig von grünen Unit-Tests. Bei Blockade Arbeitsstand erhalten und genau Restarbeiten sowie Entscheidung benennen.
