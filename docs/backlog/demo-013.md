---
status: Open
priority: Medium
component: "in avengineers/SPLed: `test/`, `conf.py`, `CMakeLists.txt`, `doc/`, `AGENTS.md`"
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

Das fehlt in SPLed:

| Aus der Demo | Stand in SPLed | Übertragung |
|---|---|---|
| Coverage-Basiswerte (DEMO-004c) | Keine Prüfung. `variant-coverage.json` wird nur archiviert. | Code übernehmen, Basiswerte neu messen |
| Null Sphinx-Warnungen (DEMO-004b) | Keine Prüfung. Alle 7 Warnungen, die die Demo behoben hat, stehen noch im CI-Log. | Anpassen |
| Test auf Traceability-Verstöße (DEMO-004a) | Die Regeln gibt es inzwischen, in `conf.py`. Ein Verstoß macht aber nichts rot. | Nur den Test, nicht das Schema |
| Mermaid-Diagramm (DEMO-006) | Das SVG zeigt weder AutoOff noch KeyboardInterface. `auto_off` ist in Sleep und IDEA/Sloemada enthalten. | Neu schreiben |
| `/.worktrees/` in `.gitignore` | Fehlt. | Übernehmen |

Kein Commit lässt sich unverändert übernehmen. SPLed hat `auto_off`, baut gegen ein neueres
spl-core, prüft auch Windows und den Dev-Container in der CI und verbietet Jinja in den
Dokumenten.

## Acceptance criteria

- [ ] In SPLed schlägt `test_reports` einer Variante fehl, wenn Lines, Functions, Branches oder
  Conditions unter ihren Basiswert fallen. Die Basiswerte sind für Linux und Windows am Stand von
  SPLed gemessen.
- [ ] In SPLed schlägt `test_reports` einer Variante fehl, wenn eine Sphinx-Warnung dazukommt.
  Befunde der Traceability-Regeln mit `severity: warning` zählen nicht.
- [ ] Die 7 bekannten Warnungen sind in SPLed behoben.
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

Vorschläge aus dem Vergleich, vom Autor noch nicht bestätigt:

- **Nicht übertragen**, weil es nur die Demo betrifft: `docs/backlog/`, `.github/CODEOWNERS`,
  der Hinweis in `README.md`, die auf Linux gekürzte CI und das entfernte `auto_off`.
- **`scripts/gate` nicht übertragen**: Das Skript endet auch bei roten Tests mit 0, solange
  `build.sh` ihr Ergebnis verschluckt. Das ist DEMO-007 und betrifft auch SPLed.
- **Abhängigkeiten nicht übertragen**: SPLed ist bei spl-core weiter als die Demo.

## Technical notes

- **Coverage**: `test/coverage_baseline.py` und `test/test_coverage_baseline.py` übernehmen. Die
  Werte in `coverage_baseline.json` gelten in SPLed nicht: `auto_off` und eine neuere
  gcovr-Version können die Messung ändern.
- **Warnungen**: SPLed druckt die Befunde der Regeln `spec-is-tested` und `spec-is-implemented`
  als Sphinx-Warnungen (`sn_schema_warning`), 459 im genannten CI-Lauf über alle Jobs. Der Test
  der Demo verlangt eine leere Datei und wäre damit sofort rot.
- **Die 7 Warnungen**: vier Dokumente ohne Toctree, zweimal der Lexer `jsonc`, einmal die
  DOORS-Keys `configuration`, `origin`, `priority` und `reqif_uuid`. Die Lösung der Demo steht
  in `conf.py` (`exclude_patterns`, `DOORS_FIELDS`).
- **Traceability**: `test/traceability.py` gibt alle Befunde zurück und muss nach Severity
  filtern. Im genannten CI-Lauf gibt es keinen Befund mit `violation`.
- **Diagramm**: Die Vorlage der Demo besteht aus Jinja, und `test_documents_without_jinja.py`
  verbietet Jinja in SPLed. `{if}`-Blöcke schalten nur ganze Blöcke, nicht Teile eines Diagramms.
  Die Prüfung in `test/architecture_diagram.py` liest das fertige HTML; sie braucht die Aufrufe
  von `auto_off` und der geänderten Komponenten.
- **Überschneidung**: [PR 122](https://github.com/avengineers/SPLed/pull/122) (Entwurf) baut
  `build.sh`, `build.ps1` und die CI um.
  [PR 144](https://github.com/avengineers/SPLed/pull/144) ändert `conf.py`, `AGENTS.md` und
  `test/Sleep/test_Sleep.py`.

## Open questions

- Wie entsteht das Diagramm ohne Jinja: ein `{if}`-Block je Variante oder ein vom Build erzeugtes
  Diagramm?
