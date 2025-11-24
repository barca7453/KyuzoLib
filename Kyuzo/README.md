# Kyuzo

Self-contained experimentation ground for document storage, chunking, policy,
and inference tooling. Everything builds via CMake; the project pulls its own
dependencies (ContextMemory, SQLite, Catch2) so you only need a C++20 compiler
and CMake ≥ 3.23.

## Layout

- `src/` — core Kyuzo sources split into subsystem folders (`docstore/`,
  `chunker/`, `optimizer/`, `policy/`, `tokenizer/`, `http_server/`,
  `bindings/`). The top-level `kyuzo.hpp` exposes the public API surface.
- `vendor/` — automatically populated when configuring the build. Holds
  third-party code such as ContextMemory, SQLite amalgamation, and Catch2.
- `tests/` — unit tests driven by Catch2 (`kyuzo_tests` target).
- `examples/` — sample integrations (placeholders for now).
- `benchmarks/` — micro/macro benchmarks (placeholders for now).

## Building

```bash
cmake -S . -B build
cmake --build build
```

The configure step clones ContextMemory over SSH (`git@github.com:barca7453/ContextMemory.git`)
so ensure your environment has access to that remote. SQLite’s amalgamation files are not
downloaded automatically; place the official `sqlite3.c`/`sqlite3.h` release under
`vendor/sqlite/` if they’re not already present.

## Testing

```bash
cmake -S . -B build -DKYUZO_ENABLE_TESTING=ON
cmake --build build
cd build && ctest
```

Catch2 is vendored automatically; no system packages are required.

## Next steps

- Flesh out each subsystem inside `src/`.
- Add example applications under `examples/`.
- Wire up realistic datasets/benchmarks inside `benchmarks/`.


