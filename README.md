# Proofmark

Proofmark 0.1.0 is a small ISO C11 static library for structured diagnostic
records. Its only dependency is the public installed interface of
[ColumnZero](../ColumnZero) 0.1.0. The dependency is one-way: Proofmark calls
`cz_span_valid` from `<columnzero/source.h>` and embeds `struct cz_span` in its
public record; ColumnZero does not depend on Proofmark. Proofmark uses no
private ColumnZero header, allocator, global state, product rule, error
catalogue, rendering, or build authorization.

## Public API

The public header is
[`include/proofmark/diagnostic.h`](include/proofmark/diagnostic.h). All symbols
use the `pm_` namespace.

```c
enum pm_severity { PM_NOTE = 1, PM_WARNING = 2, PM_ERROR = 3 };

struct pm_diagnostic {
    struct cz_span location;   /* from <columnzero/source.h> */
    enum pm_severity severity;
    struct cz_text code;
    struct cz_text message;
};

bool pm_diagnostic_valid(const struct pm_diagnostic *diagnostic);
```

Each text field is borrowed and length-delimited. The caller decides policy,
rendering, storage, and how long to retain the backing buffers. The file
identity inside `location` is the caller's opaque borrowed view.

### Structural validation only

`pm_diagnostic_valid` returns `true` only when all of these hold:

- `diagnostic` is not null;
- `diagnostic->location` passes ColumnZero's `cz_span_valid` (so a valid
  location is a known range, a line-only location with both columns zero, or a
  wholly unknown location; empty file identities and mixed shapes fail);
- `severity` is one of `PM_NOTE`, `PM_WARNING`, `PM_ERROR`;
- `code.data` and `code.size` are both nonzero;
- `message.data` and `message.size` are both nonzero.

A valid record is **not** a pass, a proof, a verdict, or a build authorization.
An error-severity record at a precise location is structurally as valid as a
note, and a structurally valid diagnostic at an unknown location does not make
the location known. Proofmark deliberately has no "passed" state and no rule
evaluation: meaning, codes, severity policy, and pass/violation/unknown
decisions stay in each consumer.

## Requirements

- ISO C11 compiler and CMake 3.16 or newer.
- Ninja is used in the documented commands but is not required.
- An installed **ColumnZero 0.1.0** package, discoverable through
  `CMAKE_PREFIX_PATH`.

Verified on Windows x86-64 with GCC 15.2.0, CMake 3.29.2, Ninja 1.12.0, and a
Release static build.

## Build, test, and install

First build and install ColumnZero 0.1.0 into `<columnzero-prefix>` as described
in its README. Then, from the Proofmark repository root:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH=<columnzero-prefix>
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix <prefix>
```

The build-tree alias is `Proofmark::Proofmark`; the installed package is
`Proofmark 0.1.0` (`ExactVersion`) exporting `Proofmark::Proofmark`. GNU/Clang
builds of the library and tests use
`-Wall -Wextra -Wpedantic -Werror -pedantic-errors`. The core is ISO C11 with
extensions disabled. Install both packages into the same prefix for a
diagnostic consumer; a prefix containing only Proofmark is intentionally
insufficient for consumption.

## Dependency contract

Proofmark 0.1.0 declares an exact public dependency on ColumnZero 0.1.0:

```cmake
find_dependency(ColumnZero 0.1.0 EXACT CONFIG)
```

Configuration fails explicitly when ColumnZero is missing or when the installed
ColumnZero reports a different version. There is no fallback to a source tree,
sibling directory, or bundled copy. The installed `ProofmarkTargets.cmake` links
`ColumnZero::ColumnZero` publicly, so a consumer that only requests Proofmark
receives the transitive include path and archive in the right order.

## Consuming an installed prefix

```cmake
find_package(Proofmark 0.1.0 EXACT CONFIG REQUIRED)
add_executable(my_tool main.c)
target_link_libraries(my_tool PRIVATE Proofmark::Proofmark)
```

Configure with `-DCMAKE_PREFIX_PATH=<prefix>` where the combined prefix contains
both packages. Do not add a direct `find_package(ColumnZero)` in the consumer;
the transitive public dependency is part of the observable contract. Installed
layout when both are installed into the same prefix:

```text
<prefix>/include/columnzero/source.h
<prefix>/include/proofmark/diagnostic.h
<prefix>/lib/libColumnZero.a
<prefix>/lib/libProofmark.a
<prefix>/lib/cmake/ColumnZero/...
<prefix>/lib/cmake/Proofmark/...
```

The package is relocatable; a consumer needs only the installed combined prefix.

## Tests

`tests/test_diagnostic.c` reports `proofmark.test: checks=23 failures=0`. It
covers a null diagnostic; all three severities; invalid severities; invalid
locations (reversed range, two-line line-only shape, mixed known and unknown
columns, empty file identity, wholly unknown start); valid line-only and wholly
unknown locations; empty or null code/message combinations; correlation with
ColumnZero's public `cz_span_valid`; and a structurally valid `PM_ERROR` record.

Run a single test with:

```sh
ctest --test-dir build -R '^proofmark\.test$' --output-on-failure
```

## Limits

- No error-code catalogue, message text policy, rendering, primary/secondary
  locations, notes/help, source mapping, or diagnostic storage.
- No verdict, pass/fail state, rule evaluation, proof, or build authorization.
  Structural validity must not be reported as "checked and passed".
- A diagnostic with a wholly unknown location is structurally valid; hiding a
  location problem is a consumer policy decision, not something this library
  infers.
- Only the verified Windows x86-64, GCC/Clang-style, static-library configuration
  is claimed. Other platforms, MSVC, shared libraries, and sanitizers have not
  been verified.

## License

No license has been selected for this repository. No `LICENSE` file is included.
Publication makes the source viewable; it does not by itself grant a license to
use, copy, modify, or redistribute it. No third-party code is bundled.
