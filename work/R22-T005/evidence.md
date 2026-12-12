# R22-T005 verification evidence

## Portable fixture and expected values

The test injects proposal and acceptance draws into `generate_samples`; source lines 90 and 92 use these callbacks instead of the standard library distributions. This removes dependencies on `std::default_random_engine`, `std::normal_distribution`, and `std::uniform_real_distribution` output sequences. The optional callbacks are documented in the function parameters at lines 63-66.

The fixture PDF is uniform with density 1 on `[0, 1]` and zero outside (test source lines 33-35); it is normalized and meets the source PDF contract at `math/integral_approximation2.cpp:110-113`. The start point is `0.5` (test source line 40), within that support. The implementation initializes the chain from the start point at source line 80. It runs `num_samples + discard` transitions and records only post-discard states at lines 87 and 99-100. The injected proposals stay inside `[0, 1]`, so every proposal has acceptance probability 1; each expected value is the preceding state plus the corresponding fixed proposal.

| Fixture | Fixed proposal draws | Discard | Expected returned samples |
| --- | --- | ---: | --- |
| Minimum count | `[0.25]` | 0 | `[0.75]` |
| Ordinary count | `[0.1, -0.15, 0.2, -0.25, 0.1, 0.05, -0.05]` | 2 | `[0.65, 0.4, 0.5, 0.55, 0.5]` |

Each fixture checks output length, expected values with absolute tolerance `1e-12`, and that both callbacks were consumed exactly once per transition. The minimum fixture is repeated after the ordinary fixture to check that calls do not leak state.

## Toolchain and run

Tool versions used: Apple Clang 21.0.0 (`clang-2100.4.1.1`, arm64-apple-darwin27.2.0) and Python 3.14.7. CMake is not installed in this environment. The check runner compiles the C++17 test directly with the repository warning flags (`-Wall -Wextra -Wno-register -Werror=vla`) when CMake is unavailable.

Command: `python3 work/R22-T005/check.py`.

## Result

The check passed with exit status 0; all 13 assertions completed. `git diff --check` also passed. The expected values are calculated from the explicit proposal sequence and the Metropolis-Hastings transition, independent of any standard-library random engine output.
