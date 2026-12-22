---
status: Open
priority: Medium
component: "in avengineers/SPLed: `build.sh`, `build.ps1`, `test/`, `conf.py`, `CMakeLists.txt`, `doc/`, `AGENTS.md`"
related: [DEMO-004a, DEMO-004b, DEMO-004c, DEMO-006, DEMO-007]
---

# [DEMO-013] Die Berichtsprüfungen und das Architekturdiagramm der Demo kommen nach SPLed

## Summary

Als Entwickler von SPLed möchte ich die Berichtsprüfungen und das Architekturdiagramm aus der
Demo in [avengineers/SPLed](https://github.com/avengineers/SPLed) haben, damit dort ein Pull
Request rot wird, wenn der Bericht schlechter wird, und das Diagramm zum Code passt.

## Description

Die Demo ist aus SPLed entstanden und hat seitdem eigene Verbesserungen bekommen. SPLed hat sich
parallel weiterentwickelt. Verglichen am 2026-12-17: `develop` der Demo (f4c8a7e) gegen
`develop` von SPLed (6f5b035). Geprüft sind Diff, Dateien und das Log des
[CI-Laufs vom 2026-12-16](https://github.com/avengineers/SPLed/actions/runs/49730977569).
Gebaut wurde für den Vergleich nichts.

Nachgeführt am 2026-12-22: `develop` der Demo (857c2c6, mit DEMO-007) gegen `develop` von SPLed
([dbce221](https://github.com/avengineers/SPLed/commit/dbce221)), mit dem Log des
[CI-Laufs vom 2026-12-22](https://github.com/avengineers/SPLed/actions/runs/51002853550). Der eine
neue Commit in SPLed deklariert den Integrationstest als spl-core-Integration und baut die
Ergebnisseiten um. Er schließt keine der Lücken.

Das fehlt in SPLed:

| Aus der Demo | Stand in SPLed | Übertragung |
|---|---|---|
| Exit-Code der Selbsttests (DEMO-007) | `build.sh` und `build.ps1` verwerfen den Exit-Code von pytest. Ein roter Test endet lokal mit 0. | Code übernehmen, Test anpassen |
| Coverage-Basiswerte (DEMO-004c) | Keine Prüfung. `variant-coverage.json` wird nur archiviert. | Code übernehmen, Basiswerte neu messen |
| Null Sphinx-Warnungen (DEMO-004b) | Keine Prüfung. Alle 7 Warnungen, die die Demo behoben hat, stehen noch im CI-Log, dazu eine neue. | Anpassen |
| Test auf Traceability-Verstöße (DEMO-004a) | Die Regeln gibt es inzwischen, in `conf.py`. Rot wird nur ein Befund an einem Integrationstest. | Nur den Test, nicht das Schema |
| Mermaid-Diagramm (DEMO-006) | Das SVG zeigt weder AutoOff noch KeyboardInterface. `auto_off` ist in Sleep und IDEA/Sloemada enthalten. | Neu schreiben |
| `/.worktrees/` in `.gitignore` | Fehlt. | Übernehmen |

Kein Commit lässt sich unverändert übernehmen. SPLed hat `auto_off`, baut gegen ein neueres
spl-core, prüft auch Windows und den Dev-Container in der CI und verbietet Jinja in den
Dokumenten.

## Acceptance criteria

- [ ] In SPLed enden `./build.sh --selftests` und `build.ps1 -selftests` mit dem Exit-Code von
  pytest. Ein bleibender Selbsttest prüft das für `build.sh` mit einem roten und einem grünen Lauf.
- [ ] In SPLed schlägt `test_reports` einer Variante fehl, wenn Lines, Functions, Branches oder
  Conditions unter ihren Basiswert fallen. Die Basiswerte sind für Linux und Windows am Stand von
  SPLed gemessen.
- [ ] In SPLed schlägt `test_reports` einer Variante fehl, wenn eine Sphinx-Warnung dazukommt.
  Befunde der Traceability-Regeln mit `severity: warning` zählen nicht.
- [ ] Die 8 bekannten Warnungen sind in SPLed behoben.
- [ ] `doc/cross-platform-alignment-proposal.md` und `doc/customer_requirements/index.md` sind in
  SPLed gelöscht; nichts verweist mehr auf sie.
- [ ] In SPLed schlägt ein Test je Variante fehl, wenn der Bericht einen Traceability-Befund mit
  Severity `violation` enthält. Befunde mit `warning` machen ihn nicht rot.
- [ ] Die Architekturseite von SPLed zeigt ein Mermaid-Diagramm statt des SVG. Es enthält je
  Variante ihre Produktkomponenten, auch AutoOff, und die Aufrufe aus dem Code.
- [ ] `spled.drawio` und die daraus exportierten SVGs sind in SPLed entfernt.
- [ ] `.gitignore` von SPLed enthält `/.worktrees/`.
- [ ] `AGENTS.md` von SPLed beschreibt die neuen Prüfungen und widerspricht ihnen nirgends.
- [ ] Je eine absichtlich gesenkte Coverage, eine neue Warnung und ein gebrochener Link machen
  den zugehörigen Test rot.
- [ ] Die CI von SPLed ist auf Windows, Linux und im Dev-Container grün.

## Scope decisions

- 2026-12-17 (Entscheidung des Autors): Ein Traceability-Verstoß macht in SPLed einen Test rot.
  Der Build selbst bleibt grün. `AGENTS.md` von SPLed sagt heute „Findings never fail the
  build.“; der Satz wird um den Test ergänzt. Der Pull Request weist die Maintainer von SPLed
  auf diese Änderung hin.
- 2026-12-17 (Entscheidung des Autors): SPLed löscht `doc/cross-platform-alignment-proposal.md` und
  `doc/customer_requirements/index.md`, wie die Demo. Der Verweis auf das Proposal in
  `doc/devcontainer-and-bootstrap-design.md` fällt weg.
- 2026-12-18 (Entscheidung des Autors): Die Traceability-Regeln von SPLed bleiben in
  `needs_schema_definitions` in `conf.py`. `needs_schema.json` der Demo wird nicht übertragen,
  und die Regeln ziehen auch nicht nach `ubproject.toml` um. Ein zweites Schema hielte dieselben
  Regeln doppelt. Ein Umzug nach `ubproject.toml` lohnt sich erst, wenn geprüft ist, dass ubCode
  die Regeln im Editor auswertet.
- 2026-12-22 (Entscheidung des Autors): Der Exit-Code der Selbsttests aus DEMO-007 kommt auch nach
  SPLed, als erster und eigener Pull Request. Ohne ihn endet ein lokaler Lauf trotz einer roten
  Berichtsprüfung mit 0.

Vorschläge aus dem Vergleich, vom Autor noch nicht bestätigt:

- **Nicht übertragen**, weil es nur die Demo betrifft: `docs/backlog/`, `.github/CODEOWNERS`,
  der Hinweis in `README.md`, die auf Linux gekürzte CI und das entfernte `auto_off`.
- **`scripts/gate` nicht übertragen**: Das Skript ruft nur `build.sh --install` und
  `build.sh --selftests` auf. Die beiden Gate-Tests in `test/test_selftest_exit_code.py` bleiben
  damit nur in der Demo.
- **Abhängigkeiten nicht übertragen**: SPLed ist bei spl-core weiter als die Demo.

## Technical notes

- **Exit-Code**: Vorlage ist
  [ac1b88f](https://github.com/xxthunder/asf-closed-loop-demo/commit/ac1b88f). Die Testdatei
  kopiert in ihrer Fixture `scripts/gate`; das entfällt in SPLed. Die CI von SPLed liest die
  junit-Dateien in allen drei Jobs mit `if: always()`, also auch nach einem roten Testschritt.
  `build.ps1` hat keinen automatischen Test; die CI von SPLed führt es unter Windows aus.
- **Coverage**: `test/coverage_baseline.py` und `test/test_coverage_baseline.py` übernehmen. Die
  Werte in `coverage_baseline.json` gelten in SPLed nicht: `auto_off`, eine neuere gcovr-Version
  und die Integration in Disco können die Messung ändern.
- **Warnungen**: SPLed druckt die Befunde der Regeln `spec-is-tested` und `spec-is-implemented`
  als Sphinx-Warnungen (`sn_schema_warning`), 459 in beiden genannten CI-Läufen über alle Jobs. Der Test
  der Demo verlangt eine leere Datei und wäre damit sofort rot.
- **Die 8 Warnungen**: vier Dokumente ohne Toctree, zweimal der Lexer `jsonc`, einmal die
  DOORS-Keys `configuration`, `origin`, `priority` und `reqif_uuid`. Die Lösung der Demo steht
  in `conf.py` (`exclude_patterns`, `DOORS_FIELDS`). Neu seit dbce221: In den vier Varianten ohne
  Integration findet der Glob `test_*_index` in `doc/integrations/index.md` keine Seite. Dafür hat
  die Demo keine Lösung. `AGENTS.md` von SPLed beschreibt das leere Kapitel als gewollt.
- **Weitere Warnungen in einem Disco-Bau**: 15 erzeugte Berichtsseiten ohne Toctree. Sie stammen
  vermutlich aus `test_docs`, das nach `test_reports` im selben Build-Verzeichnis läuft; nicht
  geprüft. `test_reports` wäre dann nicht betroffen.
- **Traceability**: `test/traceability.py` gibt alle Befunde zurück und muss nach Severity
  filtern. In beiden genannten CI-Läufen gibt es keinen Befund mit `violation`. Seit dbce221 gibt
  es dafür vier Regeln, neu ist `integration-test-verifies-requirement`. `test/report_checks.py`
  macht `test_reports` schon rot, wenn ein Integrationstest einen Befund hat; der neue Test prüft
  alle Needs.
- **Diagramm**: Die Vorlage der Demo besteht aus Jinja, und `test_documents_without_jinja.py`
  verbietet Jinja in SPLed. `{if}`-Blöcke schalten nur ganze Blöcke, nicht Teile eines Diagramms.
  Die Prüfung in `test/architecture_diagram.py` liest das fertige HTML; sie braucht die Aufrufe
  von `auto_off` und der geänderten Komponenten.
- **Überschneidung**: [PR 122](https://github.com/avengineers/SPLed/pull/122) (Entwurf) baut
  `build.sh`, `build.ps1` und die CI um.
  [PR 144](https://github.com/avengineers/SPLed/pull/144) ändert `conf.py`, `AGENTS.md`,
  `test/Sleep/test_Sleep.py`, `doc/results/index.md` und die CI.

## Open questions

- Wie entsteht das Diagramm ohne Jinja: ein `{if}`-Block je Variante oder ein vom Build erzeugtes
  Diagramm?
