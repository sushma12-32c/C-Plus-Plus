# R22-T008 verification evidence

## Contract and source branches

`MinHeap` takes an integer capacity, stores its elements internally, and exposes `extractMin()` with an `int` result. The constructor initializes `heap_size` to zero (`data_structures/binaryheap.cpp:20-23`). At `data_structures/binaryheap.cpp:90-92`, `extractMin()` returns `INT_MAX` when `heap_size <= 0` before reading or changing the backing array. This is a valid absent-result sentinel path; it does not throw. Heap operations use only the C++ standard headers already present in the file; no external state or dependency is involved.

## Literal fixtures and expected results

The checks were chosen directly from the source preconditions above:

| Fixture | Source precondition / branch | Expected | Actual |
| --- | --- | --- | --- |
| `MinHeap(1)` with no inserts; call `extractMin()` | Constructor sets `heap_size = 0` at line 21; empty branch at lines 90-91 | `INT_MAX` | `INT_MAX`; assertion passed |
| After that call, insert `7`; call `extractMin()`; then call once more | Insert at lines 56-71; one-item extraction at lines 93-96; empty branch again at lines 90-91 | `7`, then `INT_MAX` | `7`, then `INT_MAX`; assertions passed |
| `MinHeap(3)`; insert `3`, `1`, `2`; extract three times; extract once more | Insert at lines 56-71; root removal at lines 98-104; then empty branch | `1`, `2`, `3`, then `INT_MAX` | `1`, `2`, `3`, then `INT_MAX`; assertions passed |

The first fixture uses the smallest positive capacity, which is valid and leaves the heap empty until an insertion. The second shows the heap still accepts and returns a value after the absent-result call. The ordinary fixture's sorted extraction order is calculated from the literal inserted values. The original demonstration remains and prints `2 4 1` after the focused fixtures.

## Focused runner and results

Command: `python3 work/R22-T008/check.py`

The runner configures and builds the named `data_structures/binaryheap.cpp` source through CMake, then executes the binary. CMake uses the repository settings: C++17, `-Wall -Wextra -Wno-register -Werror=vla` (or `/W4 /permissive-` on MSVC). The source contains seven native assertions; the runner additionally compares the complete output byte-for-byte with its expected text and exits nonzero for a failed build, assertion, or output comparison.

Expected and actual output:

```text
Empty extractMin returned INT_MAX
Ordinary extracts: 1 2 3
2 4 1
```

The command passed. Tool versions: Apple clang `21.0.0 (clang-2100.4.1.1)`, Python `3.14.7`, CMake `4.5.1`. `git diff --check` passed.
