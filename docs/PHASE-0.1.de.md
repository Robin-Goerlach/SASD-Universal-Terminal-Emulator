# Phase 0.1 — erster Headless-Kernschritt

[English](PHASE-0.1.md) | Deutsch | [Roadmap](ROADMAP.de.md)

**18.12.2026 · P02/P03/einfacher P04 · Teilnachweis, keine Releaseabnahme**

Ausgangsstand main: `e6dcdbe2de2d0dd93aec326e7b6cc933b8c935bf`. Der Auftraggeber hat den Headless-Prototyp und nicht erzwungene main-Aktualisierungen freigegeben. Keine spätere Phase, Paketinstallation, externe Abhängigkeit oder Releasefreigabe. P01: Die genauen Revisionen der übergreifenden SASD-Standards sind noch nicht fixiert; ihre relevanten Projektleitplanken gelten weiterhin. Die vollständige P01/P09-Prüfung ist offen.

## Build und Umgebung

Verifiziert in einem isolierten Debian-13.3-Container (trixie), x86-64, mit vorhandenen Distributionswerkzeugen:

- GCC/G++ 14.2.0 (g++-14 14.2.0-19), CMake/CTest 3.31.6 (cmake 3.31.6-2), GNU-Make-Paket 4.4.1-2.
- C++20, Erweiterungen aus; konservative anfängliche CMake-Mindestversion 3.31.6 ist die tatsächlich getestete Version, keine Aussage gegen ältere Versionen.
- Mit ldd beobachtete Standardlaufzeitbibliotheken: libstdc++6 und libgcc-s1 14.2.0-19, libc6 2.41-12+deb13u3 (einschließlich libm und Loader); Linux-vDSO. Keine GUI- oder externe Fachbibliothek gelinkt. Toolchain/Laufzeit sind Systemgrundlagen Klasse B (siehe [Abhängigkeitsevaluation](DEPENDENCY-EVALUATION.de.md)), nicht gebündelt. Vollständige Distributionslizenz-/SBOM-Prüfung offen.
- Keine Downloads, Installationen, Submodule, externen Testframeworks oder eingebundenen Fremdquellen.

Im Repository-Hauptverzeichnis ausführen:

```sh
cmake -S . -B build/headless -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON
cmake --build build/headless
ctest --test-dir build/headless --output-on-failure
./build/headless/libs/terminal-core/ute-core-example
```

Debug ist bei einem Einzelkonfigurationsgenerator Standard. Für Release -DCMAKE_BUILD_TYPE=Release in einem separaten Buildverzeichnis setzen. UTE_BUILD_GUI=ON verweigert absichtlich die Konfiguration, bis ein GUI-Adapter freigegeben ist. BUILD_TESTING=OFF lässt das Testprogramm weg. Das Buildverzeichnis wird ignoriert.

## Öffentlicher Kontrakt / Entscheidungen

- Statisches Target sasd-terminal-core, öffentlicher Header <sasd/terminal/terminal.hpp>; ute-core-example und ute-core-tests hängen nur von dieser Bibliothek ab. Keine Anwendungs-, Transport-, OS- oder GUI-Typen in der Kern-API. Verzeichnis libs/ folgt dem Architekturdokument.
- Terminal::create prüft Dimensionen vor Multiplikation/Allokation und liefert typisierten Fehler oder eindeutigen Besitzer. Standard 80x24, Grenzen 1..512 Spalten und 1..256 Zeilen. Keine Größenänderung; jede Zelle ist ein ASCII-char, anfangs Leerzeichen. Nullbasierte Koordinaten bleiben im Raster.
- feed verarbeitet 0x20..0x7E, CR (Spalte null), LF (Zeile weiter, Spalte bleibt), BS (links, Begrenzung auf null), HT (nächstes Vielfaches von acht, Begrenzung auf letzte Spalte). Sofortiger Umbruch; am unteren Rand scrollt das gesamte Raster und die letzte Zeile wird geleert. Bewusst Prototypverhalten, kein verzögerter DEC-Umbruch.
- Nicht unterstützte Bytes, einschließlich ESC, setzen vor dem Konsum des Bytes einen typisierten Fehlerzustand. Akzeptiertes Präfix bleibt; weitere feeds liefern faulted bis zum expliziten Reset. Aufrufer muss den abgewiesenen Stream verwerfen, nicht dessen Rest erneut einspeisen. Keine lokalen Effekte oder Protokollantworten. Kein Escape-Parser. So stoppt der begrenzte Prototyp kontrolliert, statt Escape-Nutzdaten als gewöhnlichen Text zu interpretieren.
- snapshot liefert eine eigene nur lesbare Kopie oder ein leeres optional bei Allokationsfehler. at liefert eine optionale Zelle, nie eine ungeprüfte Referenz. reset leert Raster, Cursor und Fehlerzustand. Synchrone, vom Aufrufer zu serialisierende API; keine Threads, globalen veränderlichen Zustände oder I/O im Kern.
- Eigenständiger SASD-MIT-Code und selbst erstellte Fixtures ausschließlich aus dem Auftrag und den Repository-Spezifikationen; keine fremde Terminalimplementierung oder Fixtures konsultiert oder übernommen. SPDX-MIT-Header und [Lizenz](../LICENSE). Beispiel gibt nur synthetischen UTE-Text aus.

## Tatsächliche Verifikation

Quelldateien wurden lokal bereitgestellt und gebaut; direkter Git-Zugriff aus dem Ausführungscontainer war durch DNS blockiert. Der GitHub-Connector las den fixierten Ausgangsstand und erzeugte den Kandidaten-Tree. Alle sieben Blob-SHA-1-Kennungen der Code-/Build-/Ignore-Dateien stimmten vor der main-Aktualisierung bytegenau mit den lokal gebauten Dateien überein. Das ist kein vollständiger Checkout oder Remote-CI-Lauf.

| Prüfung | Status |
|---|---|
| Obige Root-Befehle, Debug, CTest core.regression und core.example | PASS (2/2) |
| Separates Debug /tmp/ute-debug, gleiche Optionen plus -DCMAKE_BUILD_TYPE=Debug | PASS (2/2) |
| Separates Release /tmp/ute-release, gleiche Optionen plus -DCMAKE_BUILD_TYPE=Release | PASS (2/2) |
| cmake --build /tmp/ute-debug --target sasd-terminal-core | PASS |
| /tmp/ute-debug/libs/terminal-core/ute-core-example | PASS, Ausgabe UTE |
| BUILD_TESTING=OFF, UTE_BUILD_GUI=OFF (/tmp/ute-no-tests), Konfiguration/Build | PASS |
| UTE_BUILD_GUI=ON (/tmp/ute-gui-denied), Konfiguration | PASS, erwartete Ablehnung |
| ldd des Debug-Beispiels | PASS, nur Standard-Systemlaufzeit |
| Grenzen, Anfangszellen, CR/LF/BS/HT, Umbruch, Scrollen, Reset, Snapshot-Stabilität, alle 256 einzelnen Bytewerte, jeder Zweiteilsplit und byteweiser gültiger Stream, fragmentiertes nicht unterstütztes ESC | PASS innerhalb core.regression |
| Bestehende englische/deutsche Anforderungs-/Test-ID-Mengen | PASS, identische Mengen; vollständige semantische Übersetzungsprüfung offen |
| Vollständiger Checkout-Build, Remote-CI | BLOCKED für direkten Checkout; CI NOT TESTED |
| Sanitizer, Fuzzing, Allokationsfehlerinjektion, Normalnutzerlauf, Performance | NOT TESTED (Container läuft als root; keine Eskalation vorgenommen) |

Dies sind Teilfälle zu UTE-T-25/28/38/39/43/44/46 und dem Headless-Aspekt von T-47, keine vollständige Abnahme dieser IDs. T-01/18/22/29/45 Sitzungs-/Transportnachweis bleibt NOT TESTED. T-48 liegt außerhalb des Umfangs. Keine VT100-/ANSI-/xterm-Kompatibilität, TERM-Ausweisung, GUI, Unicode, Attribute, Scrollregionen, echtes I/O oder Sitzungsimplementierung. Nächster Schritt: P06 begrenzter Memory Transport mit unabhängigen Kontrakttests, danach P07 Anwendungs-/Sitzungslebenszyklus und Generationsprüfung; P05 VT-Semantik und P08 GUI-Evaluation bleiben separat freigabepflichtig. Kein Release oder Phasenwechsel.

## Zweiter Schritt: P06 Speichertransport

[Kontrakt und Grenzen](../libs/transport-memory/README.de.md). Lokaler Debug-/Release-Build mit GCC 14.2.0 und CMake/CTest 3.31.6: jeweils 4/4 PASS. Befehle: cmake -S . -B /tmp/ute-memory-Debug -DCMAKE_BUILD_TYPE=Debug -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON; cmake --build /tmp/ute-memory-Debug; ctest --test-dir /tmp/ute-memory-Debug --output-on-failure; analog mit Release statt Debug. Nächster Schritt: Sitzungsbibliothek und Generationsprüfung. Kein vollständiger P06-Abschluss.

## Dritter Schritt: P06 Sitzungsbibliothek

Ausgangscommit: `a8b411d41cf21fea8876155938d2e8069634b0a1`. Siehe [Sitzungs-API, Lebenszyklus und Grenzen](../libs/session/README.de.md). Eigenständige SASD-MIT-Implementierung; unabhängige synthetische Testdoubles und Fixtures; kein Fremdcode oder neue Abhängigkeit. Das reine Header-Interface-Target `sasd-transport-core` und `sasd-session` sind vom konkreten `sasd-transport-memory`-Target getrennt. Feste 16 Slots und 4096-Byte-Leseschritt; Generationsprüfung vor jedem Slotzugriff, Fehler-/Schlussbildschirm bis zum erfolgreichen erneuten Öffnen erhalten. Fehler brechen ab und geben den Adapter frei, nie erneuter Sendeversuch; Reset nur des verbundenen Bildschirms. Tokens gelten nur innerhalb einer Registry; noch keine asynchronen Ereignisse oder echten Transporte.

Verifiziert in separater x86-64-Debian-13.7-Umgebung als Normalnutzer (UID 1000), GCC/G++ 14.2.0 (14.2.0-19), GNU ar 2.44. In der aktuellen Umgebung fehlen CMake und CTest. Die Versuche `cmake -S . -B /tmp/ute-session-cmake -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON` und `ctest --test-dir /tmp/ute-session-cmake --output-on-failure` scheiterten mit command not found (BLOCKED; keine Installation oder Downloads). Das bestehende CMake-Minimum wurde nicht geändert. Direkter Git-Zugriff durch Zertifikatsprüfung blockiert; TLS-Prüfung wurde nicht abgeschaltet. Textquellen des fixierten Ausgangscommits über den GitHub-Connector gelesen und gegen ihre Git-Blob-IDs geprüft. Kein vollständiger Checkout oder Remote-CI-Lauf.

Tatsächlich ausgeführte direkte Compilerprüfung ab Repository-Wurzel mit `bash /tmp/ute-session-verify.sh Debug` und `bash /tmp/ute-session-verify.sh Release` (temporäres Skript unten; kein neues Projekt-Buildsystem). Statische Archive separat gebaut und gelinkt, der reine Testdouble-Test ohne Memory-Archiv. `-Werror` zusätzlich zu den Compilerwarnungen des Projekts. Beide Konfigurationen ohne Warnungen oder Fehler abgeschlossen.

```bash
#!/bin/bash
set -euo pipefail
mode="$1" # Debug or Release
out="/tmp/ute-session-$mode"
mkdir -p "$out"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
case "$mode" in
 Debug) flags+=(-O0 -g);;
 Release) flags+=(-O3 -DNDEBUG);;
 *) exit 2;;
esac
core_inc=(-Ilibs/terminal-core/include)
transport_inc=(-Ilibs/transport-memory/include)
session_inc=(-Ilibs/session/include)
g++ "${flags[@]}" "${core_inc[@]}" -c libs/terminal-core/src/terminal.cpp -o "$out/core.o"
g++ "${flags[@]}" "${transport_inc[@]}" -c libs/transport-memory/src/memory.cpp -o "$out/memory.o"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" -c libs/session/src/sessions.cpp -o "$out/session.o"
ar rcs "$out/libcore.a" "$out/core.o"
ar rcs "$out/libmemory.a" "$out/memory.o"
ar rcs "$out/libsession.a" "$out/session.o"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/tests/terminal_test.cpp "$out/libcore.a" -o "$out/core-test"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/examples/main.cpp "$out/libcore.a" -o "$out/core-example"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/tests/memory_test.cpp "$out/libmemory.a" -o "$out/memory-test"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/examples/main.cpp "$out/libmemory.a" -o "$out/memory-example"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_test.cpp "$out/libsession.a" "$out/libcore.a" -o "$out/session-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_memory_test.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-memory-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/examples/main.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-example"
for name in core-test core-example memory-test memory-example session-test session-memory-test session-example; do
 "$out/$name"
 echo "$mode $name PASS"
done

```

| Prüfung | Status |
|---|---|
| Debug direkte Kompilierung/Linkung und Ausführung von core-test, core-example, memory-test, memory-example, session-test, session-memory-test, session-example | PASS (7/7) |
| Release dieselben sieben Programme | PASS (7/7) |
| Reiner Sitzungs-Kontrakttest: ungültige Dimension/ID/Transport, 16 Slots, doppeltes Öffnen/Schließen, alle veralteten Tokenoperationen, Reset, Snapshot, Fehler und Abbruch, Bereinigungsfehler, gemeldete Anzahlgrenzen, Teilschreiben und Kapazitätsfehler, Destruktion | PASS |
| Memory-Integration: verschränktes RX/TX, unabhängige Bildschirme/Eingaben, leere und begrenzte Lesevorgänge, Parserfehler und akzeptierter Präfix, Isolation fehlerhafter Slots, frische Generation, kein veraltetes Lesen/Schreiben, Reset verwirft ausstehendes RX nicht, TX-Kapazitätsfehler | PASS |
| `nm -C /tmp/ute-session-Release/libsession.a` gefiltert nach Memory/Qt/QWidget (keine Treffer); `ldd /tmp/ute-session-Release/session-test` (nur Standard-Systemlaufzeit) | PASS (direkter Link-/Quellnachweis) |
| Bestehende englische/deutsche explizite Anforderungs-/Test-ID-Mengen und aktualisierte Dokumentlinks/-anker | PASS (identische Mengen; vollständige semantische Prüfung offen) |
| Root-CMake-Konfiguration, CTest-Registrierung/-Ausführung, separate CMake-Targets und GUI-/Testoptionsverhalten für diesen Schritt | BLOCKED (CMake/CTest fehlen) |
| Vollständiger Checkout-Build, Remote-CI | BLOCKED für direkten Checkout; CI NOT TESTED |
| Laufzeitinjektion der Generationserschöpfung, Allokationsfehlerinjektion, Sanitizer, Fuzzing, echte parallele/asynchrone Ereignisverarbeitung, Performance, andere Plattformen | NOT TESTED |

Dies sind Teilfälle zu UTE-T-01/18/22/25/28/29/39/43/44/46 und Headless-Grenznachweis zu T-45/47. Keine vollständige P06-Abnahme: CMake-/CTest-Wiederholungsprüfung offen; keine Policy, asynchronen Callbacks, echten Transporte, VT-/ANSI-/xterm-Kompatibilität oder GUI. P07 als nächstes: dünner Headless-Anwendungsdienst und durchgängiger Anwendungsfalltest; bestehenden synchronen Sitzungskontrakt beibehalten, keine späteren Phasen implementieren. P01/P09 und exakte Revisionen der übergeordneten Standards weiter offen.

## Vierter Schritt: P07 Anwendungsdienst

Ausgangscommit: `3d2c86cc53d709a741a5cfbf756f7e9ecf7c2155`. Siehe [Anwendungs-API und Beispiel](../app/application/README.de.md). Eigenständiger SASD-MIT-Code und unabhängig erstellte synthetische Fixtures; kein Fremdcode/keine neue Abhängigkeit. Die Anwendung besitzt die Registry und erhält vom Composition Root eine vertrauenswürdige Factory-Referenz. Die nicht allokierende Geometrie-/Slotvorprüfung wird mit dem maßgeblichen Erzeugungspfad von Kern/Sitzung geteilt. Ungültige Anfragen rufen die Factory nicht auf. Die Anwendung delegiert bestehenden Lebenszyklus, Generationsprüfung und Byteverarbeitung ohne Regelduplikation; der Headless-Renderer liest nur einen Snapshot. Alle echten Transporte, Policy/Persistenz, GUI, VT-/ANSI-Kompatibilität sowie parallele/asynchrone Aufrufe bleiben außerhalb dieses Schritts.

Umgebung: Debian 13.7 x86-64, UID 1000, G++ 14.2.0 (14.2.0-19), GNU ar 2.44. Die vorhandenen Textdateien stimmten mit sämtlichen Text-Blobs des fixierten Parent-Trees überein, keine verschachtelten Agentenanweisungen; kein vollständiger Git-Checkout. CMake und CTest fehlen weiterhin: `cmake -S . -B /tmp/ute-app-cmake -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON` und `ctest --test-dir /tmp/ute-app-cmake --output-on-failure` lieferten jeweils command not found. Keine Paketinstallation, Downloads oder Änderung des CMake-Minimums. Erste Kompilierung des neuen Tests vor Implementierung wie erwartet fehlgeschlagen (Anwendungsheader fehlte); danach lief die gesamte Testsuite in beiden Konfigurationen erfolgreich durch.

Tatsächliche Befehle: `bash /tmp/ute-app-verify.sh Debug` und `bash /tmp/ute-app-verify.sh Release` ab Repository-Wurzel mit dem temporären Skript unten (kein Projekt-Buildsystem). Alle Quellen mit Warnungen als Fehler kompiliert, vier statische Archive gebaut, Anwendungs-Kontrakttest ohne Memory gelinkt, alle Tests/Beispiele ausgeführt und die beiden Inhaltszeilen der Demoausgabe verglichen (Shell-Befehlssubstitution entfernt den abschließenden Zeilenumbruch).

```bash
#!/bin/bash
set -euo pipefail
mode="$1" # Debug or Release
out="/tmp/ute-app-$mode"
mkdir -p "$out"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
case "$mode" in
 Debug) flags+=(-O0 -g);;
 Release) flags+=(-O3 -DNDEBUG);;
 *) exit 2;;
esac
core_inc=(-Ilibs/terminal-core/include)
transport_inc=(-Ilibs/transport-memory/include)
session_inc=(-Ilibs/session/include)
g++ "${flags[@]}" "${core_inc[@]}" -c libs/terminal-core/src/terminal.cpp -o "$out/core.o"
g++ "${flags[@]}" "${transport_inc[@]}" -c libs/transport-memory/src/memory.cpp -o "$out/memory.o"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" -c libs/session/src/sessions.cpp -o "$out/session.o"
ar rcs "$out/libcore.a" "$out/core.o"
ar rcs "$out/libmemory.a" "$out/memory.o"
ar rcs "$out/libsession.a" "$out/session.o"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/tests/terminal_test.cpp "$out/libcore.a" -o "$out/core-test"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/examples/main.cpp "$out/libcore.a" -o "$out/core-example"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/tests/memory_test.cpp "$out/libmemory.a" -o "$out/memory-test"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/examples/main.cpp "$out/libmemory.a" -o "$out/memory-example"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_test.cpp "$out/libsession.a" "$out/libcore.a" -o "$out/session-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_memory_test.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-memory-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/examples/main.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-example"
app_inc=(-Iapp/application/include)
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" -c app/application/src/session_application.cpp -o "$out/application.o"
ar rcs "$out/libapplication.a" "$out/application.o"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" app/application/tests/application_test.cpp "$out/libapplication.a" "$out/libsession.a" "$out/libcore.a" -o "$out/application-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" app/application/tests/application_memory_test.cpp "$out/libapplication.a" "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/application-memory-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" app/headless/main.cpp "$out/libapplication.a" "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/ute-headless"
for name in core-test core-example memory-test memory-example session-test session-memory-test session-example application-test application-memory-test ute-headless; do
 "$out/$name"
 echo "$mode $name PASS"
done
expected=$'SASD Universal Terminal Emulator\nHeadless ASCII prototype'
actual=$("$out/ute-headless")
[[ "$actual" == "$expected" ]]
echo "$mode headless output PASS"

```

| Prüfung | Status |
|---|---|
| Debug direkte Kompilierung/Linkung/Ausführung aller zehn Programme, einschließlich aller sieben bisherigen Programme | PASS (10/10) |
| Release dieselben zehn Programme | PASS (10/10) |
| Kern-/Sitzungsvorprüfung: exakte Grenzen, ungültige/überlaufgroße Dimensionen, keine Reservierung, closed-/connected-Prüfungen | PASS |
| Anwendungs-Kontrakttest: ungültige Anfrage vor Factory (null Aufrufe), Factory nicht verfügbar/Allokationsfehler/widersprüchliche Ergebnisse, nicht inaktiver Adapter, fehlgeschlagenes Öffnen, doppelter Lebenszyklus, veraltete Tokens, korrektes Ziel, Reset und Snapshot | PASS |
| Anwendungs-Memory-Integration: zwei unabhängige Sitzungen, fragmentierter Empfang, TX-Zuordnung/kein lokales Echo, Parserfehlerpräfix, veraltete Generation und neuer Bildschirm, unveränderlicher Snapshot | PASS |
| Exit des Headless-Beispiels und Vergleich der zwei Inhaltszeilen, Debug und Release | PASS |
| `nm -C /tmp/ute-app-Release/libapplication.a` gefiltert nach Memory/Qt/QWidget (keine Treffer); `ldd` von application-test und ute-headless (nur Standardlaufzeit) | PASS (direkter Link-/Quellnachweis) |
| Englisch/deutsche explizite Anforderungs-/Test-ID-Mengen, aktualisierte lokale Links und Anker | PASS (identische Mengen; vollständige semantische Prüfung offen) |
| Root-CMake-Konfiguration, tatsächliche CTest-Registrierung/-Ausführung, separate CMake-Targets und GUI-/Testoptionen | BLOCKED |
| Vollständiger Checkout-Build, Remote-CI, Allokationsfehlerinjektion, Sanitizer, Fuzzing, echte parallele/asynchrone Verarbeitung, Performance, andere Plattformen | NOT TESTED |

Teilnachweis für UTE-T-01/18/22/25/28/29/39/43/44/45/46 und den Headless-Aspekt von T-47. Der vertikale ASCII-/Memory-Prototyp läuft nun über die öffentliche Anwendungs-API bis zum besitzenden Bildschirm-Snapshot. Keine vollständige Phasenabnahme: CMake-/CTest-Wiederholungsprüfung und P01-/P09-Nachweisprüfung offen; nur synchrone Memory-/Testdouble-Komposition, keine GUI/VT oder echtes I/O. P05 und P08 haben eigene Umfangsgates; kein Release oder Phasenwechsel. Nächster Schritt: tatsächliche CMake-/CTest-Verifikation in einer bereits freigegebenen Umgebung nachholen, danach verbleibende Phase-0.1-Gates prüfen, bevor eine Funktionserweiterung vorgeschlagen wird.
