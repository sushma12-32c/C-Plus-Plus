# R22-T009 verification evidence

## Function contract and executable anchors

`longest_common_string_length(const std::string&, const std::string&)` returns a `std::size_t` length. The inputs are const references, so the function does not mutate caller-owned strings. It allocates a local `(m+1) x (n+1)` dynamic-programming table and has no external state or dependencies.

The existing executable assertions are in `dynamic_programming/longest_common_string.cpp`: the direct fixture assertion at lines 102-105, the argument-symmetry assertion at lines 117-119, and the reversed-input assertion at lines 143-145. The added supported neighbor is `("aab", "aba") -> 2` at lines 89-92: `"ab"` is common, while the two distinct length-three strings have no common length-three subsequence.

For lengths `m` and `n`, the nested loops visit `m*n` states and the table initialization allocates `(m+1)*(n+1)` entries. Thus the worst-case time and auxiliary-space bounds are `O((m+1)*(n+1))`, commonly `O(m*n)` for non-empty inputs. These are code-derived worst-case claims; the measurements below are observations, not complexity proofs or pass/fail thresholds.

## Scaling experiment

Input size `n` means both inputs have length `n`. Each run uses seed `20261212U` to generate fresh strings from disjoint alphabets (`a`–`d` and `w`–`z`), so the independently known expected LCS length is `0`. Correctness is asserted after each timed call. There are five repetitions at each of three increasing sizes: 256, 512 and 1024.

The `steady_clock` interval surrounds only `longest_common_string_length`. It excludes process startup, test setup, input generation, compilation, correctness assertions, and output. No timing threshold affects pass/fail.

| `n x n` input lengths | Repetitions | Expected / actual LCS | Median (µs) | Observed range (µs) |
| --- | ---: | ---: | ---: | ---: |
| 256 x 256 | 5 | 0 / 0 | 2565.17 | 2459.88–3338.79 |
| 512 x 512 | 5 | 0 / 0 | 6454.17 | 5337.75–9230.08 |
| 1024 x 1024 | 5 | 0 / 0 | 15260.04 | 14330.75–19689.00 |

These wall-clock values vary with the machine and runtime conditions. The checker validates the correctness assertions and report structure, not any speed threshold.

## Focused verification

Command: `python3 work/R22-T009/check.py`

The runner configures a Debug CMake target for the named source, builds it as C++17 with the repository warning flags (`-Wall -Wextra -Wno-register -Werror=vla`, or `/W4 /permissive-` on MSVC), and executes it. Debug keeps native `assert` checks active. The executable evaluates 58 native assertions: 43 across the 14 ordinary/symmetry/reversal fixtures, plus 15 benchmark-result checks. The Python runner also checks that all three expected sizes report five repetitions, result zero, and an observed median within the printed min/max range.

The command passed. Output began with `All tests have successfully passed!` and reported the three rows shown above. Tool versions: Apple clang `21.0.0 (clang-2100.4.1.1)`, Python `3.14.7`, and CMake `4.5.1`. `git diff --check` passed.
