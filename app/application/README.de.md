# Headless-Anwendungsdienst

[English](README.md) | Deutsch

Eigenständiger SASD-MIT-Code und synthetische Fixtures auf Grundlage der Projektspezifikation und der vom Eigentümer freigegebenen Phase 0.1. Keine fremde Terminalimplementierung oder Abhängigkeiten.

## Anwendungsfälle und Besitz

Die statische Bibliothek `sasd-ute-application` exportiert `<sasd/application/session_application.hpp>` und den Kontrakt `<sasd/application/transport_factory.hpp>` für den Composition Root. Sie linkt nur `sasd-session` (und dessen Kern-/Transportkontrakte), keinen konkreten Adapter und keine GUI.

- Eine nicht kopierbare `SessionApplication` besitzt eine Registry. Der Composition Root liefert eine `TransportFactory&`, die die Anwendung überleben muss. Dies ist eine vertrauenswürdige interne Abhängigkeit, kein extern ladbarer Provider.
- `openSession(id, columns, rows)` ruft vor Anforderung eines **neuen inaktiven** Adapters das nicht allokierende `checkOpen` der Sitzung auf. Unbekannte IDs, nicht verfügbare Slots, erschöpfte Generationen und ungültige Dimensionen werden vor Factory-Aufruf abgelehnt. Die Sitzung wiederholt die Prüfungen und validiert den Adapter vor Verbindungsaufbau. `Terminal::dimensionsValid` ist die einzige Quelle der Geometrievalidierung.
- Die Factory darf in dieser Phase nur Memory-Adapter und synthetische Testdoubles erzeugen: kein I/O, Verbindungsaufbau, reentrant aufgerufene Anwendungsmethoden oder echte Transporte. Bei Fehler liefert sie einen typisierten Fehler und einen Nulladapter; widersprüchliche Factory-Ergebnisse werden abgelehnt, ein inkompatibler nicht inaktiver Adapter durch die Sitzung. `OpenResult::error` ist maßgeblich, mit Sitzungs-/Factory-Fehlerdetails und einem Token nur bei Erfolg. Fehlgeschlagenes Öffnen ersetzt weder bisherige Generation noch Bildschirm.
- `closeSession`, `abortSession`, `pollReceived`, `sendInput`, `resetSession` und `getSessionSnapshot` erwarten ein explizites Token und geben die originären typisierten Sitzungsergebnisse ohne Übersetzung oder versteckte Fehlerbehebung zurück. Kein implizites aktives Ziel. Snapshots sind besitzende Kopien. Sitzungsvalidierung und Generationsprüfungen bleiben maßgeblich; siehe [Sitzungskontrakt](../../libs/session/README.de.md).
- Aufrufe müssen vom Aufrufer serialisiert werden; Tokens gelten nur innerhalb der aktuellen Registry-Lebensdauer. Keine asynchronen Ereignisse, Vertrauensfreigaben, Profilpersistenz, Credentials, GUI oder echtes I/O.

Die Anwendungs-API bleibt bewusst klein, statt Fachregeln zu duplizieren. Eine Präsentation ruft benannte Methoden auf und rendert einen nur lesbaren Snapshot; sie erzeugt keine Adapter, verarbeitet keine Protokollbytes und ändert die Engine nicht direkt. Nur der Composition Root wählt Adapter. Das Einspeisen der festen Bytes durch den Memory-Peer des Beispiels gehört zur synthetischen Testumgebung, nicht zur Präsentationsfunktion.

## Build und Tests

Siehe [Phase 0.1](../../docs/PHASE-0.1.de.md) für Root-Build und tatsächlich ausgeführte Testbefehle. Neue CMake-Targets:

- `sasd-ute-application`: Bibliothek ohne Memory-Linkung.
- `ute-application-tests`: unabhängiger Test nur mit Testdouble (CTest `application.contract`).
- `ute-application-memory-tests`: Anwendung-bis-Memory-Integration (CTest `application.memory`).
- `ute-headless`: Headless-Programm (CTest `application.headless`).

Mit verfügbarem CMake ist nach dem Build der Aufruf `./build/headless/app/headless/ute-headless` vorgesehen. Die zweizeilige Ausgabe sind die tatsächlichen Bildschirmdaten des synthetischen Peers:

```text
SASD Universal Terminal Emulator
Headless ASCII prototype
```

Siehe [Verifikation des vierten Schritts](../../docs/PHASE-0.1.de.md#vierter-schritt-p07-anwendungsdienst). Direkter GCC-Build/Test PASS in Debug und Release; CMake-/CTest-Wiederholung in der aktuellen Umgebung BLOCKED. Kein interaktiver Terminalemulator oder VT-/ANSI-Kompatibilitätsnachweis.
