# Extend the repository validator

Added: 2026-12-27.

- Compare the number of list items, checklist items, code blocks and table rows
  of each semantic section across languages, so that condensed translations are
  reported.
- Call `check_automated_tests_semantics()`, which is defined but never runs.
- Reject documentation that says the manual workflow runs on pushes or pull
  requests.

Why: the validation passed while the documents had these differences.
