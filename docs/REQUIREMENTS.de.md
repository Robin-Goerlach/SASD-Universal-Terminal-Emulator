# SASD Universal Terminal Emulator – Lastenheft

[English](REQUIREMENTS.md) | Deutsch · [Pflichtenheft](FUNCTIONAL-SPECIFICATION.de.md)

**Version:** 0.3 · **Stand:** 18.12.2026 · **Status:** Entwurf zur Freigabe

## 1. Zweck und Status

Dieses Lastenheft beschreibt, **was** SASD UTE erreichen soll und warum. Es ist der vorgeschlagene Anforderungsstand zur Prüfung durch den Auftraggeber; keine Implementierungsfreigabe, vertragliche Abnahme, kein Testbericht und keine Behauptung, die Software existiere bereits. Das zugehörige [Pflichtenheft](FUNCTIONAL-SPECIFICATION.de.md) beschreibt die Umsetzung. Die [Projekt-README](../README.de.md) definiert die Produktvision.

UTE ist eine native Zugriffs- und Administrationsumgebung über Computergenerationen hinweg: von realen seriellen Konsolen und DEC-Terminals über moderne Linux-/UNIX-Zeichenanwendungen bis hin zu späteren grafischen Remote-Sitzungen. Administratoren sollen nicht allein wegen anderer Verbindungswege oder Terminalgenerationen das Programm wechseln müssen. Historische Treue muss messbar sein; moderne Komfortfunktionen dürfen historische Protokollsemantik nicht verändern.

**Beteiligte:** Robin Görlach / SASD als Auftraggeber; Entwicklung und Review; Administratoren, Netzwerktechniker, Embedded-Entwickler, historische Computerforschung, Terminalanwendungsentwickler und Laborbetreiber; später Nutzer grafischer Remote-Anwendungen. Der Auftraggeber genehmigt Umfang, Abnahmebudgets, Sicherheitsausnahmen und Änderungen. Die Entwicklung erbringt Nachweise; ein Reviewer verifiziert Ergebnisse möglichst unabhängig.

## 2. Kontext und Nutzen

| Szenario | Nutzen für Anwender | Grenze |
|---|---|---|
| UC-01: realen Router, Switch oder historischen Host verbinden | Serielles Gerät und Parameter auswählen, Konsolenausgabe sehen, interagieren und sicher trennen | UTE ist kein USB-Gerätetreiber oder elektrischer Wandler; RS-232 und TTL-UART benötigen geeignete Hardware |
| UC-02: Linux-/UNIX-Server administrieren | Gespeichertes SSH-Profil wählen, Identität verifizieren, anmelden, vim/htop bedienen und trennen | UTE autorisiert keine Aktionen im Remote-OS und führt keine automatische Remediation durch |
| UC-03: lokale Shell verwenden | Interaktives Linux-PTY öffnen, Vollbildanwendung ausführen, Größe ändern und schließen | UTE ist keine Shell oder Betriebssystem |
| UC-04: historischen Netzwerkdienst untersuchen | Telnet/Raw TCP ausdrücklich wählen, Klartextrisiko freigeben, historisch passendes Profil verwenden | Nur freigegebenes isoliertes Netz; kein stiller Downgrade |
| UC-05: Terminalverhalten erforschen | VT100 und optional CRT-Theme wählen, Verhalten gegen DEC-Referenz und modernes Profil vergleichen | Theme ist keine Emulation; keine Behauptung physischer oder elektrischer Nachbildung |
| UC-06: mehrere Hosts verwalten | Favoriten/letzte Profile finden, Tabs wechseln, aktives Ziel erkennen und sicher einfügen | Kein versehentliches Broadcast oder geteilte Geheimnisse/Vertrauen |
| UC-07: Terminalanwendungen testen | Dokumentierte TERM-/terminfo-, Eingabe-, Cursor- und Darstellungsszenarien reproduzieren | Keine pauschale Zusage vollständiger xterm- oder aller DEC-Profile |
| UC-08: grafische UNIX-Anwendungen öffnen (später) | Autorisiertes SSH-X11-Forwarding aktivieren, lokales Display und später verwaltete Arbeitsbereiche nutzen | X11 ist kein VT-Zeichenstrom; unverwalteter Displayzugriff ist keine Sicherheitsgarantie |

## 3. Umfang und Release-Grenzen

- **Erstes nutzbares Release (1.0):** Debian-first-Linux-Desktop, historisches VT100-Referenzprofil, praxistaugliches ANSI/xterm und unterstützte xterm-256color-Funktionen, interaktive serielle Verbindung, lokales PTY, Raw TCP, Telnet und SSH, wiederverwendbare Profile, Tabs, optionale historische Darstellung, sichere Defaults, Kompatibilitätsmatrix, zweisprachige Doku und verifizierte Installierbarkeit.
- **1.x:** Weitere einzeln validierte DEC-Profile; evaluierte Ubuntu-/Rocky-/ARM64-Builds, SSH-Erweiterungen und optionales Forwarding über vorhandenen X-Server nach Freigabe.
- **2.0:** Optionaler separat verwalteter X11-Server/Provider und grafischer Arbeitsbereich, abhängig vom Sicherheitsnachweis.
- **Später / gesonderte Produktentscheidungen:** Weitere Plattformen, spezialisierte Hostemulation (TN3270/5250), Xpra, XDMCP, RDP/VNC, Sixel/Tektronix, Dateitransfer (SFTP/Kermit), Makros/Scripting, Cloud-Sync, Mobil-/Browserclient und Remote-Multiplexing-Dienst. Nichts davon ist Pflicht für 1.0.
- Ausgeschlossen: Rechner-/CPU-Emulator, OS- oder VM-Manager, neue Kryptografie, neuer vollständiger X11-Server, automatische Ausführung/Remediation, Kopieren proprietärer Oberflächen/Assets und unbelegte Vollständigkeitszusagen.

## 4. Anforderungskonvention

Jede UTE-R-XX-ID ist unveränderlich. **M** (Muss für 1.0), **S** (Soll; Zurückstellung nur mit vom Auftraggeber genehmigter Begründung), **M2** (Muss bei freigegebenem grafischem Managed-Release 2.0), **C** (Kandidat, gesonderte Freigabe). Der Meilenstein bezeichnet erste geplante Lieferung/Evaluation, kein Kalenderdatum. Sicherheitsanforderungen greifen ab der ersten Funktion mit entsprechendem Risiko, nicht erst am genannten Meilenstein. Risikoreiche Vorschläge und Zahlenziele sind freigabepflichtig; es wurden keine realen Tests ausgeführt.

## 5. Anforderungskatalog

**Revision 0.3:** SASD UI Toolkit wird bevorzugter GUI-Kandidat ohne Vorabfreigabe; gepflegte OS-/Distributionspakete dürfen ein dokumentiertes Gate durchlaufen; keine eigene SSH-Kryptografie; UTE-R-47–48 ergänzen GUI-Auswahl und die separat entworfene IBM-Mainframe-Familie für V3. **Revision 0.2:** Eigenentwicklung unter MIT, Library-first und dünne Präsentation sind Auftraggebervorgaben. UTE-R-43–46 ergänzen die bestehenden IDs. Frühere Integrationspräferenz der Marktrecherche ersetzt; Referenzen nur Vergleich. Siehe [Architektur](ARCHITECTURE.de.md) und [Abhängigkeitsevaluation](DEPENDENCY-EVALUATION.de.md).

### UTE-R-01

**Priorität / Meilenstein:** M / 0.1

Unabhängige Profile und Transporte: Emulation getrennt vom Verbindungsweg wählen; unzulässige Kombinationen vor Verbindungsaufbau ablehnen.

**Abnahmekriterium:** Gleiches VT-Profil mit Speicher- und Serial-Testtransport; unzulässige Kombination verständlich gemeldet.

**Umsetzung und Test:** [UTE-S-01 / UTE-T-01](FUNCTIONAL-SPECIFICATION.de.md#ute-s-01)

### UTE-R-02

**Priorität / Meilenstein:** M / 0.3

VT100-Referenzprofil: Cursorposition, Ränder, Scrollen, Umbruch, Tabulatoren, Löschen, Einfügen/Entfernen soweit zutreffend, Attribute und Rücksetzen gemäß Umfang.

**Abnahmekriterium:** Alle Pflichtfälle der freigegebenen DEC-Profilmatrix bestehen; Abweichungen sind ausdrücklich dokumentiert.

**Umsetzung und Test:** [UTE-S-02 / UTE-T-02](FUNCTIONAL-SPECIFICATION.de.md#ute-s-02)

### UTE-R-03

**Priorität / Meilenstein:** M / 0.3

Historische Eingabe und Zeichensätze: DEC-Spezialgrafik, G0/G1-Auswahl, Cursor- und Ziffernblock-Anwendungsmodus, PF-Tasten, Identifikations-/Statusantworten.

**Abnahmekriterium:** Freigegebene Byte-Tests stimmen mit spezifizierten Tasten- und Geräteantworten überein; keine modernen Erweiterungen im VT100-Modus deklariert.

**Umsetzung und Test:** [UTE-S-03 / UTE-T-03](FUNCTIONAL-SPECIFICATION.de.md#ute-s-03)

### UTE-R-04

**Priorität / Meilenstein:** S / 0.3

Historische Geometrie: 80×24 als Basis, 132 Spalten und doppelt breite/hohe Zeilen soweit spezifiziert und machbar.

**Abnahmekriterium:** Unterstützte Geometrie und Zeilenattribute bestehen Tests; fehlendes Verhalten dokumentiert ohne falsche Zusagen.

**Umsetzung und Test:** [UTE-S-04 / UTE-T-04](FUNCTIONAL-SPECIFICATION.de.md#ute-s-04)

### UTE-R-05

**Priorität / Meilenstein:** M / 0.7

ANSI/ECMA-48 und praxistaugliches xterm-Profil mit Cursor, SGR, Editierfunktionen, Anwendungsmodi und korrekter Terminalidentität.

**Abnahmekriterium:** Deklarierte Pflichtsequenzen bestehen; vim und ncurses zeigen korrekte Darstellung und Tasteneingabe.

**Umsetzung und Test:** [UTE-S-05 / UTE-T-05](FUNCTIONAL-SPECIFICATION.de.md#ute-s-05)

### UTE-R-06

**Priorität / Meilenstein:** M / 0.8

Moderner Text: UTF-8, breite und kombinierende Zeichen, 16/256 Farben, alternativer Bildschirm und begrenzter Scrollback.

**Abnahmekriterium:** Mehrsprachiger Text, Farbpalette und Wiederherstellung des alternativen Puffers bestehen; kein Fehler bei fragmentiertem UTF-8.

**Umsetzung und Test:** [UTE-S-06 / UTE-T-06](FUNCTIONAL-SPECIFICATION.de.md#ute-s-06)

### UTE-R-07

**Priorität / Meilenstein:** S / 0.8

True Color und erweiterte xterm-Funktionen nur nach Verifikation; keine Zusage vollständiger xterm-Implementierung.

**Abnahmekriterium:** Jede deklarierte Erweiterung hat einen bestandenen Test und dokumentierte Profilzuordnung.

**Umsetzung und Test:** [UTE-S-07 / UTE-T-07](FUNCTIONAL-SPECIFICATION.de.md#ute-s-07)

### UTE-R-08

**Priorität / Meilenstein:** M / 0.8

Tastatur, Funktionstasten, Modifier, Größenänderung, Mausmeldungen und Bracketed Paste in unterstützten modernen Modi.

**Abnahmekriterium:** Host erhält definierte Bytes nur im aktivierten Modus; Größenänderung erhält dokumentierten Zustand und meldet Geometrie.

**Umsetzung und Test:** [UTE-S-08 / UTE-T-08](FUNCTIONAL-SPECIFICATION.de.md#ute-s-08)

### UTE-R-09

**Priorität / Meilenstein:** M / 0.9

Moderne und historische CRT-Darstellung unabhängig vom Protokollverhalten; lesbarer moderner Standard und optionale grüne/bernsteinfarbene Monochromanzeige ohne Kopie proprietärer Assets.

**Abnahmekriterium:** Themewechsel lässt Zellen, Hostbytes und TERM unverändert; Effekte abschaltbar.

**Umsetzung und Test:** [UTE-S-09 / UTE-T-09](FUNCTIONAL-SPECIFICATION.de.md#ute-s-09)

### UTE-R-10

**Priorität / Meilenstein:** M / 0.2

Physische RS-232- und vom OS erkannte USB-Seriell-Ports: Geräteliste/-wahl, Geschwindigkeit, Bits, Parität, Stopbits, Flusskontrolle, Break soweit unterstützt, Zeilenenden und lokales Echo.

**Abnahmekriterium:** Loopback und mindestens ein realer Adapter/Gerät tauschen erwartete Bytes aus; nicht unterstützte Einstellungen/Fehler explizit.

**Umsetzung und Test:** [UTE-S-10 / UTE-T-10](FUNCTIONAL-SPECIFICATION.de.md#ute-s-10)

### UTE-R-11

**Priorität / Meilenstein:** M / 0.2

Verlust serieller Geräte, fehlende Rechte, belegte Ports und Wiederverbindung ohne Blockieren oder Senden alter Befehle an anderes Gerät behandeln.

**Abnahmekriterium:** Abziehen/belegt/fehlende Rechte zeigen verständlichen Status; Wiederverbindung erfordert Auswahl und spielt keine Befehle ab.

**Umsetzung und Test:** [UTE-S-11 / UTE-T-11](FUNCTIONAL-SPECIFICATION.de.md#ute-s-11)

### UTE-R-12

**Priorität / Meilenstein:** M / 0.4

Lokale Linux-Shell und interaktive Programme mit PTY, Umgebung, Größenänderung, Exitstatus und benutzergesteuertem Beenden.

**Abnahmekriterium:** Shell, Vollbildanwendung und Exit/Interrupt funktionieren als normaler Nutzer; kein verwaister Kindprozess beim Schließen.

**Umsetzung und Test:** [UTE-S-12 / UTE-T-12](FUNCTIONAL-SPECIFICATION.de.md#ute-s-12)

### UTE-R-13

**Priorität / Meilenstein:** M / 0.5

Raw-TCP-Client für ausdrücklich freigegebene Legacy-Endpunkte; Bytefluss ohne Telnet-Ersetzung.

**Abnahmekriterium:** Lokaler Testserver spiegelt beliebige Bytes einschließlich 0xff; Klartextwarnung und Abbruch verfügbar.

**Umsetzung und Test:** [UTE-S-13 / UTE-T-13](FUNCTIONAL-SPECIFICATION.de.md#ute-s-13)

### UTE-R-14

**Priorität / Meilenstein:** M / 0.5

Telnet nur durch ausdrückliche Auswahl in freigegebenen isolierten Netzen; korrekte Optionsverhandlung, IAC-Escaping, Terminaltyp und Fenstergröße soweit unterstützt.

**Abnahmekriterium:** Telnet-Steuerbytes erscheinen nicht als Text; unterstützte Verhandlung endet ohne Schleifen; Warnung nicht still umgehbar.

**Umsetzung und Test:** [UTE-S-14 / UTE-T-14](FUNCTIONAL-SPECIFICATION.de.md#ute-s-14)

### UTE-R-15

**Priorität / Meilenstein:** M / 0.6

Interaktiver SSH-Zugriff mit Hostidentitätsprüfung, Passwort-/Schlüssel-/Agent-Authentifizierung soweit unterstützt, Abbruch, PTY und Größenänderung.

**Abnahmekriterium:** Bekannter Host funktioniert; unbekannte/geänderte Schlüssel durchlaufen expliziten Vertrauensprozess; fehlgeschlagene/abgebrochene Anmeldung sendet keine Shell-Eingabe.

**Umsetzung und Test:** [UTE-S-15 / UTE-T-15](FUNCTIONAL-SPECIFICATION.de.md#ute-s-15)

### UTE-R-16

**Priorität / Meilenstein:** S / 1.x

SSH-Jump-Hosts und optionale persistente Textsitzungen nach Kernrelease; Wiederverbindung bedeutet nicht wiederhergestellten Remote-Prozess.

**Abnahmekriterium:** Jeder Hop identitätsgeprüft; dokumentiertes tmux-/Screen-Verhalten von UTE-Reconnect unterschieden.

**Umsetzung und Test:** [UTE-S-16 / UTE-T-16](FUNCTIONAL-SPECIFICATION.de.md#ute-s-16)

### UTE-R-17

**Priorität / Meilenstein:** M / 0.9

Wiederverwendbare kategorisierte Profile: Name, Endpunkt, Transport, Emulation, Anzeige und nichtgeheime Einstellungen; anlegen/bearbeiten/duplizieren/löschen/Favoriten/zuletzt/Suche; keine Cloud-Abhängigkeit.

**Abnahmekriterium:** Neustart erhält Profile; Export/Import ohne Geheimnisse; ungültiger Import überschreibt keine Daten.

**Umsetzung und Test:** [UTE-S-17 / UTE-T-17](FUNCTIONAL-SPECIFICATION.de.md#ute-s-17)

### UTE-R-18

**Priorität / Meilenstein:** M / 0.9

Mehrere unabhängige Sitzungen mit Tabs, Hostkennzeichnung, Status, expliziter Trennung und Bestätigung vor Schließen aktiver Sitzungen.

**Abnahmekriterium:** Zwei parallele Sitzungen vermischen weder Ausgabe, Eingabe, Geheimnisse noch Vertrauen; aktives Ziel auch bei Fehler sichtbar.

**Umsetzung und Test:** [UTE-S-18 / UTE-T-18](FUNCTIONAL-SPECIFICATION.de.md#ute-s-18)

### UTE-R-19

**Priorität / Meilenstein:** S / 0.9

Geteilte Ansichten, abtrennbare Fenster, mehrere Monitore und Vollbild schrittweise, ohne die Zielidentität zu verstecken.

**Abnahmekriterium:** Unterstützte Layoutoperationen erhalten ein eindeutiges Eingabeziel, dieselbe aktive Sitzung und lesbaren Status; fehlende Layouts dokumentiert.

**Umsetzung und Test:** [UTE-S-19 / UTE-T-19](FUNCTIONAL-SPECIFICATION.de.md#ute-s-19)

### UTE-R-20

**Priorität / Meilenstein:** M / 0.9

Dashboard mit lokaler Shell, neuer Verbindung, aktiven Sitzungen, Favoriten und zuletzt verwendeten; Standard-/Expertenansicht, kontextabhängige Felder und verständliche Orientierung.

**Abnahmekriterium:** Nutzer erledigt lokale, SSH- und Serial-Aufgaben ohne irrelevante Einstellungen; alle Einstellungen bleiben zugänglich.

**Umsetzung und Test:** [UTE-S-20 / UTE-T-20](FUNCTIONAL-SPECIFICATION.de.md#ute-s-20)

### UTE-R-21

**Priorität / Meilenstein:** M / 0.9

Barrierefreiheit: Tastaturnavigation/Fokus, skalierbare Schrift/DPI, Kontrast und Status nicht allein durch Farbe; Terminalauswahl/Kopieren und Verlaufssuche.

**Abnahmekriterium:** Dashboard, Profilformular und Sitzungswechsel ohne Maus; lesbarer hoher Kontrast und 200% Skalierung; Verlaufssuche sendet keine Bytes.

**Umsetzung und Test:** [UTE-S-21 / UTE-T-21](FUNCTIONAL-SPECIFICATION.de.md#ute-s-21)

### UTE-R-22

**Priorität / Meilenstein:** M / 0.9

Verbindungslebenszyklus, Abbruch, Zeitlimits, sichtbare Fehler, manuelle Wiederverbindung und keine automatische Befehlswiederholung.

**Abnahmekriterium:** Fehler blockieren UI nicht; fehlgeschlagene Sitzung schließbar; Wiederverbindung schafft neuen Eingabekontext und sendet keine alten Befehle.

**Umsetzung und Test:** [UTE-S-22 / UTE-T-22](FUNCTIONAL-SPECIFICATION.de.md#ute-s-22)

### UTE-R-23

**Priorität / Meilenstein:** M / 0.6

Negative Trust: anfangs unverifiziert; Hostschlüsselnachweis explizit, Geltung pro Identität/Sitzung, Änderungen ablehnen; Vertrauen prüfen/entziehen und temporäre Freigaben zeitlich begrenzen.

**Abnahmekriterium:** Abweichender Schlüssel blockiert Zugriff; Entzug blockiert nächsten Aufbau und entwertet betroffene temporäre Rechte; andere Hosts unverändert.

**Umsetzung und Test:** [UTE-S-23 / UTE-T-23](FUNCTIONAL-SPECIFICATION.de.md#ute-s-23)

### UTE-R-24

**Priorität / Meilenstein:** M / 0.6

Keine Geheimnisse im Klartext in Konfiguration, Diagnoselog oder Prozessargumenten; OS-Zugangsdienst oder sitzungsgebundene Abfrage.

**Abnahmekriterium:** Dateien, Prozessargumente und Diagnose nach Anmeldung inspiziert; kein Testgeheimnis aufgefunden.

**Umsetzung und Test:** [UTE-S-24 / UTE-T-24](FUNCTIONAL-SPECIFICATION.de.md#ute-s-24)

### UTE-R-25

**Priorität / Meilenstein:** M / 0.1

Remote-Eingabe und importierte Profile sind nicht vertrauenswürdig; keine Remote-Sequenz darf unbemerkt auf Zwischenablage, Dateien, lokale Befehle, Links oder Fenstersteuerung zugreifen.

**Abnahmekriterium:** Blockierte Nebenwirkungen lassen OS-Zustand unverändert; erlaubte Benutzeraktion ist explizit, begrenzt und nachvollziehbar.

**Umsetzung und Test:** [UTE-S-25 / UTE-T-25](FUNCTIONAL-SPECIFICATION.de.md#ute-s-25)

### UTE-R-26

**Priorität / Meilenstein:** M / 0.8

Sicheres Einfügen: Ziel anzeigen und mehrzeiliges Einfügen/Steuerzeichen bestätigen; kein Broadcast als v1-Standard; keine unbeaufsichtigte Befehlsausführung.

**Abnahmekriterium:** Abbruch sendet null Bytes; Bestätigung sendet nur geprüften Inhalt an gewählte Sitzung; Fokuswechsel entwertet offene Freigabe.

**Umsetzung und Test:** [UTE-S-26 / UTE-T-26](FUNCTIONAL-SPECIFICATION.de.md#ute-s-26)

### UTE-R-27

**Priorität / Meilenstein:** M / 0.9

Optionale sitzungsbezogene Protokollierung mit expliziter Dateiwahl, sichtbarer Aufnahme, Rotation/Limits und Warnung vor sensibler Remote-Ausgabe; Diagnose getrennt.

**Abnahmekriterium:** Standardmäßig kein Mitschnitt; Aktivieren/Deaktivieren funktioniert; Logfehler sichtbar; Authentifizierungsdaten aus Diagnose ausgeschlossen.

**Umsetzung und Test:** [UTE-S-27 / UTE-T-27](FUNCTIONAL-SPECIFICATION.de.md#ute-s-27)

### UTE-R-28

**Priorität / Meilenstein:** M / 0.1

Speicher, Warteschlangen, Bildschirmmaße und Escape-Strings begrenzen; fehlerhafte/fragmentierte Daten dürfen Anwendung nicht abstürzen/blockieren lassen.

**Abnahmekriterium:** Freigegebene Limits greifen; beliebige Fragmentierung liefert gleiche gültige Ergebnisse; Fuzzing/Sanitizer ohne ungelösten Release-Blocker.

**Umsetzung und Test:** [UTE-S-28 / UTE-T-28](FUNCTIONAL-SPECIFICATION.de.md#ute-s-28)

### UTE-R-29

**Priorität / Meilenstein:** M / 0.1

Minimale Rechte und Isolation: als normaler Nutzer ausführen; kein versteckter Listener/Dienst, implizite Eskalation, Auto-Remediation oder unaufgeforderte Hintergrundaktivität.

**Abnahmekriterium:** Installation und Betrieb benötigen keine erhöhten Laufzeitrechte; keine unaufgeforderten Prozesse/Listener; Sitzungen können nicht gegenseitig schreiben.

**Umsetzung und Test:** [UTE-S-29 / UTE-T-29](FUNCTIONAL-SPECIFICATION.de.md#ute-s-29)

### UTE-R-30

**Priorität / Meilenstein:** M / 1.0

Reaktionsfähig und ressourcenschonend auf dokumentierter Debian-Referenzhardware; keine unnötige Aktivität im Leerlauf; skalierbar innerhalb dokumentierter Last.

**Abnahmekriterium:** Freigegebene Benchmark-Budgets mit reproduzierbaren Ergebnissen erreicht; keine Vergleichsbehauptungen ohne Nachweis.

**Umsetzung und Test:** [UTE-S-30 / UTE-T-30](FUNCTIONAL-SPECIFICATION.de.md#ute-s-30)

### UTE-R-31

**Priorität / Meilenstein:** M / 1.0

Installierbarer Debian-first-Linux-Desktop, lokal/seriell offline nutzbar, sauber deinstallierbar mit erhaltenen Nutzerdaten; Ubuntu/Rocky/ARM64 später validieren.

**Abnahmekriterium:** Frische unterstützte Debian-Installation startet ohne Netzkonto/X11-Subsystem; Deinstallation erhält Profile außer bei ausdrücklichem Entfernen.

**Umsetzung und Test:** [UTE-S-31 / UTE-T-31](FUNCTIONAL-SPECIFICATION.de.md#ute-s-31)

### UTE-R-32

**Priorität / Meilenstein:** S / 1.x

Linux Ubuntu und Rocky, ARM64/Raspberry Pi; Windows und macOS später; nur getestete Plattformversionen/Funktionsmatrix deklarieren.

**Abnahmekriterium:** Plattformmatrix verzeichnet native Testergebnisse und Einschränkungen; keine ungetestete Zusage.

**Umsetzung und Test:** [UTE-S-32 / UTE-T-32](FUNCTIONAL-SPECIFICATION.de.md#ute-s-32)

### UTE-R-33

**Priorität / Meilenstein:** S / 1.x

Weitere VT52-, VT102-/VT220- und später VT320/420/520-Profile nur mit Spezifikationen und Kompatibilitätsnachweisen.

**Abnahmekriterium:** Neues Profil hat explizite Fähigkeitsmatrix, TERM-Regel und unabhängig reproduzierte Testergebnisse.

**Umsetzung und Test:** [UTE-S-33 / UTE-T-33](FUNCTIONAL-SPECIFICATION.de.md#ute-s-33)

### UTE-R-34

**Priorität / Meilenstein:** S / 1.x

Opt-in SSH-X11-Forwarding über vorhandenes Arbeitsplatzdisplay; grafischer Zugriff getrennt vom Textparser und standardmäßig aus.

**Abnahmekriterium:** Text funktioniert ohne X11; freigegebenes Forwarding zeigt Testanwendung; Ablehnung/fehlendes Display transparent.

**Umsetzung und Test:** [UTE-S-34 / UTE-T-34](FUNCTIONAL-SPECIFICATION.de.md#ute-s-34)

### UTE-R-35

**Priorität / Meilenstein:** M2 / 2.0

Optionaler verwalteter X11-Server-Lebenszyklus, separat installierbar; grafische Arbeitsbereiche, einzelne Fenster und Vollbild soweit unterstützt.

**Abnahmekriterium:** Start/Stopp/Absturzbehandlung und Fokus funktionieren; Textkernpaket ohne verpflichtende Managed-Server-Abhängigkeit.

**Umsetzung und Test:** [UTE-S-35 / UTE-T-35](FUNCTIONAL-SPECIFICATION.de.md#ute-s-35)

### UTE-R-36

**Priorität / Meilenstein:** M2 / 2.0

Grafischer Zugriff muss Vertrauensbereiche unterscheiden und unautorisierten Displayzugriff verhindern; keine öffentlichen Listener oder globale xhost-Freigaben.

**Abnahmekriterium:** Unberechtigte zweite Domäne greift im definierten Bedrohungsmodell nicht auf erstes Display zu; bei unbelegter Isolation Funktion gesperrt.

**Umsetzung und Test:** [UTE-S-36 / UTE-T-36](FUNCTIONAL-SPECIFICATION.de.md#ute-s-36)

### UTE-R-37

**Priorität / Meilenstein:** C / 2.x

Historische X11-/Motif-/CDE-/DECwindows-Anwendungen, Xpra-Persistenz, optionales XDMCP nur in freigegebenen Legacy-Netzen evaluieren; RDP/VNC und andere Hostterminalfamilien nur nach gesonderter Entscheidung.

**Abnahmekriterium:** Keine Release-Zusage ohne Testumgebung, Sicherheitsbewertung und freigegebenen Umfang.

**Umsetzung und Test:** [UTE-S-37 / UTE-T-37](FUNCTIONAL-SPECIFICATION.de.md#ute-s-37)

### UTE-R-38

**Priorität / Meilenstein:** M / 0.1

Offenes, wartbares, modulares Produkt; MIT-Projektcode, alle Drittkomponenten- und Assetrechte vor Integration/Weitergabe prüfen.

**Abnahmekriterium:** Inventar enthält Versionen, Quellen, Lizenz, Pflichten und Entscheidung; ungeklärte Rechte verhindern Release.

**Umsetzung und Test:** [UTE-S-38 / UTE-T-38](FUNCTIONAL-SPECIFICATION.de.md#ute-s-38)

### UTE-R-39

**Priorität / Meilenstein:** M / 0.1

SASD Development Standard: klare Modulverantwortung, verständlicher kommentierter Code, überprüfbare Schritte und reproduzierbare automatisierte Tests; Korrektheit vor Optimierung.

**Abnahmekriterium:** Frischer Checkout baut/testet mit dokumentierter Umgebung; Review bestätigt sinnvolle Kommentare und explizite Entscheidungen.

**Umsetzung und Test:** [UTE-S-39 / UTE-T-39](FUNCTIONAL-SPECIFICATION.de.md#ute-s-39)

### UTE-R-40

**Priorität / Meilenstein:** M / 1.0

Zweisprachige englisch/deutsche Dokumentation, Installations-/Bedienhilfe, Sicherheitsgrenzen, Kompatibilitätsmatrix, Release Notes und bekannte Probleme mit Nachweisen.

**Abnahmekriterium:** Beide Fassungen konsistent und verlinkt; jede unterstützte Fähigkeit auf Test und Releaseartefakt zurückführbar.

**Umsetzung und Test:** [UTE-S-40 / UTE-T-40](FUNCTIONAL-SPECIFICATION.de.md#ute-s-40)

### UTE-R-41

**Priorität / Meilenstein:** M / 1.0

Kompatible Terminalanwendungen: vim, htop, tmux, GNU Screen, Midnight Commander, ncurses und Turbo Vision soweit verfügbar praktisch nutzen; Abweichungen dokumentieren.

**Abnahmekriterium:** Repräsentative Szenarien unterstützter Anwendungen bestehen mit korrektem Fokus, Layout, Tasten und Resize; nicht verfügbare als ungetestet markieren.

**Umsetzung und Test:** [UTE-S-41 / UTE-T-41](FUNCTIONAL-SPECIFICATION.de.md#ute-s-41)

### UTE-R-42

**Priorität / Meilenstein:** M / 1.0

Stabile Wiederherstellung und sichere Einstellungsmigration: bisherige Profile bei Upgrade/Beschädigung erhalten; klare Fehler und wiederherstellbare Sicherung; aktive Remote-Verbindungen nicht still wiederherstellen.

**Abnahmekriterium:** Unterbrochener Schreibvorgang hinterlässt ursprüngliches oder vollständiges neues Profil; ungültige Konfiguration zerstört keine Daten und verbindet nicht automatisch.

**Umsetzung und Test:** [UTE-S-42 / UTE-T-42](FUNCTIONAL-SPECIFICATION.de.md#ute-s-42)


### UTE-R-43

**Priorität / Meilenstein:** M / 0.1

SASD-Eigenentwicklung und nachvollziehbare Herkunft: Emulation, Produktlogik und wiederverwendbare Bibliotheken sind unabhängig entwickelter originaler MIT-SASD-Code. Bestehende Projekte sind Referenzen, keine zu übernehmenden Quellen. Kein Kopieren, Fork, Übersetzen, KI-Umschreiben oder struktureller Nachbau fremder Funktionsimplementierung.

**Abnahmekriterium:** Herkunft, Build-/Abhängigkeitsinventar und Beitragshistorie prüfen; keine integrierte fremde Terminalimplementierung oder nicht genehmigte Abhängigkeit; Referenzbeobachtungen getrennt vom Code.

**Umsetzung und Test:** [UTE-S-43 / UTE-T-43](FUNCTIONAL-SPECIFICATION.de.md#ute-s-43)

### UTE-R-44

**Priorität / Meilenstein:** M / 0.1

Library-first-Architektur: wiederverwendbare, unabhängig testbare SASD-Bibliotheken für gemeinsamen Terminalkern, DEC-VT- und xterm-Profile; kohärente Transport-/Session-/Hilfsbibliotheken. UTE bleibt schlanke Komposition/Präsentation; später eigenständige Projekte möglich.

**Abnahmekriterium:** Jede implementierte Bibliothek ohne GUI separat build-/testbar, mit öffentlicher dokumentierter Schnittstelle, Lizenz, Abhängigkeiten und Beispielnutzer; keine Zyklen oder doppelte gemeinsame Parserlogik.

**Umsetzung und Test:** [UTE-S-44 / UTE-T-44](FUNCTIONAL-SPECIFICATION.de.md#ute-s-44)

### UTE-R-45

**Priorität / Meilenstein:** M / 0.1

Dünne Präsentation: Buttons, Menüs, Tastenkürzel und alle UI-Aktionen rufen benannte Anwendungsmethoden auf. Fachregeln, Validierung, Autorisierung, Transport, Persistenz und Zustandswechsel außerhalb der UI. UI erfasst, bindet, zeigt Feedback und rendert lesenden Zustand.

**Abnahmekriterium:** Gleiche Aktion per Button, Shortcut oder Headless-Harness liefert identisches validiertes Ergebnis; Anwendungstests ohne Display; kein Widget ruft Transport, Persistenz oder Policy direkt auf.

**Umsetzung und Test:** [UTE-S-45 / UTE-T-45](FUNCTIONAL-SPECIFICATION.de.md#ute-s-45)

### UTE-R-46

**Priorität / Meilenstein:** M / 0.1

Native OS- und Standardsprach-/Laufzeiteinrichtungen vor externen Funktionsbibliotheken bevorzugen. Eine vom OS-Hersteller/der Distribution gepflegte und paketierte Fähigkeit darf bewertet werden; bloße Paketmanager-Verfügbarkeit ist keine Freigabe. Ein freigegebenes Systempaket wird Vendoring oder Laufzeitdownload vorgezogen. Framework-/Tool-/Prozessausnahmen separat freigeben. SSH muss eine freigegebene gepflegte Systemimplementierung verwenden; UTE entwickelt keine SSH-Kryptoprimitiven. Fehlt eine sichere freigegebene Integration, zurückstellen.

**Abnahmekriterium:** Genehmigtes Abhängigkeitsregister dokumentiert Zweck, Version, Lizenz, Notwendigkeit, Distribution/Link-/Prozessmodell und Alternativen; keine neue Abhängigkeit ohne Gate.

**Umsetzung und Test:** [UTE-S-46 / UTE-T-46](FUNCTIONAL-SPECIFICATION.de.md#ute-s-46)

### UTE-R-47

**Priorität / Meilenstein:** M / 0.1

Auswahl der GUI-Grundlage: SASD UI Toolkit zuerst als bevorzugte Präsentationsgrundlage evaluieren. Es ist weder automatisch freigegeben noch als vollständig anzunehmen. Die Präsentation bleibt austauschbar und dünn; Domänen-/Anwendungs-/Bibliothekstargets kompilieren und testen ohne GUI-Toolkit. Qt oder ein anderes Framework ist nur dokumentierter Fallback/Ausnahme nach Vergleich und Auftraggeberfreigabe.

**Abnahmekriterium:** Der Entscheidungsnachweis fixiert exakten SASD-UI-Toolkit-Commit/Release und belegt benötigte Widgets/Rendering, Tastatur/Barrierefreiheit, Zielplattformen, Paketierung, Sicherheitspflege, Lizenz/Herkunft und Headless-Abhängigkeitsgrenzen. Ein blockiertes/unzureichendes Toolkit blockiert nicht den Headless-Kern; jeder Fallback begründet seine Notwendigkeit.

**Umsetzung und Test:** [UTE-S-47 / UTE-T-47](FUNCTIONAL-SPECIFICATION.de.md#ute-s-47)

### UTE-R-48

**Priorität / Meilenstein:** C / 3.0

IBM-Mainframe-Terminalfamilie: eine separat entworfene V3 evaluieren, mit IBM 3270 über TN3270/TN3270E als erstem praktischen Kandidaten. Blockdatensätze, abgebildeter Bildschirmpuffer, Felder, AID-Tasten, EBCDIC-/Codepage-Behandlung und Geräteverhandlung dürfen nicht als VT-Escapestrom modelliert werden. Historische System/360-nahe IBM-1052-/2260-Unterstützung braucht eine eigene Studie; IBM 5250 eine eigene Umfangsentscheidung.

**Abnahmekriterium:** Vor Implementierung definiert ein genehmigter ADR genaue Terminal-/Gerätetypen, Host-/Protokolltestumgebung, öffentliche Spezifikationen, Sicherheitsmodell und Kompatibilitätszusage. Prototyp/Tests belegen, dass die Blockterminal-Engine unabhängig von VT/xterm-Parsing ist und nur passende Anwendungs-/Sitzungs-/Präsentationsverträge teilt. Keine V3-Werbung ohne gerätespezifische Evidenz.

**Umsetzung und Test:** [UTE-S-48 / UTE-T-48](FUNCTIONAL-SPECIFICATION.de.md#ute-s-48)

## 6. Abnahme, Nachweise und Änderungsverfahren

Das Release wird erst abgenommen, wenn zu allen M-Anforderungen überprüfbare PASS-Nachweise vorliegen, für alle S-Abweichungen schriftliche Entscheidungen bestehen, keine ungelösten releaseblockierenden Sicherheits- oder Datenverlustprobleme vorliegen und die Installationsanleitung unabhängig auf einem frischen unterstützten System nachvollzogen wurde. Für 2.0 gilt dasselbe Gate zusätzlich für M2. Eine Ausnahme muss ID und Originaltext erhalten; Umfang, Begründung, Risiko, genehmigender Auftraggeber und Behebungsmeilenstein sind zu dokumentieren. Ein fehlender Test ist NOT TESTED, niemals PASS. Anwenderabnahme umfasst UC-01–07 für 1.0 und UC-08 bei grafischem Release.

Jeder Nachweis enthält Anforderungs-/Test-ID, exakten Build/Commit, OS/Hardware, Profil/Transport, Testdaten/Version, Soll/Ist, PASS/FAIL/BLOCKED/NOT TESTED, Datum und verantwortlichen Reviewer. Nur bereinigte Ausgaben aufbewahren. Eine Kompatibilitätsmatrix nennt separat unterstützte, teilweise, explizit ausgeschlossene und ungetestete Fähigkeiten und muss zu deklariertem TERM passen. Messungen unterscheiden Prototyp- von Release-Ergebnissen.

**Qualitätsziele (Vorschläge, nicht gemessen):** dokumentierter Debian-x86-64-Referenzdesktop mit mindestens 4 logischen CPUs, 8 GiB RAM und SSD; Kandidatenlast vier aktive 80×24-Sitzungen, maximal 100.000 Scrollback-Zeilen je Sitzung und 1 MiB/s anhaltende aggregierte Textausgabe. Vorläufige Budgets: Kaltstart ≤ 3 s, Idle-CPU ≤ 2 % eines logischen CPU-Kerns (60-s-Mittel), Taste bis lokales Echo p95 ≤ 50 ms, stabiler residenter Speicher ≤ 512 MiB unter Kandidatenlast. Remote-Netzwerklatenz ist vom lokalen Echobenchmark ausgenommen. Mit deaktivierten Effekten messen, Effekte separat erfassen; endgültige Limits anhand E-02/E-03/E-08 und Hardwarenachweisen vor Basisfreigabe festlegen. Sicherheit, deterministische Korrektheit und Speichergrenzen nicht für Durchsatz opfern.

## 7. Meilenstein- und Entscheidungsgates

| Meilenstein | Ergebnis / Gate |
|---|---|
| 0.1 | Anforderungsreview, Abhängigkeits-/Lizenzbewertung, Eigenbibliotheksentwurf und Referenzvergleich; Build-/Testbasis und Speichertransport-Terminal |
| 0.2 | Serieller Transport, Loopback und reale Hardwareprüfung |
| 0.3 | VT100-Profilumfang, Byte- und vttest-Bericht |
| 0.4 | Lokales POSIX-PTY und praktische Shell |
| 0.5 | Raw TCP/Telnet mit Warnung und begrenzter Optionsverhandlung |
| 0.6 | SSH-Identität/Authentifizierung und Zugangsdatenverifikation |
| 0.7 | Praxistaugliches xterm/ANSI und terminfo-Verifikation |
| 0.8 | Unicode/Farben/Eingabe/Alternativpuffer und sicheres Einfügen |
| 0.9 | Profile, Arbeitsbereiche, zugängliche UI, Themes, Logs und Härtung |
| 1.0 | Installierbares Linux-Release, Performance-/Sicherheitsreview und Nachweispaket |
| 1.x | Weitere Plattformen/Profile, X11-Forwarding über vorhandenes Display und Jump-Host-Evaluation |
| 2.0 und später | Freigegebenes optionales verwaltetes X11; weitere Provider nach Evidenz |
| 3.0 | Separat freigegebene Discovery der IBM-Mainframe-Familie und 3270/TN3270E-Prototyp; historische 1052/2260-Studie |
| 3.x und später | Weitere Mainframe-Profile nur mit gerätespezifischer Evidenz; 5250 eigene Entscheidung |

Offene Entscheidungen: genauer VT100-Konformitätsumfang und Geometrie; unterstützte Debian-Releases und Hardware; Eigenbibliotheks-API, genehmigte GUI-Grundlage und System-SSH; konkrete Hostschlüssel-Vertrauens-/Ablaufregeln; endgültige Last- und Ressourcenbudgets; CRT-Standards über den vorgeschlagenen modernen Standard hinaus; X11-Isolationsmodell; welche späteren Protokolle Entwicklung rechtfertigen; genaue V3-IBM-Terminalfamilien, Hostzugang und Referenzsysteme. Durch dokumentierte Evaluation und Auftraggeberfreigabe klären; keine stillschweigenden Entscheidungen.

## 8. Quellen und Herkunft

- [Repository-README](../README.de.md) (Basiscommit 1c13c16c4e563a2141ad76b090176edbe9a84496) und englisches Gegenstück; [MIT-Lizenz](../LICENSE).
- SASD-UTE-Markt-und-Technologierecherche-2026_12_18.md (18.12.2026, Projektrecherche in den gespeicherten Dateien des Auftraggebers; hier nicht erneut veröffentlicht): Wettbewerber-/Referenztaxonomie, Abschnitt 11 Architekturoptionen, Abschnitt 12 Risiken/Lizenzen, Abschnitt 13 E-01–E-12 und Roadmap. Qualitative Recherche; keine Benchmarks oder Audits abgeschlossen.
- [IBM-3270-Einführung](https://www.ibm.com/docs/en/zos-basic-skills?topic=enhanced-introduction-3270-terminal), [IBM-3270-Datenstrom](https://www.ibm.com/docs/en/zos-basic-skills?topic=terminal-3270-data-stream) und [RFC 2355 TN3270E](https://www.rfc-editor.org/rfc/rfc2355) sind Discovery-Quellen für UTE-R-48, keine Implementierungsevidenz.
- [DEC-Handbücher](https://bitsavers.org/pdf/dec/terminal/), [xterm-Steuersequenzen](https://invisible-island.net/xterm/ctlseqs/), [vttest](https://invisible-island.net/vttest/vttest.html), [OpenSSH-Handbuch](https://man.openbsd.org/ssh), [X.Org](https://www.x.org/). Quellen zur späteren Verifikation, kein Nachweis bereits vorhandener UTE-Funktionen.
- SASD Screen Design Philosophy, SASD Development Standard und SASD Negative Trust gemäß Projekt-README; detaillierte geltende Standards während 0.1 versionsfixiert referenzieren.

## 9. Glossar

UTE: Universal Terminal Emulator; VT: DEC-Terminalfamilie; PTY: Pseudoterminal; TERM/terminfo: deklarierter Terminaltyp und Host-Fähigkeitsdatenbank; CRT: Röhrenbildschirmdarstellung; X11: grafisches Client-/Server-System; ADR: Architekturentscheidungsprotokoll; SBOM: Software-Stückliste; Vertrauensbereich: ausdrücklich begrenzte Gruppe von Identitäten und Rechten, nicht bloß eine GUI-Kategorie.
