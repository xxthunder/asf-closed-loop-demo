# [DEMO-007] ✅ DONE - Das Gate wird rot, wenn ein Selbsttest fehlschlägt

**Status**: Done (2026-12-22)
**Priority**: High
**Component**: `build.sh`, `build.ps1`, `.github/workflows/ci.yml`

**Summary**:
Als Autor möchte ich, dass `./build.sh --selftests` mit einem Fehlercode endet, wenn ein Test
fehlschlägt, damit das Gate an seinem Exit-Code rot wird.

**Description**:
`run_selftests` in `build.sh` ruft pytest mit `|| true` auf. Das Gate
(`./build.sh --selftests --marker gate_develop_pr`) endet deshalb auch bei fehlgeschlagenen Tests
mit 0. Die CI fängt den Fehler erst im Schritt „Test Results (Linux)“ ab: Er liest die
junit-Datei und schlägt mit `fail_on_failure` fehl. Lokal sieht man den Fehler nur in der Ausgabe
oder in `test/output/test-report.xml`. Die Loop für DEMO-006 hat das gefunden und die junit-Datei
nach jedem Gate-Lauf gelesen.

Der Kommentar an `|| true` sagt, warum: Die CI wertet den JUnit-Bericht aus
(`mikepenz/action-junit-report` mit `fail_on_failure`). Die Loop von DEMO-004b hat denselben Fehler
unabhängig gefunden: Ein absichtlich roter Report-Test, und `build.sh` endete trotzdem mit 0.
Ihr Item DEMO-010 ist hierin aufgegangen.

Ob `build.ps1` dasselbe tut, ist nicht geprüft.

Am 2026-12-01 auch in avengineers/SPLed `develop` gesehen, das dasselbe `build.sh` hat: Ein
Selbsttest schlug fehl, und `./build.sh --selftests` endete trotzdem mit „Script completed
successfully.“ und Exit 0. Der Lauf von DEMO-002 am selben Tag (Pull Request 12) las das
Urteil deshalb aus `test/output/test-report.xml`.

**Scope Decisions**:
- **Die Skripte melden, die Pipeline entscheidet** (Entscheidung des Autors, 2026-12-22):
  `build.sh --selftests` und `build.ps1 -selftests` geben den Exit-Code von pytest unverändert
  zurück. Ob eine Pipeline nach fehlgeschlagenen Tests weiterläuft und das Urteil aus den
  junit-Dateien liest, legt die Pipeline fest, nicht das Skript. `build.ps1` verwirft den
  Exit-Code heute ebenfalls (`-StopAtError $false`).
- **Keine Tests ausgewählt ist rot** (Entscheidung des Autors, 2026-12-22): Wählen Marker oder
  Filter keinen Test aus, endet pytest mit 5, und das Skript auch. Die CI verlangt mit
  `require_tests` schon heute Tests im Bericht.
- **`ci.yml` bleibt unverändert** (Entscheidung des Autors, 2026-12-22): Der Schritt „Deploy Test
  Results“ läuft mit `if: always()` auch nach einem roten Testschritt. „Deploy Artifacts“ wird
  bei einem roten Lauf schon heute übersprungen.
- **Nachweis** (Entscheidung des Autors, 2026-12-22): Ein bleibender Selbsttest prüft den
  Exit-Code von `build.sh` für einen roten und einen grünen Lauf. `build.ps1` läuft weder im Gate
  noch in der CI; der Autor prüft es vor dem Merge einmal unter Windows mit einem roten Test.

**Acceptance Criteria**:
- [x] `./build.sh --selftests` endet mit einem Code ungleich 0, wenn ein Test fehlschlägt oder
  einen Fehler hat, und mit 0, wenn alle bestehen.
- [x] `build.ps1 -selftests` verhält sich gleich.
- [x] Die CI lädt die Testergebnisse auch dann hoch, wenn die Tests fehlschlagen.
- [x] Ein absichtlich roter Test macht das Gate rot.

**Related**: DEMO-004
