# BloodBridge Project Documentation

This folder contains the complete university project report and editable UML sources for the inspected BloodBridge C++17/wxWidgets project.

## Contents

- `BloodBridge_Project_Report.docx` — complete Microsoft Word report.
- `uml/*.mmd` — editable Mermaid sources for the six UML diagrams.
- `uml/rendered/*.png` — rendered diagram images embedded in the report.

## UML sources

- `use_case.mmd`
- `class_diagram.mmd`
- `activity_dispatch.mmd`
- `sequence_request.mmd`
- `component_diagram.mmd`
- `deployment_diagram.mmd`

The Mermaid files can be rendered with Mermaid Live Editor, Mermaid CLI, or a compatible Markdown editor.

Example Mermaid CLI command:

```bash
mmdc -i uml/use_case.mmd -o uml/rendered/use_case.png
```

## Report update

Open `BloodBridge_Project_Report.docx` in Microsoft Word and use **Update Table** for the automatic table of contents field. Replace the screenshot placeholders with actual application screenshots only when those screenshots are available.

The report uses:

- Times New Roman
- 12 pt body text
- 16 pt main headings
- 14 pt subheadings
- 1.5 line spacing
- justified body paragraphs
- automatic footer page numbering

## Source accuracy

The report was generated from the inspected source code. Test claims are limited to evidence verified during report generation:

- `test_manager.cpp` was executed and passed.
- The application build completed successfully.
- Runtime smoke launch started without a startup crash.
- `test_ds.cpp`, `test_storage.cpp`, and `benchmark.cpp` are documented as implemented source tests that were not executed for this report.
