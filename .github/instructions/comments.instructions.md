---
applyTo: "**/*.cpp,**/*.h"
---

# C++ comment conventions

## Placement

- Place comments in a block immediately above the section of code they explain.
- Do not add end-of-line comments for new code.
- Existing end-of-line comments may remain when they label data or a generated table
  and are otherwise clear.
- In `api.h`, keep per-header end-of-line annotations that identify the required
  symbols or interfaces supplied by each header.
- Format comment lines consistently with `//  `: two spaces after the slashes.
- Limit comment rows to 80 columns.

## Purpose

- Explain why a section exists, why an approach was selected, or what state is being
  maintained.
- Describe non-obvious behavior, platform differences, lifecycle boundaries, and
  future integration points.
- Do not restate code that is already self-explanatory.
- Keep comments concise, but provide enough context for a future reader.

## Maintenance

- Update comments with behavior changes; remove comments that become stale or
  misleading.
- Comments should not conceal unclear code. Improve names and structure first.
- Use TODO-style comments only for deliberate work that remains; include the intent
  and avoid vague notes.
