---
applyTo: "**/*.cpp,**/*.h"
---

# C++ conventions

## Compatibility

- Keep code compatible with C++11.
- Preserve Windows and Unix code paths.
- Use `iapi.h` export macros for public library symbols.
- Prefer portable standard-library and platform abstractions over introducing another dependency.

## API and implementation

- Public interfaces belong in headers; private implementation details remain in corresponding `.cpp` files.
- Keep `TheDriver()` and `IDriver` as the application-facing driver boundary.
- Avoid unnecessary casts and type-unsafe buffer operations.
- Check sizes, lengths, and null pointers in encoding, decoding, and memory routines.
- Preserve exported symbols and existing names unless the change intentionally updates the public API.

## Style

- Use 4-space indentation.
- Use descriptive names consistent with nearby code.
- Use PascalCase for class methods and test helper functions. Preserve established
  public C API names when compatibility requires it.
- Wrap every `if` and `else` body in curly braces, including single statements and
  nested conditions.
- Follow `comments.instructions.md` for comment placement and formatting.
- Prefer self-explanatory code and keep comments brief and useful.
- Do not add broad exception handling or silently fall back from an explicit error.
