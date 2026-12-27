# Documentation / Documentação / Documentación

- [English](EN/README.md)
- [Português](PT/README.md)
- [Español](ES/README.md)

This directory contains the maintained multilingual technical documentation for
`arduino-uno-cooperative`.

Esta pasta contém a documentação técnica multilíngue mantida do
`arduino-uno-cooperative`.

Esta carpeta contiene la documentación técnica multilingüe mantenida de
`arduino-uno-cooperative`.

## Language governance

- **English (EN)** is the canonical narrative language.
- **Portuguese (PT-BR)** and **Spanish (ES)** are maintained translations.
- The root `README.md` is in English; `README.pt-BR.md` and `README.es.md` are its
  maintained translations, with the same sections and structure.
- Technical configuration facts remain canonical under `config/`; the
  documentation explains them but does not become a competing configuration
  source.
- `report/` is a dated snapshot, updated only by explicit revisions, and is
  outside the live documentation parity contract.

The machine-readable contract is [`metadata.json`](metadata.json).

## Semantic parity

Each maintained document begins with:

```text
<!-- doc-id: ... -->
<!-- language: EN, PT or ES -->
<!-- content-revision: ... -->
```

Semantic sections are identified independently of translated headings:

```text
<!-- section: registration-order -->
## Registration order
```

and:

```text
<!-- section: registration-order -->
## Ordem de registro
```

This means headings and prose may be natural in each language while all
versions still expose the same required concepts.

For each `doc-id`, `docs/metadata.json` defines:

- the current shared `content_revision`;
- the path of each maintained language;
- the required semantic-section sequence.

A change that materially changes one document must update the corresponding
translations and advance the shared revision together.

## Current document set

| doc-id | EN | PT | ES |
|---|---|---|---|
| `project-overview` | `EN/README.md` | `PT/README.md` | `ES/README.md` |
| `architecture` | `EN/architecture.md` | `PT/architecture.md` | `ES/architecture.md` |
| `displays` | `EN/displays.md` | `PT/displays.md` | `ES/displays.md` |
| `pinout` | `EN/pinout.md` | `PT/pinout.md` | `ES/pinout.md` |
| `scheduler` | `EN/scheduler.md` | `PT/scheduler.md` | `ES/scheduler.md` |
| `technical-specification` | `EN/technical-specification.md` | `PT/technical-specification.md` | `ES/technical-specification.md` |
| `validation-checklist` | `EN/validation-checklist.md` | `PT/validation-checklist.md` | `ES/validation-checklist.md` |

## Validation

Run:

```text
python tools/validate_repository.py
```

The repository validator rejects:

- a missing registered document;
- an incorrect `doc-id` or language marker;
- revision drift between languages;
- a missing, extra, duplicated or reordered required semantic section;
- a section whose number of headings, list items, checklist items, table rows or
  code lines differs from the canonical English document;
- a description of the CI workflow that does not state that it is manual only;
- a metadata path that does not cover every maintained language.

## Generated technical regions

Frequently repeated configuration facts are generated, not maintained by hand.
Generated regions use:

```text
<!-- BEGIN GENERATED: region-name -->
...
<!-- END GENERATED: region-name -->
```

They are rendered from `config/hardware.json`, `config/runtime.json`,
`config/avr.json` and `config/toolchain.json` by
`tools/generate_docs.py`.

Current generated owners include:

- project baseline hardware/task/library summary;
- canonical pin map;
- display wiring, geometry and refresh summary;
- scheduler capacity/time-domain/registration-order summary;
- technical-spec task periods, blink intervals and runtime/SRAM/UART summary.

The surrounding prose remains manually maintained because it explains design
intent, tradeoffs, limitations and acceptance semantics rather than duplicating
configuration values.

After changing `config/`, run:

```text
python tools/generate_docs.py --write
python tools/validate_repository.py
```

The validator checks generated regions byte-for-byte and also preserves the
multilingual semantic-parity contract.


## Diagnostics and automated tests

Manual Wokwi/physical-hardware checks live under `diagnostics/` and are
governed by `diagnostics/metadata.json`. They are intentionally self-contained
and may duplicate pin/timing values in order to isolate hardware independently.

The `tests/` namespace contains host-side automated CPython regressions,
governed by `tests/metadata.json` and executed non-interactively in CI.
Manual diagnostics and automated tests are different evidence layers and must
not be mixed.

The report under `report/` describes the repository state at the date on its
cover. It changes only through a new dated revision, not with every edit here.
