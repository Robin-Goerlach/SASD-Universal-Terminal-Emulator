# SASD UTE – Sicherheitsarchitektur

[English](SECURITY.md) | Deutsch

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: Planungsentwurf zur Freigabe**

## 1. Auftrag und Grenzen

UTE ist nutzergesteuerter Administrationsclient, keine autonome Remediation. SASD Negative Trust: kein angeborenes Vertrauen; Nachweise verdienen Vertrauen, begrenzen, erneut prüfen und entziehen. Geltende Standardversion in 0.1 fixieren. Dokument operationalisiert Prinzip, keine Zertifizierung. Kompromittierter Arbeitsplatz oder Remote-OS außerhalb der Garantien. Keine eigene Kryptografie. Siehe [Architektur](ARCHITECTURE.de.md), [Lastenheft](REQUIREMENTS.de.md), [Teststrategie](TESTING.de.md), [Abhängigkeitspolitik](DEPENDENCY-EVALUATION.de.md); relevant UTE-R-10–15, 22–29, 34–38, 42–46.

## 2. Bedrohungsmodell und Grenzen

| Schutzgut | Bedrohung | Kontrolle |
|---|---|---|
| Hostidentität/SSH | Imitation, Schlüsselwechsel | explizite Verifikation, sicher verweigern, kein stiller Fallback |
| Credentials/Agent | Leck, Remote-Missbrauch | begrenzte OS-Credential-Nutzung, standardmäßig kein Forwarding/Secret-Logging |
| Unvertrauter Bytefluss | bösartige OSC/DCS, Fehleingaben, Erschöpfung | begrenzter inkrementeller Parser, typisierte Absichten, Default deny |
| Sitzung und Fokus | falscher Host, alter Callback, irreführender Titel | unveränderliche Sitzungs-ID/Generation, sichtbares Ziel, abgesichertes Paste |
| Konfiguration | manipulierter Import, Command Injection, Beschädigung | Validierung, Vorschau, atomare Speicherung, getrennt wiederherstellen |
| Serial/Legacy-Netz | Gerätetausch, Klartextoffenlegung | minimale Rechte, ausdrückliche Geräte-/Risikofreigabe, keine Identitätszusage |
| Lokale Prozesse | Shell-Injection, verwaiste Kinder, Eskalation | executable+argv, eigene Ressourcen, begrenzter Abbruch, kein sudo |
| X11 (später) | domänenfremder Eingabe-/Display-/Clipboardzugriff | authentifizierte Displays, bewertete OS-Isolation, Standard aus |
| Build/Release | kompromittierte Abhängigkeit oder kopierter Code | Eigenquellherkunft, Abhängigkeitsgate, Review und SBOM |
| Verfügbarkeit/Privatsphäre | Queueflut, Logleck, voller Datenträger | Speicher-/Dateigrenzen, Backpressure/sichtbarer Fehler, Opt-in und Rechte |

Grenzen zwischen Remote-Bytes und lokalen OS-Nebenwirkungen, UI und maßgeblicher Anwendung, Sitzungen, Eigen- und Fremdcode. Kein Netzwerklistener im Zeichenkern. GUI kann Rechte nicht selbst gewähren oder Trust ändern.

## 3. Negative-Trust-Modell

Separate Dimensionen: Transportvertraulichkeit, Endpunktidentität, lokale Nutzerabsicht, Nebenwirkungsautorisierung, Aktualität. Bekannter SSH-Fingerabdruck ist Identitätsnachweis, kein Beweis harmlosen Hosts. Physisches Serial oder freigegebenes Telnet/Raw impliziert keine Authentifizierung/Verschlüsselung.

| Zustand | Bedeutung / Aktion |
|---|---|
| Unverified | kein ausreichender Nachweis; vor geschützter Eingabe prüfen |
| Pending | typisierte Anfrage mit ID, Ziel, Fähigkeit, Nachweis und Ablauf; nur Anwendung entscheidet endgültig |
| Verified | akzeptierter Nachweis für exakte Identität/Policy; keine umfassenden lokalen Rechte |
| Scoped exception / TOFU | explizit freigegebener Erst-/Legacy-Zugriff; als nicht unabhängig verifiziert gekennzeichnet, begrenzter Zweck |
| Expired / revoked | neue Aktion verweigern, offene Freigaben entwerten; aktive Sitzung vorgeschlagen Eingabe sperren, Hinweis und Trennung |
| Conflict | Schlüsselwechsel oder Endpunktkonflikt; stoppen, unabhängig prüfen, nie automatisch überschreiben |

Autorisierung auf Sitzungs-ID, Generation, Endpunktidentität/Port/Fingerabdruck oder gewähltes Gerät, Fähigkeit und Policyversion begrenzen. Je Verbindung Identität neu prüfen; keine automatische Vererbung zwischen Profilen/Domänen. Laufzeitablauf monotone Uhr, persistierte Nachweise explizite Gültigkeit und Testuhr. Langfristig fixierte SSH-Schlüssel bleiben bis definierter Neubewertung, Wechsel oder Widerruf Nachweis; bekannte Hosts nie still löschen. Exakte Freigabedauer und aktiver Sitzungswiderruf benötigen Auftraggeber-ADR vor 0.6.

### 3.1 SSH-Ablauf

Endpunkt/Profil validieren, freigegebene gepflegte System-SSH-Fähigkeit (Kandidat separat installiertes OpenSSH) mit explizitem Argumentvektor, kontrollierter Umgebung/Konfiguration und Known-Host-Nachweis nutzen. Unbekannter Schlüssel benötigt unabhängigen Vergleich oder separat freigegebene sichtbar gekennzeichnete TOFU-Policy. Schlüsselwechsel blockiert vor interaktivem Zugriff, nie automatisch überschreiben. Erst nach akzeptierter Identität Authentifizierung durch kontrollierte Nutzer-/OS-Credential-Interaktion erlauben. Agent-/X11-Forwarding standardmäßig aus. Kein Geheimnis in CLI-Argumenten, Profil, Diagnose oder Auth-Mitschnitt. Bei Abbruch eigene Kanäle/Prozesse schließen; kein Downgrade/Replay. Kann Backend Garantien nicht nachweisen, SSH zurückstellen und Entscheidung einholen; keine eigene Kryptografie oder ungenehmigte Fremdbibliothek.

### 3.2 Klartext und Geräte

Raw/Telnet je Verbindung explizite Risikoakzeptanz im freigegebenen isolierten Netz; kein stiller Fallback. Serialpfad und Gerätehinweis sichtbar; Abziehen leert offene Writes, Ersatz erfordert Neuauswahl. Kein automatisches sudo/chmod/Gruppenwechsel oder Hardwareumkonfiguration. Berechtigungsfehler und elektrische Grenzen erklären, OS nicht verändern.

## 4. Vermittlung lokaler Nebenwirkungen

Parser erzeugt typisierte Absichten, nie OS-Nebenwirkungen. Anwendungspolicy empfängt Anfrage und Geltung, liefert deny/ask/allow. UI zeigt Dialog und übermittelt Antwort; Anwendung prüft Freigabe bei Nutzung erneut.

| Absicht | Standard / Kontrolle |
|---|---|
| OSC 52 Clipboard lesen/schreiben | verweigern; optionale spätere Freigabe separat prüfen |
| OSC-Links | bereinigen; nur Nutzeraktion und erlaubtes Schema |
| Fenster/Titel | echtes Ziel unveränderlich; dekorativen Titel bereinigen |
| Datei/Prozess/Download/Makro | verweigern; keine remote-ausgelöste Ausführung |
| Protokollantwort | begrenzte verifizierte Profilantwort nur an Ursprung; keine Secrets |
| Mehrzeiliges Paste/Steuerzeichen | fragen, exaktes Ziel/Inhalt zeigen; an ID/Generation/Bytes binden |
| Broadcast | deaktiviert/nicht implementiert |
| X11-Forwarding | deaktiviert; explizit freigegebene Geltung, trusted separat |

Eingabe nur Connected außer typisierter Auth-Interaktion. Ziel-/Fokus-/Generations- oder Byteänderung entwertet ausstehendes Paste/Autorisierung. Entscheidungen erneut prüfen. Deaktivierter Button keine maßgebliche Schutzmaßnahme.

## 5. Verfügbarkeit und Lebenszyklus

Vorläufige Limits gemäß Pflichtenheft: OSC/DCS max. 16 KiB, Rasterdimensionen max. 512×256, Historie höchstens 100.000 Zeilen und 64 MiB je Sitzung (erste Grenze), RX-/TX-Queue je 4 MiB, 16 Sitzungen konfigurierbar im Gesamtbudget. Connect-Timeout Kandidat 15 s, geordneter Prozessstopp 3 s vor begrenzter Terminierung ausschließlich eigenen Prozesses. Geprüfte Arithmetik, keine unbegrenzte Allokation; Backpressure oder explizit sichtbar trennen bei nicht erhaltbarer Integrität. Überlange Steuerstrings bis bekanntem Abschluss verwerfen oder Reset/Trennung, übrige Nutzdaten nie als Befehle uminterpretieren. Logs rate-limitieren. Keine persistierte Remote-Befehlsqueue; Generation schützt vor Altcallbacks. Fuzzing, Sanitizer und Lasttests aller Parser-/Codec-/Autorisierungsgrenzen; tatsächliche Limits nach Experimenten freigeben.

## 6. Speicherung und Datenschutz

Versionierte typisierte Profile (keine ausführbare Konfig); Schema, Größe, Pfade, lokale executable/args und Kollisionen prüfen. Importvorschau; nie Verbindung/Prozess starten oder importierte Hostfreigaben vertrauen. Atomarer Ersatz, vorherige gültige Sicherung, lesender Recovery-Modus fehlerhaftes Schema. XDG-nutzerbeschränkter Speicher. Credentials über genehmigten OS-Keyring soweit verfügbar, sonst transiente Abfrage; kein Klartextpersistenz-Fallback. Keine perfekte Speichernullung versprechen.

Diagnosemetadaten-Allowlist, kein Terminalstrom/Secrets; Remote-/Kindprozessfehler bereinigen. Separater optionaler Mitschnitt, Aufnahmeanzeige, restriktive Rechte und Rotationsvorschlag 64 MiB/Datei × 3, Standard aus und während lokaler Auth pausieren. Remote kann Geheimnisse ausgeben, keine perfekte Redaktion behaupten. Standardexport ohne Secrets/Trustfreigaben. Keine Telemetrie, Sync, unaufgeforderter Netzverkehr oder Self-Healing. Synthetische Testgeheimnisse in Profilen, Logs, Prozessargs, Export und Fehlern prüfen. Keine echten Endpunkte oder Mitschnitte veröffentlichen.

## 7. Grafikgrenze (später)

SSH-Forwarding über vorhandenes X-Display nur Opt-in, authentifiziertes Display, untrusted Modus bevorzugt soweit unterstützt; keine vollständige Isolation. Trusted explizite informierte begrenzte Akzeptanz. Managed Server separat überwachter Prozess, getrennte Displaycredentials/Sockets/Instanzen je Domäne soweit möglich und OS-Isolationsbewertung. Keine breite xhost-Freigabe oder öffentliche X11-Listener. Clipboard-/Fokus-/Eingabepolicy definieren, Autorisierung entziehen/eigenen Server beim Schließen stoppen. Separate Instanz allein kein Isolationsnachweis; domänenübergreifenden Verweigerungstest fordern, sonst sperren. XDMCP später nur freigegebenes isoliertes Netz; kein Standardlistener.

### 7.1 Legacy-Mainframe-Transportgrenze (Version 3)

TN3270/TN3270E liefert Terminal-Record-Semantik, aber nicht von selbst moderne Vertraulichkeit oder Serverauthentifizierung. Hostidentität, DNS/Routing, jedes ausgehandelte Gerät/LU und alle empfangenen Records bleiben unvertraut. Klartextnutzung erfordert dieselbe explizite Warnung je Profil und isolierte Netzpolicy wie Telnet; wenn die Zielumgebung es unterstützt, einen separat freigegebenen geschützten Tunnel bevorzugen, ohne eigene Kryptografie zu erfinden. Niemals „sicheres 3270“ allein wegen TN3270E behaupten. Recordlänge, abgebildeten Puffer, Felder, Codepage-Konvertierung und Verhandlungszustand begrenzen; fehlerhafte Orders/Adressen/Header/Status werden typisierte Protokollfehler, nie lokale Wirkungen. AID-Tasten und Einfügen sind ausgehende Aktionen und durchlaufen Ziel-/Generationsbestätigung. Kein automatischer Reconnect, Credential-Replay oder wiederholte AID-Aktion.

## 8. Lieferkette und Abnahme

MIT-Eigencode; keine kopierte/übersetzte Implementierung; dokumentierte Herkunft und versionsspezifisches Abhängigkeitsgate; SBOM, Notices und tatsächlich verlinkte/verteilte Dateien prüfen. Eigencode reduziert manche Rechtsrisiken, garantiert keine rechtliche Freigabe. Releaseblocker: ungelöste unautorisierte Wirkung, Trust-Bypass, Secret-Leck, sitzungsübergreifender Write, kritischer Parser-/Ressourcenfehler oder fehlender Pflichtnachweis. Soweit möglich unabhängig reviewen; SHA, Test-ID, Umgebung, Soll/Ist, Status und Restrisiko erfassen. Schwachstellen: bereinigte Reproduktion privat sichern, bewerten, Regressionstest/Fix und verifizieren; Sicherheitsmeldekanal vor Release festlegen. Keine erfundene SLA oder Kontaktstelle.

Offene Entscheidungen: Umfang/Ablauf/Widerruf, gepflegte SSH-Integration, Gerätehinweise, Credential-/Toolkit- und Systempaketausnahmen, Ressourcenlimits, Mitschnittpfade und X11-Bedrohung/OS-Isolation. Funktion stoppen, falls Voraussetzungen nicht nachweisbar.
