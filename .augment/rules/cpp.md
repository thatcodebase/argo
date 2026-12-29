# C++ rules

- Maintain C++11 compatibility.
- Use 4-space indentation and the repository's existing brace style.
- Use PascalCase for class methods and test helper functions; preserve established
  public C API names when compatibility requires it.
- Wrap every `if` and `else` body in curly braces, including single statements and
  nested conditions.
- Preserve Windows, Linux, and macOS branches.
- Keep public interfaces in headers and implementation in `.cpp` files.
- Use `iapi.h` export macros for public library symbols.
- Check buffer lengths, sizes, and pointer conditions.
- Preserve existing exported names unless an API change is intentional.
- Follow `comments.md` for comment placement and formatting.
- Avoid unrelated cleanup and speculative dependency changes.
