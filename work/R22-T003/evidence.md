# R22-T003 check evidence

## Contract and method

`quickSortRP` accepts an `std::array<int64_t, N>` by value and returns a sorted array in ascending order. The caller's array remains unchanged. `showArray` accepts an array by value, writes each element followed by a space, and ends with a newline; it does not sort its input. The smallest supported collection is empty, and the check also covers a one-element array.

The independent oracle copies each input and uses `std::sort`, not `quickSortRP`. It enumerates every array of lengths 0 through 4 over `{-1, 0, 1}` (121 inputs), plus the task's six explicit fixtures. For each input it compares the returned array to an explicit expected array, checks the caller input is unchanged, and compares captured `showArray` output byte for byte. Array equality also checks that values and their multiplicities are preserved.

## Expected and actual results

| Input | Expected sorted output | Actual sorted output |
| --- | --- | --- |
| `[3, 1, 2]` | `[1, 2, 3]` | `[1, 2, 3]` |
| `[2, 2, 1]` | `[1, 2, 2]` | `[1, 2, 2]` |
| `[1, 2, 3]` | `[1, 2, 3]` | `[1, 2, 3]` |
| `[3, 2, 1]` | `[1, 2, 3]` | `[1, 2, 3]` |
| `[7]` | `[7]` | `[7]` |
| `[]` | `[]` | `[]` |
| All arrays of length 0–4 over `{-1, 0, 1}` | 121 oracle matches | 121 matches |

`showArray` output is checked including its trailing spaces and final newline. All 381 assertions passed. The existing repository sample also built and completed its three self-tests. No behavior defect was found, so the production algorithm and public interface remain unchanged.

## Automated check

Command: `python3 work/R22-T003/check.py`

The runner configures and builds the repository's `random_pivot_quick_sort` target, runs it, then configures and builds `show_array_check` with the repository warning flags and C++14 setting used by the sorting targets. Any mismatch prints a failure and exits non-zero; the Python runner propagates build and execution failures.

Tool versions used for this check: Apple Clang 21.0.0 (clang-2100.4.1.1; arm64-apple-darwin27.2.0) and Python 3.14.7. CMake is not installed in this environment. The check runner therefore compiles the repository example and the focused check directly with Clang using `-std=c++14 -Wall -Wextra -Wno-register -Werror=vla`, then runs both executables. Command: `python3 work/R22-T003/check.py`.

The check passed: all three repository self-tests completed, and the focused check reported 381 assertions across 121 enumerated inputs and six fixtures. The repository source emits existing signed/unsigned comparison warnings in `showArray` and `generateUnsortedArray`; this task did not change those functions' implementation.
