---
applyTo: "**"
---

# Argo repository instructions

## Purpose

Argo contains three related C++ targets:

- `argo`: the console application entry point.
- `libargo`: the shared library containing the driver and reusable APIs.
- `testargo`: the interactive test utility.

Preserve these boundaries unless a change explicitly requires a public API or build-system update.

## General workflow

- Read the relevant source and project files before editing.
- Make focused changes that address the requested behavior.
- Follow existing C++11-compatible patterns and `.editorconfig` formatting.
- Use 4 spaces for C++ indentation and preserve the repository's existing brace style.
- Do not modify or delete unrelated worktree changes.
- Update directly related documentation and both CMake and Visual Studio surfaces when a build target or source file changes.

## Validation

- Prefer the smallest build or test that verifies the changed behavior.
- CMake is the primary cross-platform build configuration.
- The Visual Studio 2026 solution is at `windows/v145/argo.slnx`.
- Use the existing testargo behavior rather than adding a separate test framework for small library changes.
