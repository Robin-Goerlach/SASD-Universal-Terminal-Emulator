# Speichertransport

[English](README.md) | Deutsch

Eigenständige SASD-MIT-Bibliothek ohne externe Abhängigkeiten. Target: sasd-transport-memory. Öffentliche Transport-Schnittstelle und Memory-Implementierung. Siehe examples/main.cpp und tests/memory_test.cpp.

Vom Aufrufer serialisierter, einmaliger Lebenszyklus idle → open → closed oder failed → closed. Schließen nach Abschluss idempotent; Abbruch verwirft ausstehende RX/TX-Daten, kein Replay oder erneutes Öffnen. inject liefert RX; read entnimmt RX; write puffert TX; capture entnimmt TX. Leere Lesevorgänge erfolgreich mit Anzahl null. Je Puffer 4 MiB logische Nutzdatengrenze; Schreibvorgänge vollständig oder typisierter Kapazitäts-/Allokationsfehler. Vektor-Allokationskapazität kann logische Größe überschreiten; Leeren ist kein sicheres Löschen. Keine Threads, Parser, echtes I/O oder Sitzungs-IDs.

Build ab Hauptverzeichnis mit CMake und CTest wie in [Phase 0.1](../../docs/PHASE-0.1.de.md). Debug und Release: jeweils 4/4 CTest-Tests lokal bestanden, einschließlich bestehender Kerntests. Direkter Checkout durch DNS blockiert; Remote-CI, Sanitizer, Allokationsfehlerinjektion und Sitzungsintegration NOT TESTED. Teilnachweis für UTE-T-28/39/43/44/46 und Transportaspekte von T-01/22; keine vollständige Abnahme.

Sitzungsschritt: Das reine Header-Interface-Target `sasd-transport-core` teilt dieses Include-Verzeichnis. `sasd-transport-memory` implementiert es; `sasd-session` linkt nur den Kontrakt. Der neue [Sitzungsintegrationsnachweis](../../docs/PHASE-0.1.de.md#dritter-schritt-p06-sitzungsbibliothek) ersetzt für diese begrenzten Teilfälle den früheren Sitzungsintegrationsstatus NOT TESTED.
